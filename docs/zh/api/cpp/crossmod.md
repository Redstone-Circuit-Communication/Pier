# 跨模组：总线、服务与快速通道

??? note "abi.h 里的分节说明"

    **跨模组事件总线（`Cross-mod event bus`）**

    加载器为什么自己持有订阅表、不让模组之间交换指针，见上面的 `PierBusCb`。这四个槽位都是线程安全的；回调在发布方的线程上运行。

    模组收不到自己发布的消息。原因有两个：想通知自己的模组可以直接调用自己的函数；而自己投递给自己，是唯一一种任何深度上限都分不清它和正常工作的循环。跨模组的循环（A 发布 → B 的处理函数发布 → A 的处理函数发布 → ……）由深度上限截住：碰到上限时，最内层的那次发布被丢弃，并记一次日志。

    **跨模组服务注册表（查询式调用）（`Cross-mod service registry (query-style calls)`）**

    总线是单向广播；服务是请求和响应。两者在每个方面的形状都不同，所以分成两张表，没有合成一张：

    - 每个名字的提供方：总线任意多个；服务恰好一个
    - 没人注册时：总线一切正常；服务是调用方要处理的错误
    - 返回值：总线没有；服务的全部意义就在返回值
    - 顺序：总线没有定义，也不能依赖；服务不涉及

    注册是**独占**的。两个模组都回答 `plot:can`，得到的是一个有歧义的答案，调用方没办法选，所以第二个注册的会被明确拒绝。如果悄悄地以最后一个为准，答案就取决于模组的加载顺序，而加载顺序没有人控制，装一个不相干的模组都可能改变它。

    归属的做法和总线、表单一样，用 `weak_ptr` 加票据：加载器持有表，调用路径在进入提供方的 dylib 之前，立刻重新确认提供方还在。

    同步执行，在调用方的线程上，没有超时。提供方阻塞时，和其他任何回调一样阻塞服务器线程；如果回调还在运行就返回「超时」，调用方拿到的是一个错误的答案，提供方也照样还在运行。

    **同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）**

    追加了五个槽位，没有改动 `PIER_ABI_VERSION`：单纯的追加不算版本变化，`struct_size` 才是准确的关卡。

    两个方向都成立。新加载器运行旧模组：旧表是新表逐字节相同的前缀，模组够不着这五个槽位，照常工作。新模组配旧加载器：SDK 运行时初始化时比较 `struct_size`，发现加载器的表比它编译时用的短，于是拒绝加载。这是正确的结果，因为在没有 `lane_publish` 的加载器上读那个单元会越界。

    简单地说：版本号记录「语义变了」，`struct_size` 记录「表变长了」。这次改动只属于后者。

    见上面 `PierLaneDesc` 处的长注释。一句话概括：服务是跨语言的 (名字, JSON) -> JSON 通道；快速通道直接调用函数表，只在两边由同一个工具链构建时成立；指纹对不上时一个指针都不交出，使用方退回到服务通道。

    只能在服务器线程调用。

    **追加：批量读写方块（`Appended: bulk block reads and writes`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

    **ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）**

    宿主的函数表如果在其中某个槽位之前就结束了，会拒绝照着它编译的 mod。

## 槽位 {#slots}

### `bus_subscribe` {#bus_subscribe}

```c
uint64_t (*bus_subscribe)(PierModHandle mod, PierStr topic, PierBusCb cb, void* user);
```

让 `mod` 订阅 `topic`。返回订阅 id（大于 0）；主题为空或过长、回调为空，或者模组不认识时返回 0。模组卸载时，订阅会自动删除。

- 调用形式：`api->bus_subscribe(mod, topic, cb, user)`
- 参数：
    - mod : `PierModHandle`
    - topic : `PierStr`
    - cb : `PierBusCb`
    - user : `void*`
