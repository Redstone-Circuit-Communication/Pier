mod routes;

use proc_macro::TokenStream;
use quote::{format_ident, quote};
use syn::{
    parse_macro_input, Data, DeriveInput, Fields, GenericArgument, Ident, LitStr, PathArguments,
    Type,
};

/// Derives a typed command tree from a named-field struct or an enum of subcommands.
///
/// Each argument's Rust type selects both its native parameter kind and its payload decoder.
/// Field attributes declare required and optional arguments, static or soft enums, and nested
/// command nodes. A schema is its own argument type: a struct's handler reads the fields it
/// declared, an enum's handler matches the variants it declared, and a nested command field is
/// declared `Option<Child>`. `#[command(default)]` on a unit variant makes it what the bare
/// command selects. Siblings with identical argument schemas share one native completion
/// parameter.
#[proc_macro_derive(Command, attributes(command))]
pub fn derive_command(input: TokenStream) -> TokenStream {
    expand_command(parse_macro_input!(input as DeriveInput))
        .unwrap_or_else(syn::Error::into_compile_error)
        .into()
}

/// Derives a static command enum and its autocomplete registration data.
///
/// Unit variants become snake-case command values by default; use `#[command(rename = "...")]`
/// on a variant or `#[command(name = "...")]` on the enum to override generated names.
#[proc_macro_derive(CommandEnum, attributes(command))]
pub fn derive_command_enum(input: TokenStream) -> TokenStream {
    expand_command_enum(parse_macro_input!(input as DeriveInput))
        .unwrap_or_else(syn::Error::into_compile_error)
        .into()
}

/// Derives a typed value and runtime registration data for a mutable command soft enum.
///
/// Use `#[command(soft_enum)]` on a `Command` field to bind this type to the native soft-enum
/// parameter. Variant names become the initial values; `#[command(rename = "...")]` overrides
/// an individual value, and `#[command(name = "...")]` sets the process-wide enum name.
#[proc_macro_derive(SoftEnum, attributes(command))]
pub fn derive_soft_enum(input: TokenStream) -> TokenStream {
    expand_soft_enum(parse_macro_input!(input as DeriveInput))
        .unwrap_or_else(syn::Error::into_compile_error)
        .into()
}

#[derive(Default)]
struct ContainerOptions {
    name: Option<LitStr>,
    description: Option<LitStr>,
    permission: Option<Ident>,
    client: bool,
    terminal: bool,
}

#[derive(Default)]
struct FieldOptions {
    required: bool,
    optional: bool,
    subcommand: bool,
    argument: bool,
    choices: bool,
    rename: Option<LitStr>,
    soft_enum: Option<LitStr>,
    derived_soft_enum: bool,
}

#[derive(Default)]
struct VariantOptions {
    rename: Option<LitStr>,
    /// The variant the bare command selects: a unit variant with no word of its own.
    default: bool,
}

enum FieldKind {
    Argument {
        kind: Option<Ident>,
        choices: bool,
        soft_enum: Option<LitStr>,
        derived_soft_enum: bool,
    },
    Subcommand,
}

struct FieldModel {
    ident: Ident,
    original_type: Type,
    value_type: Type,
    optional: bool,
    label: String,
    kind: FieldKind,
}

fn parse_container_options(attrs: &[syn::Attribute]) -> syn::Result<ContainerOptions> {
    let mut options = ContainerOptions::default();
    for attr in attrs.iter().filter(|attr| attr.path().is_ident("command")) {
        attr.parse_nested_meta(|meta| {
            if meta.path.is_ident("name") {
                options.name = Some(meta.value()?.parse()?);
            } else if meta.path.is_ident("description") {
                options.description = Some(meta.value()?.parse()?);
            } else if meta.path.is_ident("permission") {
                options.permission = Some(meta.value()?.parse()?);
            } else if meta.path.is_ident("client") {
                options.client = true;
            } else if meta.path.is_ident("terminal") {
                options.terminal = true;
            } else {
                return Err(meta.error("unsupported command option"));
            }
            Ok(())
        })?;
    }
    Ok(options)
}

