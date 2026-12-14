# 表单

??? note "abi.h 里的分节说明"

    **§G 表单（异步的结果回调）（`§G forms (async result callback)`）**

## 槽位 {#slots}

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

kind：0=SimpleForm 1=CustomForm 2=ModalForm。form_snbt 描述表单（见 docs/api/gui）。
被接受的表单会在 mod 仍然加载时、以 `user` 恰好调用 `cb` 或 `release` 之一一次：在服务器线程上用答复
调用 `cb`，或在答复永远不会送达时（mod 已禁用或正在卸载）调用 `release`。`release` 可以为 NULL。
被拒绝的表单（返回 false）两者都不调用，`user` 仍归调用方所有。

- 调用形式：`api->form_send(mod, sel, kind, form_snbt, cb, user, release)`
- 参数：
    - mod : `PierModHandle`
    - sel : `PierPlayerSel`
    - kind : `int32_t`
    - form_snbt : `PierStr`
    - cb : `PierFormResultCb`
    - user : `void*`
    - release : `PierReleaseFn`
- 返回值类型：`bool`
- 所在分节：§G 表单（异步的结果回调）（`§G forms (async result callback)`）
- 表内序号：第 152 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`SendForm`](../go/form.md#SendForm)
    - Zig：[`gui.SimpleForm.send`](../zig/form.md#gui.SimpleForm.send)、[`gui.ModalForm.send`](../zig/form.md#gui.ModalForm.send)、[`gui.CustomForm.send`](../zig/form.md#gui.CustomForm.send)

## 类型 {#types}

### `PierFormResultCb` {#PierFormResultCb}

```c
typedef void (*PierFormResultCb)(void* user, PierStr result_snbt);
```

表单的结果回调。玩家回应（或者表单被取消）时，在服务器线程上调用**一次**。`result_snbt` 的形状：

```text
cancelled       : {cancelled:1b, reason:N}
SimpleForm      : {button:N}
CustomForm      : {values:{<name>: string|double|int64…}}
ModalForm       : {button:"upper"|"lower"}
```

如果玩家回应之前模组被禁用了，回调会被屏蔽，不会被调用。