- 返回值类型：`uint64_t`
- 所在分节：跨模组事件总线（`Cross-mod event bus`）
- 表内序号：第 256 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BusSubscribe`](../go/crossmod.md#BusSubscribe)
    - Zig：[`busSubscribe`](../zig/crossmod.md#busSubscribe)

### `bus_unsubscribe` {#bus_unsubscribe}

```c
bool (*bus_unsubscribe)(PierModHandle mod, uint64_t sub_id);
```

删除这个模组的一个订阅。只作用于调用方自己，一个模组不能取消另一个模组的订阅。真的删除了一个订阅时返回 true。在回调内部（包括自己的回调里）调用也是安全的。

- 调用形式：`api->bus_unsubscribe(mod, sub_id)`
- 参数：
    - mod : `PierModHandle`
    - sub_id : `uint64_t`
- 返回值类型：`bool`
- 所在分节：跨模组事件总线（`Cross-mod event bus`）
- 表内序号：第 257 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Subscription.Unsubscribe`](../go/crossmod.md#Subscription.Unsubscribe)、[`Raw.BusUnsubscribe`](../go/raw.md#Raw.BusUnsubscribe)
    - Zig：[`Subscription.unsubscribe`](../zig/crossmod.md#Subscription.unsubscribe)

### `bus_publish` {#bus_publish}

```c
uint32_t (*bus_publish)(PierModHandle mod, PierStr topic, PierStr payload);
```

把 `payload` 投递给订阅了 `topic` 的每一个**其他**模组。返回实际运行了多少个订阅者（0 是正常的，表示没有人在听）。订阅者的返回值被忽略。

- 调用形式：`api->bus_publish(mod, topic, payload)`
- 参数：
    - mod : `PierModHandle`
    - topic : `PierStr`
    - payload : `PierStr`
- 返回值类型：`uint32_t`
- 所在分节：跨模组事件总线（`Cross-mod event bus`）
- 表内序号：第 258 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BusPublish`](../go/crossmod.md#BusPublish)、[`Raw.BusPublish`](../go/raw.md#Raw.BusPublish)
    - Zig：[`busPublish`](../zig/crossmod.md#busPublish)

### `bus_publish_vetoable` {#bus_publish_vetoable}

```c
bool (*bus_publish_vetoable)(
    PierModHandle mod, PierStr topic, PierStr payload, uint32_t* out_delivered);
```

同上，但会收集否决位：任何一个订阅者返回 true，就返回 true。每个订阅者照样都会运行，不会提前结束，所以无论前面有没有订阅者拒绝，观察者看到的都是一样完整的消息流。`out_delivered` 可以为 NULL。

- 调用形式：`api->bus_publish_vetoable(mod, topic, payload, out_delivered)`
- 参数：
    - mod : `PierModHandle`
    - topic : `PierStr`
    - payload : `PierStr`
    - out_delivered : `uint32_t*`
- 返回值类型：`bool`
- 所在分节：跨模组事件总线（`Cross-mod event bus`）
- 表内序号：第 259 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BusPublishVetoable`](../go/crossmod.md#BusPublishVetoable)、[`Raw.BusPublishVetoable`](../go/raw.md#Raw.BusPublishVetoable)
    - Zig：[`busPublishVetoable`](../zig/crossmod.md#busPublishVetoable)

### `bus_subscriber_count` {#bus_subscriber_count}

```c
uint32_t (*bus_subscriber_count)(PierStr topic);
```

一个主题当前有多少订阅者，所有模组加在一起。用来在没人会读的时候，省掉构造载荷的开销。

- 调用形式：`api->bus_subscriber_count(topic)`
- 参数：
    - topic : `PierStr`
- 返回值类型：`uint32_t`
- 所在分节：跨模组事件总线（`Cross-mod event bus`）
- 表内序号：第 260 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BusSubscriberCount`](../go/crossmod.md#BusSubscriberCount)、[`Raw.BusSubscriberCount`](../go/raw.md#Raw.BusSubscriberCount)
    - Zig：[`busSubscriberCount`](../zig/crossmod.md#busSubscriberCount)

### `service_register` {#service_register}

```c
uint64_t (*service_register)(
    PierModHandle mod, PierStr name, PierServiceCb cb, void* user);
```

把 `mod` 注册为 `name` 的提供方。返回注册 id（大于 0）；名字为空、过长或者已被占用，回调为空，或者模组不认识时返回 0。卸载时自动删除。

- 调用形式：`api->service_register(mod, name, cb, user)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - cb : `PierServiceCb`
    - user : `void*`
- 返回值类型：`uint64_t`
- 所在分节：跨模组服务注册表（查询式调用）（`Cross-mod service registry (query-style calls)`）
- 表内序号：第 262 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`RegisterService`](../go/crossmod.md#RegisterService)
    - Zig：[`registerService`](../zig/crossmod.md#registerService)

### `service_unregister` {#service_unregister}

```c
bool (*service_unregister)(PierModHandle mod, uint64_t reg_id);
```

删除这个模组的一项注册。只作用于调用方自己，一个模组不能注销另一个模组的服务。

- 调用形式：`api->service_unregister(mod, reg_id)`
- 参数：
    - mod : `PierModHandle`
    - reg_id : `uint64_t`
- 返回值类型：`bool`
- 所在分节：跨模组服务注册表（查询式调用）（`Cross-mod service registry (query-style calls)`）
- 表内序号：第 263 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ServiceRegistration.Unregister`](../go/crossmod.md#ServiceRegistration.Unregister)、[`Raw.ServiceUnregister`](../go/raw.md#Raw.ServiceUnregister)
    - Zig：[`ServiceRegistration.unregister`](../zig/crossmod.md#ServiceRegistration.unregister)

### `service_call` {#service_call}

```c
int32_t (*service_call)(
    PierModHandle mod, PierStr name, PierStr request, void* ctx, PierStrSink reply);
```

用 `request` 调用名为 `name` 的服务，提供方的回答通过 `reply` 送回。返回某个 `PIER_SERVICE_*`。模组不能调用自己的服务：它可以直接调用自己的函数，而自己调用自己是最难看清的一种循环。

- 调用形式：`api->service_call(mod, name, request, ctx, reply)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - request : `PierStr`
    - ctx : `void*`
    - reply : `PierStrSink`
- 返回值类型：`int32_t`
- 所在分节：跨模组服务注册表（查询式调用）（`Cross-mod service registry (query-style calls)`）
- 表内序号：第 264 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`CallService`](../go/crossmod.md#CallService)、[`CallServiceOptional`](../go/crossmod.md#CallServiceOptional)、[`Raw.ServiceCall`](../go/raw.md#Raw.ServiceCall)
    - Zig：[`callService`](../zig/crossmod.md#callService)

### `service_list` {#service_list}

```c
void (*service_list)(void* ctx, PierStrSink sink);
```

所有已注册的服务，以 JSON 数组给出，每一项是 `{"name":…,"mod":…}`。用于诊断，也方便调用方在构造请求之前先确认有没有人能回答。

- 调用形式：`api->service_list(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 所在分节：跨模组服务注册表（查询式调用）（`Cross-mod service registry (query-style calls)`）
- 表内序号：第 265 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ListServices`](../go/crossmod.md#ListServices)、[`ServiceExists`](../go/crossmod.md#ServiceExists)、[`Raw.ServiceList`](../go/raw.md#Raw.ServiceList)
    - Zig：[`listServicesJson`](../zig/crossmod.md#listServicesJson)

### `lane_publish` {#lane_publish}

```c
uint64_t (*lane_publish)(PierModHandle mod, PierStr name, PierLaneDesc const* desc);
```

发布一个快速通道。和 `service_register` 一样是独占的：名字已被占用时返回 0，并在日志里写出现在占着这个名字的模组。返回发布 id（大于 0），卸载时自动撤回。

- 调用形式：`api->lane_publish(mod, name, desc)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - desc : `PierLaneDesc const*`
- 返回值类型：`uint64_t`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 271 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`PublishLane`](../go/crossmod.md#PublishLane)
    - Zig：[`lane.publish`](../zig/crossmod.md#lane.publish)

### `lane_unpublish` {#lane_unpublish}

```c
bool (*lane_unpublish)(PierModHandle mod, uint64_t pub_id);
```

撤回这个模组拥有的一个快速通道。对每一个还没归还的租约调用 `release`，并清除存活标记，这样使用方下一次检查就会发现通道已经没了，不会再通过一个失效的指针跳转。

- 调用形式：`api->lane_unpublish(mod, pub_id)`
- 参数：
    - mod : `PierModHandle`
    - pub_id : `uint64_t`
- 返回值类型：`bool`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 272 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`LanePublication.Withdraw`](../go/crossmod.md#LanePublication.Withdraw)、[`Raw.LaneUnpublish`](../go/raw.md#Raw.LaneUnpublish)
    - Zig：[`lane.Publication.withdraw`](../zig/crossmod.md#lane.Publication.withdraw)

### `lane_acquire` {#lane_acquire}

```c
int32_t (*lane_acquire)(
    PierModHandle mod, PierStr name, uint64_t want_fingerprint, PierLaneRef* out);
```

获取一个通道。want_fingerprint 必须是消费方自己算出的值。

 0 不是有效的指纹，总是得到 PIER_LANE_FINGERPRINT。它不能表示“跳过检查”：这个调用交出的是原始的
 vtable 和数据指针，消费方随后按自己的表偏移去调用，跳过检查就是类型混淆。要查看有哪些通道、它们的
 指纹是什么，用 lane_list，它不交出任何指针。

 返回一个 PIER_LANE_* 值。获取成功后必须调用 lane_release，否则提供方的状态会一直被保留。

 线程：任何线程都可以调用。加载器用一把锁串行化它的通道表，所以租约可以在服务器线程获取，
 在区块工作线程上使用和归还。提供方的 retain 和 release 钩子也会在那个线程上运行。

- 调用形式：`api->lane_acquire(mod, name, want_fingerprint, out)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - want_fingerprint : `uint64_t`
    - out : `PierLaneRef*`
- 返回值类型：`int32_t`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 273 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`AcquireLane`](../go/crossmod.md#AcquireLane)
    - Zig：[`lane.acquire`](../zig/crossmod.md#lane.acquire)

### `lane_release` {#lane_release}

```c
bool (*lane_release)(PierModHandle mod, uint64_t lease);
```

归还一份租约。只能归还本 mod 持有的租约。提供方已经不在时返回 false：那时加载器已经替它调用过
 release，再调用一次就是重复释放。和 lane_acquire 一样，任何线程都可以调用。

- 调用形式：`api->lane_release(mod, lease)`
- 参数：
    - mod : `PierModHandle`
    - lease : `uint64_t`
- 返回值类型：`bool`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 274 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`LaneLease.Release`](../go/crossmod.md#LaneLease.Release)、[`Raw.LaneRelease`](../go/raw.md#Raw.LaneRelease)
    - Zig：[`lane.Lease.release`](../zig/crossmod.md#lane.Lease.release)

### `lane_list` {#lane_list}

```c
void (*lane_list)(void* ctx, PierStrSink sink);
```

所有快速通道，以 JSON 数组给出：`[{"name":…,"mod":…,"fingerprint":"0x…","protocol":1,"leases":N,"alive":true}]`

- 调用形式：`api->lane_list(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 275 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Lanes`](../go/crossmod.md#Lanes)、[`Raw.LaneList`](../go/raw.md#Raw.LaneList)
    - Zig：[`lane.list`](../zig/crossmod.md#lane.list)、[`lane.listJson`](../zig/crossmod.md#lane.listJson)

### `service_caller` {#service_caller}

```c
void (*service_caller)(void* ctx, PierStrSink sink);
```

正在运行的这个服务回调，是谁调用的。

服务回调只收到请求，不知道发送方是谁，所以按请求里的某个名字（所有者、执行操作的玩家）做判断的提供方，等于相信请求说的是实话。这个槽位让提供方可以改为去问宿主：在 `PierServiceCb` 里，输出回调收到调用栈上那次 `service_call` 所属模组的清单名。调用会嵌套，报告的是最内层的那一次。

在回调之外，或者调用没有带模组句柄时，输出回调一次都不会被调用；提供方由此知道它无法确定请求来自谁，不会把请求算到一个空名字头上。它读的是线程局部变量，所以可以在任何线程调用；回调换了线程就会丢掉归属，在那种情况下这正是正确的回答。

- 调用形式：`api->service_caller(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 所在分节：追加：批量读写方块（`Appended: bulk block reads and writes`）
- 表内序号：第 294 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ServiceCaller`](../go/crossmod.md#ServiceCaller)、[`Raw.ServiceCaller`](../go/raw.md#Raw.ServiceCaller)
    - Zig：[`serviceCaller`](../zig/crossmod.md#serviceCaller)

### `service_call_bound` {#service_call_bound}

```c
int32_t (*service_call_bound)(PierModHandle mod, PierStr name, PierStr owner, uint64_t registration,
                             PierStr request, void* ctx, PierStrSink reply);
```

与 service_call 相同，但在同一把锁内解析名字，并核对提供方的清单名和注册 ID。端点过期或不匹配时
 返回 NOT_FOUND。

- 调用形式：`api->service_call_bound(mod, name, owner, registration, request, ctx, reply)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - owner : `PierStr`
    - registration : `uint64_t`
    - request : `PierStr`
    - ctx : `void*`
    - reply : `PierStrSink`
- 返回值类型：`int32_t`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 392 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ServiceCallBound`](../go/raw.md#Raw.ServiceCallBound)

### `script_event_send` {#script_event_send}

```c
int32_t (*script_event_send)(PierStr id, PierStr message);
```

以服务器的身份触发脚本事件 `id`，附带文字 `message`：所有行为包的脚本都能在 system.afterEvents.scriptEventReceive 里听到，来源类型是 Server。`id` 要带命名空间，例如 "mypack:hello"。`message` 原样送达；/scriptevent 触发的是同一个事件，但会展开文字里的选择器，而且没有开启作弊时会被拒绝。
返回引擎里有多少个脚本事件监听者收到了它；没有服务端存档，或者 id 没有命名空间时是 -1。脚本引擎整个只算一个监听者，所有脚本共用，所以这个数不代表有脚本订阅了：需要确认的 mod，让自己的行为包回一句。只能在服务器线程调用。

- 调用形式：`api->script_event_send(id, message)`
- 参数：
    - id : `PierStr`
    - message : `PierStr`
- 返回值类型：`int32_t`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 399 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ScriptEventSend`](../go/raw.md#Raw.ScriptEventSend)

## 宏 {#macros}

### `PIER_LANE_PROTOCOL` {#PIER_LANE_PROTOCOL}

```c
#define PIER_LANE_PROTOCOL 1u
```

快速通道的协议版本。和 `PIER_ABI_VERSION` 分开：通道的形状独立演进，不匹配时的处理也不一样（只拒绝这一条通道，不拒绝整个模组）。

## 类型 {#types}

### `PierBusCb` {#PierBusCb}

```c
typedef bool (*PierBusCb)(void* user, PierStr topic, PierStr payload);
```

订阅者回调。`topic` 和 `payload` 在调用期间是借来的，调用之后还要用的东西必须复制一份。

返回值是否决，只对 `bus_publish_vetoable` 有效：

- true = 「拒绝这件事」
- false = 「没有意见」

`bus_publish` 完全忽略返回值。有意没有提供把拒绝变回同意的办法：订阅者只能收紧，永远不能放松。如果允许一个模组推翻另一个模组的拒绝，那就是**最后**运行的订阅者说了算，而订阅者的顺序，两个模组都控制不了。

在发布消息的那个线程上调用。所属模组卸载以后，或者被禁用期间，永远不会被调用。

### `PierServiceCb` {#PierServiceCb}

```c
typedef bool (*PierServiceCb)(
    void* user, PierStr name, PierStr request, void* ctx, PierStrSink reply);
```

跨 mod 服务注册表的提供方回调（查询式调用，区别于总线的单向广播）。

通过 `reply(ctx, ...)` 写入答复——恰好一次——并返回 true。返回 false 表示失败；之前写入的内容会作为
错误文本交给调用方，这样“没有这个地块”和“数据库挂了”在调用处才能区分开。

`request` 和 `reply` 是两个 mod 私下约定的不透明 UTF-8，加载器从不查看其内容。

在调用方线程上、于 `service_call` 内同步运行。提供方在两个阶段会应答：加载期间、首次启用之前——
因为 LeviLamina 要等所有 on_load 都跑完才启用 mod，而消费方可能在自己的 on_load 中解析服务；以及启用期间。
一旦被禁用过或正在卸载，调用直接返回 PIER_SERVICE_NOT_FOUND，不会调用它。

### `PierLaneRefFn` {#PierLaneRefFn}

```c
typedef void (*PierLaneRefFn)(void* data);
```

引用计数钩子，在提供方自己的动态库中执行。加载器在 lane_acquire 和 lane_release 中调用它们；提供方
 卸载或调用 lane_unpublish 时，会为每个未归还的租约调用 release。发布本身不持有计数：加载器从不为交给
 lane_publish 的数据调用 release，提供方在取消发布后自己回收。它们不能回调加载器（任何 lane_* 槽位），
 否则会自锁。典型的实现是对提供方自己的引用计数做一次原子加或减，不碰任何锁。它们可能在任何线程上
 运行：lane_acquire 和 lane_release 可以在任何线程调用。

### `PierLaneDesc` {#PierLaneDesc}

```c
typedef struct PierLaneDesc
{
    /** sizeof(PierLaneDesc); same discipline as PierApi::struct_size. */
    uint32_t struct_size;
    /** Must equal PIER_LANE_PROTOCOL or publish is refused. */
    uint32_t protocol;
    /** Build fingerprint. 0 is reserved (it would mean "anyone may connect") and
     *  must not be used. */
    uint64_t fingerprint;
    /** The provider's state pointer, typically a raw pointer handed out by a
     *  reference-counted object. The loader does not interpret it. */
    void* data;
    /** C-layout function table. The loader neither interprets nor copies it; the
     *  provider must keep it alive until the lane is withdrawn (static storage,
     *  or an allocation deliberately never reclaimed). */
    void const* vtable;
    /** May be NULL, in which case leases are not counted and the alive flag is the
     *  only guard. */
    PierLaneRefFn retain;
    PierLaneRefFn release;
} PierLaneDesc;
```

提供方发布快速通道时用来描述它的结构。每个字段都由提供方填写，加载器只负责传递。

### `PierLaneRef` {#PierLaneRef}

```c
typedef struct PierLaneRef
{
    /** sizeof(PierLaneRef), filled in by the caller before the call; the loader
     *  uses it to decide which trailing fields to write. The direction is the
     *  reverse of elsewhere because here the loader writes the caller's
     *  struct. */
    uint32_t struct_size;
    /** Used when returning the lease. 0 means nothing was acquired. */
    uint64_t lease;
    /** The provider's fingerprint. Filled in even on mismatch, for diagnostics: an
     *  operator needs to read "these two mods were built by different
     *  compilers", not the word "mismatch". */
    uint64_t fingerprint;
    void* data;
    void const* vtable;
    /**
     * Liveness flag owned by the loader; non-zero means the provider is still
     * there. The cell is never freed, so reading it after the provider unloads
     * is still legal, which is the entire reason it exists. Read it with acquire
     * before each call (the writer uses a release store; a relaxed load paired
     * with a release store does not synchronize-with).
     *
     * NULL when the fingerprint did not match.
     */
    uint32_t const* alive;
    /**
     * In-call counter, also owned by the loader and never freed. The consumer
     * increments it before entering a provider entry point and decrements after
     * returning.
     *
     * alive only rules out "the provider was already gone before the call"; it
     * does not close the window between the check and the call. Server-thread-
     * only calling rules out concurrent unload but not reentrant unload: a
     * provider entry point dispatches a command, that command unloads the
     * provider, and FreeLibrary happens underneath a stack frame still sitting
     * in provider code.
     *
     * The loader reads this counter first thing in unload and refuses to unload
     * with a reason when it is non-zero, rather than unloading and crashing.
     *
     * Raise it and then read `alive`, both sequentially consistent. The loader
     * clears `alive` and then reads this one, and with a weaker order each side
     * may miss what the other wrote.
     *
     * Appended field, guarded by struct_size: an older consumer's struct_size
     * does not reach here, the loader does not write it, and its behavior is
     * unchanged.
     */
    uint32_t* busy;
} PierLaneRef;
```

`lane_acquire` 产出的结果。

## `PIER_SERVICE_*` {#PIER_SERVICE_OK-group}

`service_call` 的返回码。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_SERVICE_OK"></span>`PIER_SERVICE_OK` | `0` | 提供方运行了，并写了回答 |
| <span id="PIER_SERVICE_NOT_FOUND"></span>`PIER_SERVICE_NOT_FOUND` | `1` | 现在没有人提供：不存在、已禁用或正在卸载 |
| <span id="PIER_SERVICE_ERROR"></span>`PIER_SERVICE_ERROR` | `2` | 提供方返回了 false；回答里是它的错误信息 |
| <span id="PIER_SERVICE_REFUSED"></span>`PIER_SERVICE_REFUSED` | `3` | 名字不合法、调用了自己，或者超过了调用深度上限 |

## `PIER_LANE_*` {#PIER_LANE_OK-group}

`lane_acquire` 的返回值。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_LANE_OK"></span>`PIER_LANE_OK` | `0` | 获取成功；`out` 已经填好 |
| <span id="PIER_LANE_NOT_FOUND"></span>`PIER_LANE_NOT_FOUND` | `1` | 没有模组发布这个名字（那个模组没有安装） |
| <span id="PIER_LANE_FINGERPRINT"></span>`PIER_LANE_FINGERPRINT` | `2` | 已经发布，但指纹不同；降级处理，什么都不交出 |
| <span id="PIER_LANE_REFUSED"></span>`PIER_LANE_REFUSED` | `3` | 名字不合法、获取了自己的通道、提供方被禁用，或者协议不匹配 |