fn parse_field_options(attrs: &[syn::Attribute]) -> syn::Result<FieldOptions> {
    let mut options = FieldOptions::default();
    for attr in attrs.iter().filter(|attr| attr.path().is_ident("command")) {
        attr.parse_nested_meta(|meta| {
            if meta.path.is_ident("required") {
                options.required = true;
            } else if meta.path.is_ident("optional") {
                options.optional = true;
            } else if meta.path.is_ident("subcommand") {
                options.subcommand = true;
            } else if meta.path.is_ident("argument") {
                options.argument = true;
            } else if meta.path.is_ident("choices") {
                options.choices = true;
            } else if meta.path.is_ident("rename") {
                options.rename = Some(meta.value()?.parse()?);
            } else if meta.path.is_ident("soft_enum") {
                if meta.input.peek(syn::Token![=]) {
                    options.soft_enum = Some(meta.value()?.parse()?);
                } else {
                    options.derived_soft_enum = true;
                }
            } else {
                return Err(meta.error("unsupported command field option"));
            }
            Ok(())
        })?;
    }
    if options.required && options.optional {
        return Err(syn::Error::new_spanned(
            attrs.first().unwrap(),
            "a command field cannot be both required and optional",
        ));
    }
    Ok(options)
}

fn parse_variant_options(attrs: &[syn::Attribute]) -> syn::Result<VariantOptions> {
    let mut options = VariantOptions::default();
    for attr in attrs.iter().filter(|attr| attr.path().is_ident("command")) {
        attr.parse_nested_meta(|meta| {
            if meta.path.is_ident("rename") {
                options.rename = Some(meta.value()?.parse()?);
                Ok(())
            } else if meta.path.is_ident("default") {
                options.default = true;
                Ok(())
            } else {
                Err(meta.error(
                    "enum variants support only command(rename = \"value\") and command(default)",
                ))
            }
        })?;
    }
    Ok(options)
}

fn option_inner(ty: &Type) -> Option<Type> {
    let Type::Path(path) = ty else { return None };
    let segment = path.path.segments.last()?;
    if segment.ident != "Option" {
        return None;
    }
    let PathArguments::AngleBracketed(args) = &segment.arguments else {
        return None;
    };
    args.args.iter().find_map(|arg| match arg {
        GenericArgument::Type(ty) => Some(ty.clone()),
        _ => None,
    })
}

fn to_snake_case(value: &str) -> String {
    let chars: Vec<char> = value.chars().collect();
    let mut out = String::new();
    for (index, ch) in chars.iter().copied().enumerate() {
        if ch.is_ascii_uppercase() {
            let previous_lower = index > 0
                && (chars[index - 1].is_ascii_lowercase() || chars[index - 1].is_ascii_digit());
            let acronym_end = index > 0
                && index + 1 < chars.len()
                && chars[index - 1].is_ascii_uppercase()
                && chars[index + 1].is_ascii_lowercase();
            if (previous_lower || acronym_end) && !out.ends_with('_') {
                out.push('_');
            }
            out.push(ch.to_ascii_lowercase());
        } else if ch == '-' || ch == ' ' {
            if !out.ends_with('_') {
                out.push('_');
            }
        } else {
            out.push(ch);
        }
    }
    out
}

fn is_builtin_value_type(ty: &Type) -> bool {
    if let Type::Tuple(tuple) = ty {
        return matches!(
            tuple.elems.iter().collect::<Vec<_>>().as_slice(),
            [Type::Path(a), Type::Path(b), Type::Path(c)]
                if [a, b, c].iter().all(|path| path.path.is_ident("i32"))
                    || [a, b, c].iter().all(|path| path.path.is_ident("f64"))
        );
    }
    let Type::Path(path) = ty else { return false };
    if path.qself.is_some()
        || path
            .path
            .segments
            .iter()
            .any(|segment| !matches!(segment.arguments, PathArguments::None))
    {
        return false;
    }
    let segments: Vec<_> = path
        .path
        .segments
        .iter()
        .map(|segment| segment.ident.to_string())
        .collect();
    let Some(last) = segments.last().map(String::as_str) else {
        return false;
    };

    let scalar = matches!(last, "i8" | "i16" | "i32" | "i64" | "bool" | "f32" | "f64");
    if scalar {
        return segments.len() == 1
            || matches!(segments.as_slice(), [root, module, name]
                if (root == "core" || root == "std") && module == "primitive" && name == last);
    }

    let known_value = matches!(
        last,
        "String"
            | "NbtValue"
            | "Raw"
            | "Player"
            | "Actors"
            | "Actor"
            | "RelativeFloat"
            | "Relative"
            | "RawText"
            | "Message"
            | "Json"
            | "Item"
            | "BlockName"
            | "Effect"
            | "Dimension"
            | "ActorType"
            | "Command"
            | "CommandToken"
            | "FilePath"
            | "BlockPos"
            | "Vec3"
            | "player"
            | "actor"
            | "block_pos"
            | "vec3"
    );
    if !known_value {
        return false;
    }
    if segments.len() == 1 {
        return true;
    }
    if segments == ["std", "string", "String"] || segments == ["alloc", "string", "String"] {
        return true;
    }

    let namespaces: &[&[&str]] = &[
        &["types"],
        &["command", "types"],
        &["plugin", "command", "types"],
        &["levilamina", "plugin", "command", "types"],
        &["ll", "cmd"],
    ];
    namespaces.iter().any(|namespace| {
        segments.len() == namespace.len() + 1
            && segments[..namespace.len()]
                .iter()
                .map(String::as_str)
                .eq(namespace.iter().copied())
    })
}

