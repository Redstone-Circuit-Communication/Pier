# levilamina::plugin · 插件功能

向宿主注册行为的模组开发 API。

包括 `event` 监听器、`command` 注册、`gui` 表单、`packet` 拦截器和仅客户端可用的输入 API。

## Modules {#modules}

```rust
pub mod client;
pub mod command;
pub mod event;
pub mod gui;
pub mod packet;
```
