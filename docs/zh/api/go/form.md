# Go：表单

## 函数 {#functions}

### `SendForm` {#SendForm}

```go
func SendForm(player PlayerSel, kind int32, formSNBT string, fn func(result string)) error
```

向玩家显示表单。玩家作答或关闭表单时，`fn` 在服务端线程上收到 SNBT 格式的结果。如果模组已被禁用或卸载，宿主就不再调用 `fn`。

- 参数：
    - player : `PlayerSel`
    - kind : `int32`
    - formSNBT : `string`
    - fn : `func(result string)`
- 返回值类型：`error`
- 对应槽位：[`form_send`](../cpp/form.md#form_send)