fn is_string_command_type(ty: &Type) -> bool {
    if !is_builtin_value_type(ty) {
        return false;
    }
    matches!(ty, Type::Path(path) if path.path.segments.last().is_some_and(|segment| segment.ident == "String"))
}

fn child_word(
    ident: &Ident,
    rename: Option<&LitStr>,
    siblings: &mut std::collections::HashSet<String>,
) -> syn::Result<String> {
    let word = rename
        .map(LitStr::value)
        .unwrap_or_else(|| to_snake_case(&ident.to_string()));
    if word.is_empty() || word.chars().any(char::is_whitespace) {
        return Err(syn::Error::new_spanned(
            ident,
            "a nested command word must be a non-empty single word",
        ));
    }
    if !siblings.insert(word.to_ascii_lowercase()) {
        return Err(syn::Error::new_spanned(
            ident,
            "sibling command words must be unique (case-insensitive)",
        ));
    }
    Ok(word)
}

fn field_models(fields: &syn::FieldsNamed) -> syn::Result<Vec<FieldModel>> {
    let mut models = Vec::new();
    let mut child_words = std::collections::HashSet::new();
    for field in &fields.named {
        let ident = field
            .ident
            .clone()
            .expect("named fields always have an identifier");
        let options = parse_field_options(&field.attrs)?;
        let wrapped = option_inner(&field.ty);
        let value_type = wrapped.clone().unwrap_or_else(|| field.ty.clone());
        let explicit_argument = options.argument
            || options.required
            || options.optional
            || options.choices
            || options.soft_enum.is_some()
            || options.derived_soft_enum;

        if options.subcommand && explicit_argument {
            return Err(syn::Error::new_spanned(
                field,
                "a nested command field cannot also be declared as an argument",
            ));
        }
        let is_subcommand =
            options.subcommand || (!explicit_argument && !is_builtin_value_type(&value_type));

        if is_subcommand && wrapped.is_none() {
            return Err(syn::Error::new_spanned(
                &field.ty,
                "a nested command field is declared Option<Child>: it is None when its word was not typed",
            ));
        }
        if options.optional && !is_subcommand && wrapped.is_none() {
            return Err(syn::Error::new_spanned(
                &field.ty,
                "an optional command argument is declared Option<T>, the value its handler receives",
            ));
        }
        if is_subcommand {
            let word = child_word(&ident, options.rename.as_ref(), &mut child_words)?;
            models.push(FieldModel {
                ident,
                original_type: value_type,
                value_type: field.ty.clone(),
                optional: true,
                label: word,
                kind: FieldKind::Subcommand,
            });
            continue;
        }

        if options.required && wrapped.is_some() {
            return Err(syn::Error::new_spanned(
                &field.ty,
                "a required command argument must not use Option<T>",
            ));
        }
        if options.choices && (options.soft_enum.is_some() || options.derived_soft_enum) {
            return Err(syn::Error::new_spanned(
                field,
                "choices cannot be combined with soft_enum",
            ));
        }
        if options.soft_enum.is_some() && options.derived_soft_enum {
            return Err(syn::Error::new_spanned(
                field,
                "use either soft_enum or soft_enum = \"name\", not both",
            ));
        }
        if options.soft_enum.is_some() && !is_string_command_type(&value_type) {
            return Err(syn::Error::new_spanned(
                &field.ty,
                "a named soft enum field must use String; use #[command(soft_enum)] with a SoftEnum type for a typed enum",
            ));
        }
        let optional = options.optional || wrapped.is_some();
        let label = options
            .rename
            .as_ref()
            .map(LitStr::value)
            .unwrap_or_else(|| ident.to_string());
        if label.is_empty()
            || !label.chars().enumerate().all(|(index, ch)| {
                if index == 0 {
                    ch == '_' || ch.is_ascii_alphabetic()
                } else {
                    ch == '_' || ch.is_ascii_alphanumeric()
                }
            })
        {
            return Err(syn::Error::new_spanned(
                field,
                "an argument name must be a non-empty identifier",
            ));
        }
        let kind = if options.choices {
            FieldKind::Argument {
                kind: Some(format_ident!("Enum")),
                choices: true,
                soft_enum: None,
                derived_soft_enum: false,
            }
        } else if options.derived_soft_enum {
            FieldKind::Argument {
                kind: Some(format_ident!("SoftEnum")),
                choices: false,
                soft_enum: None,
                derived_soft_enum: true,
            }
        } else if let Some(soft_enum) = options.soft_enum {
            FieldKind::Argument {
                kind: Some(format_ident!("SoftEnum")),
                choices: false,
                soft_enum: Some(soft_enum),
                derived_soft_enum: false,
            }
        } else {
            FieldKind::Argument {
                kind: None,
                choices: false,
                soft_enum: None,
                derived_soft_enum: false,
            }
        };
        models.push(FieldModel {
            ident,
            original_type: field.ty.clone(),
            value_type,
            optional,
            label,
            kind,
        });
    }
    Ok(models)
}

