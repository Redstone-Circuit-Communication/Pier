# Forms

??? note "Section notes in abi.h"

    **§G forms (async result callback)**

## Slots {#slots}

### `form_send` {#form_send}

```c
bool (*form_send)(
    PierModHandle mod,
    PierPlayerSel sel,
    int32_t kind,
    PierStr form_snbt,
    PierFormResultCb cb,
    void* user,
    PierReleaseFn release
);
```

kind: 0=SimpleForm 1=CustomForm 2=ModalForm. `form_snbt` describes the form (see docs/api/gui). An accepted form calls exactly one of `cb` and `release` with `user`, once, while the mod is still loaded: `cb` with the answer, on the server thread, or `release` when the answer will never be delivered (the mod was disabled or is unloading). `release` may be NULL. A refused form (false) calls neither, and `user` stays the caller's.

- Call: `api->form_send(mod, sel, kind, form_snbt, cb, user, release)`
- Parameters:
    - mod : `PierModHandle`
    - sel : `PierPlayerSel`
    - kind : `int32_t`
    - form_snbt : `PierStr`
    - cb : `PierFormResultCb`
    - user : `void*`
    - release : `PierReleaseFn`
- Return type: `bool`
- Section of abi.h: §G forms (async result callback)
- Position in the table: slot 152, counting from 0
- Callers in each binding:
    - Go: [`SendForm`](../go/form.md#SendForm)
    - Zig: [`gui.SimpleForm.send`](../zig/form.md#gui.SimpleForm.send), [`gui.ModalForm.send`](../zig/form.md#gui.ModalForm.send), [`gui.CustomForm.send`](../zig/form.md#gui.CustomForm.send)

## Types {#types}

### `PierFormResultCb` {#PierFormResultCb}

```c
typedef void (*PierFormResultCb)(void* user, PierStr result_snbt);
```

Form result callback. Invoked ONCE on the server thread when the player responds (or the form is cancelled). `result_snbt`:

```text
cancelled       : {cancelled:1b, reason:N}
SimpleForm      : {button:N}
CustomForm      : {values:{<name>: string|double|int64…}}
ModalForm       : {button:"upper"|"lower"}
```

Muted (never called) if the mod is disabled before the player responds.
