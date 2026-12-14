//! Derives a tagged handler for mutually exclusive native command overloads. The enum is its own
//! argument type: the handler matches on the variants it declared.
use super::{child_word, parse_variant_options, ContainerOptions};
use proc_macro2::TokenStream;
use quote::quote;
use std::collections::HashSet;
use syn::{DataEnum, DeriveInput, Fields};

pub(super) fn expand(
    input: &DeriveInput,
    data: &DataEnum,
    options: &ContainerOptions,
) -> syn::Result<TokenStream> {
    let ident = &input.ident;
    if options.terminal || data.variants.is_empty() {
        return Err(syn::Error::new_spanned(
            ident,
            "a command enum must select one variant; it cannot be empty or terminal",
        ));
    }
    let support = quote!(::levilamina::plugin::command::__macro_support);
    let mut words = HashSet::new();
    let mut shapes = Vec::new();
    let mut arms = Vec::new();
    let mut children = Vec::new();
    let mut default = None;
    for variant in &data.variants {
        let id = &variant.ident;
        let options = parse_variant_options(&variant.attrs)?;
        if variant.discriminant.is_some() {
            return Err(syn::Error::new_spanned(
                variant,
                "subcommands cannot have numeric discriminants",
            ));
        }
        if options.default {
            if !matches!(variant.fields, Fields::Unit) || options.rename.is_some() {
                return Err(syn::Error::new_spanned(
                    variant,
                    "the default variant is a unit variant with no word: the bare command selects it",
                ));
            }
            if default.replace(id).is_some() {
                return Err(syn::Error::new_spanned(
                    variant,
                    "only one variant can be the default",
                ));
            }
            continue;
        }
        let word = child_word(id, options.rename.as_ref(), &mut words)?;
        match &variant.fields {
            Fields::Unit => {
                shapes.push(quote!((#word, None)));
                arms.push(quote!(s if s.eq_ignore_ascii_case(#word) => Ok(Self::#id)));
            }
            Fields::Unnamed(fields) if fields.unnamed.len() == 1 => {
                let field = &fields.unnamed[0];
                if field.attrs.iter().any(|a| a.path().is_ident("command")) {
                    return Err(syn::Error::new_spanned(field, "declare command arguments on the child schema, not its tuple field"));
                }
                let ty = &field.ty;
                children.push(ty);
                shapes.push(quote!((#word, Some(<#ty as #support::CommandNode>::__append))));
                arms.push(quote!(s if s.eq_ignore_ascii_case(#word) => {
                    path.push(#support::ROUTE_WORD);
                    let result = <#ty as #support::CommandNode>::__decode(invocation, path);
                    path.pop();
                    result.map(Self::#id)
                }));
            }
            _ => return Err(syn::Error::new_spanned(variant, "a subcommand variant is a unit word or contains one Command schema, e.g. Visit(Target)")),
        }
    }
    if shapes.is_empty() {
        return Err(syn::Error::new_spanned(
            ident,
            "a command enum needs at least one variant with a word besides the default",
        ));
    }
    // The bare command: an overload with no word when there is a default, and what decoding
    // answers when no word was typed.
    let bare_overload = default.map(|_| quote!(overloads.push(prefix.clone());));
    let missing = match default {
        Some(id) => quote!(return Ok(Self::#id)),
        None => quote!(
            return Err(::levilamina::Error::new(::std::format!(
                "expected a subcommand word at '{key}'"
            )))
        ),
    };
    Ok(quote! {
        impl #support::CommandNode for #ident {
            type Args = Self;
            fn __append(prefix: &mut ::std::vec::Vec<#support::CommandParameter>, path: &mut ::std::vec::Vec<&'static str>, overloads: &mut ::std::vec::Vec<::std::vec::Vec<#support::CommandParameter>>) -> ::levilamina::Result<()> {
                #bare_overload
                #support::append_routes(prefix, path, overloads, &[#(#shapes,)*])
            }
            fn __decode(invocation: &mut ::levilamina::plugin::command::Invocation<'_>, path: &mut ::std::vec::Vec<&'static str>) -> ::levilamina::Result<Self::Args> {
                let key = #support::command_arg_key(path, #support::ROUTE_WORD);
                let word = match invocation.__command_arg(&key)?.and_then(::levilamina::NbtValue::as_str) {
                    Some(word) => word,
                    None => #missing,
                };
                match word {
                    #(#arms,)*
                    _ => Err(::levilamina::Error::new(::std::format!("unknown subcommand '{word}' at '{key}'"))),
                }
            }
            fn __register_enums(client: bool, seen: &mut ::std::collections::HashMap<&'static str, #support::RegisteredCommandEnum>) -> ::levilamina::Result<()> {
                #(<#children as #support::CommandNode>::__register_enums(client, seen)?;)* Ok(())
            }
            fn __register_soft_enums(client: bool, seen: &mut ::std::collections::HashMap<&'static str, #support::RegisteredCommandEnum>) -> ::levilamina::Result<()> {
                #(<#children as #support::CommandNode>::__register_soft_enums(client, seen)?;)* Ok(())
            }
        }
    })
}

#[cfg(test)]
mod tests {
    use crate::expand_command;
    use syn::parse_quote;

    #[test]
    fn rejects_ambiguous_words_and_variants_without_a_single_schema() {
        for (schema, reason) in [
            (
                parse_quote!(
                    enum Empty {}
                ),
                "cannot be empty",
            ),
            (
                parse_quote!(
                    #[command(terminal)]
                    enum Terminal {
                        Help,
                    }
                ),
                "terminal",
            ),
            (
                parse_quote!(
                    enum Duplicated {
                        Read,
                        #[command(rename = "READ")]
                        Write,
                    }
                ),
                "unique",
            ),
            (
                parse_quote!(
                    enum Space {
                        #[command(rename = "two words")]
                        Help,
                    }
                ),
                "single word",
            ),
            (
                parse_quote!(
                    enum Repr {
                        Help = 2,
                    }
                ),
                "discriminants",
            ),
            (
                parse_quote!(
                    enum Pair {
                        Visit(Player, Count),
                    }
                ),
                "one Command schema",
            ),
            (
                parse_quote!(
                    enum Named {
                        Visit { player: String },
                    }
                ),
                "one Command schema",
            ),
            (
                parse_quote!(
                    enum FieldAttr {
                        Visit(#[command(optional)] Target),
                    }
                ),
                "child schema",
            ),
            (
                parse_quote!(
                    enum DefaultWithSchema {
                        #[command(default)]
                        Visit(Target),
                        Help,
                    }
                ),
                "unit variant with no word",
            ),
            (
                parse_quote!(
                    enum TwoDefaults {
                        #[command(default)]
                        Home,
                        #[command(default)]
                        Away,
                        Help,
                    }
                ),
                "only one variant",
            ),
            (
                parse_quote!(
                    enum OnlyDefault {
                        #[command(default)]
                        Home,
                    }
                ),
                "besides the default",
            ),
        ] {
            assert!(
                expand_command(schema)
                    .unwrap_err()
                    .to_string()
                    .contains(reason),
                "{reason}"
            );
        }
    }
}