fn expand_command(input: DeriveInput) -> syn::Result<proc_macro2::TokenStream> {
    if !input.generics.params.is_empty() {
        return Err(syn::Error::new_spanned(
            &input.generics,
            "Command does not support generic schemas",
        ));
    }
    let options = parse_container_options(&input.attrs)?;
    let ident = &input.ident;
    let mut output = match &input.data {
        Data::Struct(data) => match &data.fields {
            Fields::Unit => expand_command_bare(ident),
            Fields::Named(fields) if fields.named.is_empty() => expand_command_bare(ident),
            Fields::Named(fields) => expand_command_struct(ident, fields, &options)?,
            _ => {
                return Err(syn::Error::new_spanned(
                    ident,
                    "Command structs must use named fields, or none at all",
                ))
            }
        },
        Data::Enum(data) => routes::expand(&input, data, &options)?,
        _ => {
            return Err(syn::Error::new_spanned(
                ident,
                "Command requires a struct or enum",
            ))
        }
    };
    if let Some(name) = options.name {
        let description = options
            .description
            .unwrap_or_else(|| LitStr::new(&name.value(), name.span()));
        let permission = match options
            .permission
            .as_ref()
            .map(ToString::to_string)
            .as_deref()
            .unwrap_or("Any")
        {
            "Any" => format_ident!("Any"),
            "GameDirectors" => format_ident!("GameDirectors"),
            "Admin" => format_ident!("Admin"),
            "Host" => format_ident!("Host"),
            "Owner" => format_ident!("Owner"),
            _ => {
                return Err(syn::Error::new_spanned(
                    options.permission,
                    "permission must be Any, GameDirectors, Admin, Host, or Owner",
                ))
            }
        };
        let client = options.client;
        output.extend(quote! {
            impl #ident {
                /// Registers this command tree with the native command registry.
                pub fn register(
                    handler: impl for<'a> ::core::ops::FnMut(
                        <Self as ::levilamina::plugin::command::__macro_support::CommandNode>::Args,
                        &mut ::levilamina::plugin::command::Invocation<'a>,
                    ) + ::core::marker::Send + 'static,
                ) -> ::levilamina::Result<()> {
                    ::levilamina::plugin::command::__macro_support::register::<Self>(
                        #name,
                        #description,
                        ::levilamina::plugin::command::CommandPermission::#permission,
                        #client,
                        handler,
                    )
                }

                /// Registers this command tree under a name and a description chosen at run
                /// time, such as an alias from the mod's configuration and a description in the
                /// server's language; the permission is the one the type declares. Call it once
                /// per name.
                pub fn register_named(
                    name: &str,
                    description: &str,
                    handler: impl for<'a> ::core::ops::FnMut(
                        <Self as ::levilamina::plugin::command::__macro_support::CommandNode>::Args,
                        &mut ::levilamina::plugin::command::Invocation<'a>,
                    ) + ::core::marker::Send + 'static,
                ) -> ::levilamina::Result<()> {
                    ::levilamina::plugin::command::__macro_support::register::<Self>(
                        name,
                        description,
                        ::levilamina::plugin::command::CommandPermission::#permission,
                        #client,
                        handler,
                    )
                }
            }
        });
    } else if options.description.is_some() || options.permission.is_some() || options.client {
        return Err(syn::Error::new_spanned(
            &input.ident,
            "description, permission, and client registration require name = \"...\"",
        ));
    }
    Ok(output)
}

