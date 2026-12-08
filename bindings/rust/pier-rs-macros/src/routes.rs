//! Derives a tagged handler for mutually exclusive native command overloads.
use super::{child_word, parse_variant_options, ContainerOptions};
use proc_macro2::TokenStream;
use quote::{format_ident, quote};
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
    let args = format_ident!("{}Args", ident);
    let vis = &input.vis;
    let support = quote!(::levilamina::plugin::command::__macro_support);
    let mut words = HashSet::new();
    let mut variants = Vec::new();
    let mut shapes = Vec::new();
    let mut arms = Vec::new();
    let mut children = Vec::new();
    for variant in &data.variants {
        let id = &variant.ident;
        let rename = parse_variant_options(&variant.attrs)?.rename;
        let word = child_word(id, rename.as_ref(), &mut words)?;
        if variant.discriminant.is_some() {
            return Err(syn::Error::new_spanned(
                variant,
                "subcommands cannot have numeric discriminants",
            ));
        }
        let doc = format!("Arguments selected by the `{word}` subcommand.");
        match &variant.fields {
            Fields::Unit => {
                variants.push(quote!(#[doc = #doc] #id));
                shapes.push(quote!((#word, None)));
                arms.push(quote!(s if s.eq_ignore_ascii_case(#word) => Ok(#args::#id)));
            }
            Fields::Unnamed(fields) if fields.unnamed.len() == 1 => {
                let field = &fields.unnamed[0];
                if field.attrs.iter().any(|a| a.path().is_ident("command")) {
                    return Err(syn::Error::new_spanned(field, "declare command arguments on the child schema, not its tuple field"));
                }
                let ty = &field.ty;
                children.push(ty);
                variants.push(quote!(#[doc = #doc] #id(<#ty as #support::CommandNode>::Args)));
                shapes.push(quote!((#word, Some(<#ty as #support::CommandNode>::__append))));
                arms.push(quote!(s if s.eq_ignore_ascii_case(#word) => {
                    path.push(#support::ROUTE_WORD);
                    let result = <#ty as #support::CommandNode>::__decode(invocation, path);
                    path.pop();
                    result.map(#args::#id)
                }));
            }
            _ => return Err(syn::Error::new_spanned(variant, "a subcommand variant is a unit word or contains one Command schema, e.g. Visit(Target)")),
        }
    }
    Ok(quote! {
        /// The selected subcommand and its decoded arguments.
        #vis enum #args { #(#variants,)* }

        impl #support::CommandNode for #ident {
            type Args = #args;
            fn __append(prefix: &mut ::std::vec::Vec<#support::CommandParameter>, path: &mut ::std::vec::Vec<&'static str>, overloads: &mut ::std::vec::Vec<::std::vec::Vec<#support::CommandParameter>>) -> ::levilamina::Result<()> {
                #support::append_routes(prefix, path, overloads, &[#(#shapes,)*])
            }
            fn __decode(invocation: &mut ::levilamina::plugin::command::Invocation<'_>, path: &mut ::std::vec::Vec<&'static str>) -> ::levilamina::Result<Self::Args> {
                let key = #support::command_arg_key(path, #support::ROUTE_WORD);
                let word = invocation.__command_arg(&key)?
                    .and_then(::levilamina::NbtValue::as_str)
                    .ok_or_else(|| ::levilamina::Error::new(::std::format!("expected a subcommand word at '{key}'")))?;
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