/// A command that takes nothing: `struct Home;`. Its one overload is the bare command.
fn expand_command_bare(ident: &Ident) -> proc_macro2::TokenStream {
    let support = quote!(::levilamina::plugin::command::__macro_support);
    quote! {
        impl #support::CommandNode for #ident {
            type Args = Self;
            fn __append(prefix: &mut ::std::vec::Vec<#support::CommandParameter>, _path: &mut ::std::vec::Vec<&'static str>, overloads: &mut ::std::vec::Vec<::std::vec::Vec<#support::CommandParameter>>) -> ::levilamina::Result<()> {
                overloads.push(prefix.clone());
                Ok(())
            }
            fn __decode(_invocation: &mut ::levilamina::plugin::command::Invocation<'_>, _path: &mut ::std::vec::Vec<&'static str>) -> ::levilamina::Result<Self::Args> {
                Ok(Self {})
            }
            fn __register_enums(_client: bool, _seen: &mut ::std::collections::HashMap<&'static str, #support::RegisteredCommandEnum>) -> ::levilamina::Result<()> {
                Ok(())
            }
            fn __register_soft_enums(_client: bool, _seen: &mut ::std::collections::HashMap<&'static str, #support::RegisteredCommandEnum>) -> ::levilamina::Result<()> {
                Ok(())
            }
        }
    }
}

fn expand_command_struct(
    ident: &Ident,
    fields: &syn::FieldsNamed,
    options: &ContainerOptions,
) -> syn::Result<proc_macro2::TokenStream> {
    let models = field_models(fields)?;
    let children: Vec<_> = models
        .iter()
        .filter(|field| matches!(field.kind, FieldKind::Subcommand))
        .collect();
    let terminal = options.terminal || children.is_empty();

    let append_params = models.iter().filter_map(|field| {
        match &field.kind {
            FieldKind::Argument { kind, choices, soft_enum, derived_soft_enum } => {
                let label = &field.label;
                let optional = field.optional;
                let kind_expr = if *choices {
                    quote!(::levilamina::plugin::command::ParamType::Enum)
                } else if let Some(kind) = kind {
                    quote!(::levilamina::plugin::command::ParamType::#kind)
                } else {
                    let ty = &field.value_type;
                    quote!(<#ty as ::levilamina::plugin::command::__macro_support::CommandValue>::KIND)
                };
                let enum_name = if *choices {
                    let ty = &field.value_type;
                    quote!(Some(<#ty as ::levilamina::plugin::command::__macro_support::CommandEnum>::NAME))
                } else if *derived_soft_enum {
                    let ty = &field.value_type;
                    quote!(Some(<#ty as ::levilamina::plugin::command::__macro_support::SoftEnum>::NAME))
                } else if let Some(name) = soft_enum {
                    let name = name.value();
                    quote!(Some(#name))
                } else {
                    quote!(None)
                };
                Some(quote! {
                    let key = ::levilamina::plugin::command::__macro_support::command_arg_key(path, #label);
                    prefix.push(::levilamina::plugin::command::__macro_support::CommandParameter::argument(
                        key, #kind_expr, #optional, #enum_name
                    ));
                })
            }
            FieldKind::Subcommand => None,
        }
    });

    let append_children = models.iter().filter_map(|field| {
        if !matches!(field.kind, FieldKind::Subcommand) { return None; }
        let ty = &field.original_type;
        let literal = &field.label;
        Some(quote! {
            let marker = ::levilamina::plugin::command::__macro_support::command_key(path, #literal);
            prefix.push(::levilamina::plugin::command::__macro_support::CommandParameter::literal(marker, #literal));
            path.push(#literal);
            <#ty as ::levilamina::plugin::command::__macro_support::CommandNode>::__append(prefix, path, overloads)?;
            path.pop();
            prefix.pop();
        })
    });

    let decode_fields = models.iter().map(|field| {
        let field_ident = &field.ident;
        match &field.kind {
            FieldKind::Subcommand => {
                let ty = &field.original_type;
                let literal = &field.label;
                quote! {
                    #field_ident: {
                        let marker = ::levilamina::plugin::command::__macro_support::command_key(path, #literal);
                        if ::levilamina::plugin::command::__macro_support::is_literal(invocation, &marker, #literal)? {
                            path.push(#literal);
                            let parsed = <#ty as ::levilamina::plugin::command::__macro_support::CommandNode>::__decode(invocation, path);
                            path.pop();
                            Some(parsed?)
                        } else {
                            None
                        }
                    },
                }
            }
            FieldKind::Argument { .. } if field.optional => {
                let ty = &field.value_type;
                let label = &field.label;
                quote! {
                    #field_ident: ::levilamina::plugin::command::__macro_support::decode_optional::<#ty>(invocation, &::levilamina::plugin::command::__macro_support::command_arg_key(path, #label))?,
                }
            }
            FieldKind::Argument { .. } => {
                let ty = &field.value_type;
                let label = &field.label;
                quote! {
                    #field_ident: ::levilamina::plugin::command::__macro_support::decode_required::<#ty>(invocation, &::levilamina::plugin::command::__macro_support::command_arg_key(path, #label))?,
                }
            }
        }
    });

    let register_enums = models.iter().filter_map(|field| match &field.kind {
        FieldKind::Argument { choices: true, .. } => {
            let ty = &field.value_type;
            Some(quote! {
                ::levilamina::plugin::command::__macro_support::register_enum::<#ty>(client, seen)?;
            })
        }
        FieldKind::Subcommand => {
            let ty = &field.original_type;
            Some(quote! {
                <#ty as ::levilamina::plugin::command::__macro_support::CommandNode>::__register_enums(client, seen)?;
            })
        }
        _ => None,
    });

    let register_soft_enums = models.iter().filter_map(|field| match &field.kind {
        FieldKind::Argument {
            derived_soft_enum: true,
            ..
        } => {
            let ty = &field.value_type;
            Some(quote! {
                ::levilamina::plugin::command::__macro_support::register_soft_enum::<#ty>(client, seen)?;
            })
        }
        FieldKind::Subcommand => {
            let ty = &field.original_type;
            Some(quote! {
                <#ty as ::levilamina::plugin::command::__macro_support::CommandNode>::__register_soft_enums(client, seen)?;
            })
        }
        _ => None,
    });

    Ok(quote! {
        impl ::levilamina::plugin::command::__macro_support::CommandNode for #ident {
            type Args = Self;

            fn __append(
                prefix: &mut ::std::vec::Vec<::levilamina::plugin::command::__macro_support::CommandParameter>,
                path: &mut ::std::vec::Vec<&'static str>,
                overloads: &mut ::std::vec::Vec<::std::vec::Vec<::levilamina::plugin::command::__macro_support::CommandParameter>>,
            ) -> ::levilamina::Result<()> {
                let prefix_len = prefix.len();
                #(#append_params)*
                if #terminal {
                    overloads.push(prefix.clone());
                }
                #(#append_children)*
                prefix.truncate(prefix_len);
                Ok(())
            }

            fn __decode(
                invocation: &mut ::levilamina::plugin::command::Invocation<'_>,
                path: &mut ::std::vec::Vec<&'static str>,
            ) -> ::levilamina::Result<Self::Args> {
                Ok(Self {
                    #(#decode_fields)*
                })
            }

            fn __register_enums(
                client: bool,
                seen: &mut ::std::collections::HashMap<&'static str, ::levilamina::plugin::command::__macro_support::RegisteredCommandEnum>,
            ) -> ::levilamina::Result<()> {
                #(#register_enums)*
                Ok(())
            }

            fn __register_soft_enums(
                client: bool,
                seen: &mut ::std::collections::HashMap<&'static str, ::levilamina::plugin::command::__macro_support::RegisteredCommandEnum>,
            ) -> ::levilamina::Result<()> {
                #(#register_soft_enums)*
                Ok(())
            }
        }
    })
}

fn expand_command_enum(input: DeriveInput) -> syn::Result<proc_macro2::TokenStream> {
    if !input.generics.params.is_empty() {
        return Err(syn::Error::new_spanned(
            &input.generics,
            "CommandEnum does not support generic enums",
        ));
    }
    let Data::Enum(data) = &input.data else {
        return Err(syn::Error::new_spanned(
            &input.ident,
            "CommandEnum can only be derived for enums",
        ));
    };
    if data.variants.is_empty() {
        return Err(syn::Error::new_spanned(
            &input.ident,
            "a command enum must contain at least one variant",
        ));
    }
    let options = parse_container_options(&input.attrs)?;
    if options.description.is_some()
        || options.permission.is_some()
        || options.client
        || options.terminal
    {
        return Err(syn::Error::new_spanned(
            &input.ident,
            "command enums support only command(name = \"...\")",
        ));
    }
    let ident = &input.ident;
    let enum_name = options
        .name
        .map(|name| quote!(#name))
        .unwrap_or_else(|| quote!(concat!("pier_rs_", module_path!(), "_", stringify!(#ident))));
    let mut entries = Vec::new();
    let mut unique = std::collections::HashSet::new();
    for (index, variant) in data.variants.iter().enumerate() {
        if !matches!(variant.fields, Fields::Unit) {
            return Err(syn::Error::new_spanned(
                &variant.fields,
                "command enum variants must be unit variants",
            ));
        }
        let variant_options = parse_variant_options(&variant.attrs)?;
        let variant_ident = &variant.ident;
        let value = to_snake_case(
            &variant_options
                .rename
                .map(|value| value.value())
                .unwrap_or_else(|| variant.ident.to_string()),
        );
        if value.is_empty() || !unique.insert(value.to_ascii_lowercase()) {
            return Err(syn::Error::new_spanned(
                variant,
                "command enum values must be non-empty and unique (case-insensitive)",
            ));
        }
        let index = index as u64;
        entries.push((variant_ident.clone(), value, index));
    }
    let values = entries
        .iter()
        .map(|(_, value, index)| quote!((#value, #index)));
    let parse_arms = entries
        .iter()
        .map(|(variant, value, _)| quote!(#value => ::core::option::Option::Some(Self::#variant)));
    Ok(quote! {
        impl ::levilamina::plugin::command::__macro_support::CommandEnum for #ident {
            const NAME: &'static str = #enum_name;
            const VALUES: &'static [(&'static str, u64)] = &[#(#values),*];

            fn parse_command_value(value: &str) -> ::core::option::Option<Self> {
                match value {
                    #(#parse_arms,)*
                    _ => ::core::option::Option::None,
                }
            }
        }

        impl ::levilamina::plugin::command::__macro_support::CommandValue for #ident {
            const KIND: ::levilamina::plugin::command::ParamType = ::levilamina::plugin::command::ParamType::Enum;

            fn decode(value: &::levilamina::NbtValue) -> ::core::result::Result<Self, ::std::string::String> {
                let text = value.as_str().ok_or_else(|| ::std::format!("expected an enum string, got {}", value.type_name()))?;
                <Self as ::levilamina::plugin::command::__macro_support::CommandEnum>::parse_command_value(text)
                    .ok_or_else(|| ::std::format!("unknown command enum value {:?}", text))
            }
        }
    })
}

fn expand_soft_enum(input: DeriveInput) -> syn::Result<proc_macro2::TokenStream> {
    if !input.generics.params.is_empty() {
        return Err(syn::Error::new_spanned(
            &input.generics,
            "SoftEnum does not support generic enums",
        ));
    }
    let Data::Enum(data) = &input.data else {
        return Err(syn::Error::new_spanned(
            &input.ident,
            "SoftEnum can only be derived for enums",
        ));
    };
    if data.variants.is_empty() {
        return Err(syn::Error::new_spanned(
            &input.ident,
            "a soft enum must contain at least one variant",
        ));
    }
    let options = parse_container_options(&input.attrs)?;
    if options.description.is_some()
        || options.permission.is_some()
        || options.client
        || options.terminal
    {
        return Err(syn::Error::new_spanned(
            &input.ident,
            "soft enums support only command(name = \"...\")",
        ));
    }

    let ident = &input.ident;
    let enum_name = options.name.map(|name| quote!(#name)).unwrap_or_else(|| {
        quote!(concat!(
            "pier_rs_soft_",
            module_path!(),
            "_",
            stringify!(#ident)
        ))
    });
    let mut entries = Vec::new();
    let mut unique = std::collections::HashSet::new();
    for variant in &data.variants {
        if !matches!(variant.fields, Fields::Unit) {
            return Err(syn::Error::new_spanned(
                &variant.fields,
                "soft enum variants must be unit variants",
            ));
        }
        let variant_options = parse_variant_options(&variant.attrs)?;
        let variant_ident = &variant.ident;
        let value = to_snake_case(
            &variant_options
                .rename
                .map(|value| value.value())
                .unwrap_or_else(|| variant.ident.to_string()),
        );
        if value.is_empty() || !unique.insert(value.to_ascii_lowercase()) {
            return Err(syn::Error::new_spanned(
                variant,
                "soft enum values must be non-empty and unique (case-insensitive)",
            ));
        }
        entries.push((variant_ident.clone(), value));
    }

    let values = entries.iter().map(|(_, value)| quote!(#value));
    let parse_arms = entries
        .iter()
        .map(|(variant, value)| quote!(#value => ::core::option::Option::Some(Self::#variant)));

    Ok(quote! {
        impl ::levilamina::plugin::command::__macro_support::SoftEnum for #ident {
            const NAME: &'static str = #enum_name;
            const VALUES: &'static [&'static str] = &[#(#values),*];

            fn parse_command_value(value: &str) -> ::core::option::Option<Self> {
                match value {
                    #(#parse_arms,)*
                    _ => ::core::option::Option::None,
                }
            }
        }

        impl ::levilamina::plugin::command::__macro_support::CommandValue for #ident {
            const KIND: ::levilamina::plugin::command::ParamType = ::levilamina::plugin::command::ParamType::SoftEnum;

            fn decode(value: &::levilamina::NbtValue) -> ::core::result::Result<Self, ::std::string::String> {
                let text = value.as_str().ok_or_else(|| ::std::format!("expected a soft-enum string, got {}", value.type_name()))?;
                <Self as ::levilamina::plugin::command::__macro_support::SoftEnum>::parse_command_value(text)
                    .ok_or_else(|| ::std::format!("unknown soft-enum value {:?}", text))
            }
        }
    })
}

#[cfg(test)]
mod type_classification_tests {
    use super::{is_builtin_value_type, is_string_command_type};
    use syn::parse_quote;

    #[test]
    fn recognizes_supported_command_value_paths_without_matching_arbitrary_suffixes() {
        assert!(is_builtin_value_type(&parse_quote!(i32)));
        assert!(is_builtin_value_type(&parse_quote!(std::string::String)));
        assert!(is_builtin_value_type(&parse_quote!(types::Player)));
        assert!(is_builtin_value_type(&parse_quote!(ll::cmd::player)));
        assert!(!is_builtin_value_type(&parse_quote!(custom::Player)));
        assert!(!is_builtin_value_type(&parse_quote!(custom::String)));
    }

    #[test]
    fn only_string_command_types_accept_a_named_soft_enum() {
        assert!(is_string_command_type(&parse_quote!(String)));
        assert!(is_string_command_type(&parse_quote!(types::String)));
        assert!(!is_string_command_type(&parse_quote!(types::Player)));
        assert!(!is_string_command_type(&parse_quote!(i32)));
    }

    #[test]
    fn rejects_a_named_soft_enum_on_a_non_string_argument() {
        let input: syn::DeriveInput = syn::parse_quote! {
            struct Invalid {
                #[command(soft_enum = "runtime_groups")]
                value: i32,
            }
        };
        let error = super::expand_command(input).unwrap_err().to_string();
        assert!(error.contains("a named soft enum field must use String"));
    }

    #[test]
    fn a_nested_command_and_an_optional_argument_are_declared_as_option() {
        let nested: syn::DeriveInput = syn::parse_quote! {
            struct Invalid {
                child: Child,
            }
        };
        let error = super::expand_command(nested).unwrap_err().to_string();
        assert!(error.contains("Option<Child>"));
        let optional: syn::DeriveInput = syn::parse_quote! {
            struct Invalid {
                #[command(optional)]
                count: i32,
            }
        };
        let error = super::expand_command(optional).unwrap_err().to_string();
        assert!(error.contains("Option<T>"));
    }

    #[test]
    fn recognizes_only_the_supported_three_component_coordinate_tuples() {
        assert!(is_builtin_value_type(&parse_quote!((i32, i32, i32))));
        assert!(is_builtin_value_type(&parse_quote!((f64, f64, f64))));
        assert!(!is_builtin_value_type(&parse_quote!((i32, i32))));
        assert!(!is_builtin_value_type(&parse_quote!((i32, i32, f64))));
    }
}
