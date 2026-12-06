# levilamina::game::entity · 实体

实体：所有用 `ActorUniqueID` 指定的东西，玩家也包括在内。

**id 是身份，不是指针**

一个 [`Entity`](entity.md#Entity) 只存一个 `i64`。宿主每次调用都重新查一遍活动实体表，所以 `Entity` 值可以跨刻保存：实体死掉以后，调用返回 `Err`，不会跳进已经释放的内存。代价是每次调用一次查找，所以热路径要自己缓存结果。

**玩家要经过这里才能用实体的能力**

`Player::as_entity()` 经 `player_resolve` 取得 id。反过来不成立：一个实体 id 不一定是玩家，也没有槽位能把 id 解析回选择器。

## `Entity` {#Entity}

```rust
pub struct Entity(/* private */);
```

一个实体。`ActorUniqueID` 的零开销包装。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`Hash`、`PartialOrd`、`Ord`、`Display`

### `Entity::display_nbt` {#Entity.display_nbt}

```rust
pub fn display_nbt(&self, path: &[NbtPathPart<'_>]) -> Result<String>
```

按聊天栏样式显示实体的存档 NBT。传入 `&[]` 显示整个标签。

- 参数：
    - path : `&[NbtPathPart<'_>]`
- 返回值类型：`Result<String>`

### `Entity::from_id` {#Entity.from_id}

```rust
pub fn from_id(id: i64) -> Entity
```

按运行时实体 ID 创建句柄，创建时不检查该实体是否已加载。

- 参数：
    - id : `i64`
- 返回值类型：`Entity`

### `Entity::id` {#Entity.id}

```rust
pub fn id(&self) -> i64
```

返回运行时实体 ID。

- 返回值类型：`i64`

### `Entity::list` {#Entity.list}

```rust
pub fn list(dim: Option<i32>) -> Vec<ActorEntry>
```

列出活着的实体。`dim` 为 `None` 时覆盖所有维度。

这个槽位没有失败位，世界没就绪时什么都不报告，所以表为空，既可能是这个维度里没有实体，也可能是世界还没起来；调用方用 `Host::gaming_status()` 区分两者。

- 参数：
    - dim : `Option<i32>`
- 返回值类型：`Vec<ActorEntry>`
- 对应槽位：[`list_actors`](../cpp/entity.md#list_actors)、[`list_actors`](../cpp/entity.md#list_actors)

### `Entity::exists` {#Entity.exists}

```rust
pub fn exists(&self) -> bool
```

这个 id 是否仍然指向一个活着的实体。

判断依据是能不能读到类型名：每个能解析到的实体都有类型名，解析不到的会让 `actor_get_str` 返回 false。

- 返回值类型：`bool`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::snapshot` {#Entity.snapshot}

```rust
pub fn snapshot(&self) -> Result<NbtValue>
```

以 NBT 复合标签读取实体当前的存档数据。

- 返回值类型：`Result<NbtValue>`
- 对应槽位：[`actor_snapshot`](../cpp/entity.md#actor_snapshot)

### `Entity::num` {#Entity.num}

```rust
pub fn num(&self, prop: i32) -> Result<f64>
```

读取一个 `PIER_APROP_*` 数值属性。

- 参数：
    - prop : `i32`
- 返回值类型：`Result<f64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::text` {#Entity.text}

```rust
pub fn text(&self, prop: i32) -> Result<String>
```

读取一个 `PIER_ASTR_*` 字符串属性。

- 参数：
    - prop : `i32`
- 返回值类型：`Result<String>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::pos` {#Entity.pos}

```rust
pub fn pos(&self) -> Result<PositionF64>
```

位置，取自 `Actor::getPosition`。玩家的脚下坐标见 [`Entity::feet_pos`](entity.md#Entity.feet_pos)。

- 返回值类型：`Result<PositionF64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::feet_pos` {#Entity.feet_pos}

```rust
pub fn feet_pos(&self) -> Result<PositionF64>
```

返回实体脚部的世界坐标。

- 返回值类型：`Result<PositionF64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::head_pos` {#Entity.head_pos}

```rust
pub fn head_pos(&self) -> Result<PositionF64>
```

返回实体头部的世界坐标。

- 返回值类型：`Result<PositionF64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::velocity` {#Entity.velocity}

```rust
pub fn velocity(&self) -> Result<PositionF64>
```

以 `(x, y, z)` 分量返回实体速度。

- 返回值类型：`Result<PositionF64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::view_vector` {#Entity.view_vector}

```rust
pub fn view_vector(&self) -> Result<PositionF64>
```

视线方向的单位向量。

- 返回值类型：`Result<PositionF64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::rotation` {#Entity.rotation}

```rust
pub fn rotation(&self) -> Result<(f64, f64)>
```

`(pitch, yaw)`，即俯仰角和偏航角。

- 返回值类型：`Result<(f64, f64)>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::act` {#Entity.act}

```rust
pub fn act(&self, action: i32, sarg: &str, a: f64, b: f64, c: f64) -> Result<String>
```

执行一个 `PIER_AACT_*` 动作，返回它的输出；大多数动作的输出是空字符串。

- 参数：
    - action : `i32`
    - sarg : `&str`
    - a : `f64`
    - b : `f64`
    - c : `f64`
- 返回值类型：`Result<String>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::kill` {#Entity.kill}

```rust
pub fn kill(&self) -> Result<()>
```

杀死此实体。

- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::despawn` {#Entity.despawn}

```rust
pub fn despawn(&self) -> Result<()>
```

直接移除此实体，跳过击杀操作。

- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::clear_effects` {#Entity.clear_effects}

```rust
pub fn clear_effects(&self) -> Result<()>
```

移除此实体的所有状态效果。

- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::stop_fire` {#Entity.stop_fire}

```rust
pub fn stop_fire(&self) -> Result<()>
```

熄灭此实体身上的火。

- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::remove_all_passengers` {#Entity.remove_all_passengers}

```rust
pub fn remove_all_passengers(&self) -> Result<()>
```

让骑乘此实体的所有乘客下车。

- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::heal` {#Entity.heal}

```rust
pub fn heal(&self, amount: f64) -> Result<()>
```

恢复指定数量的生命值。

- 参数：
    - amount : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::hurt` {#Entity.hurt}

```rust
pub fn hurt(&self, amount: f64) -> Result<()>
```

造成指定数值的普通伤害。

- 参数：
    - amount : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::burn` {#Entity.burn}

```rust
pub fn burn(&self, damage: f64) -> Result<()>
```

造成火焰伤害，不设置燃烧时长。

- 参数：
    - damage : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_on_fire` {#Entity.set_on_fire}

```rust
pub fn set_on_fire(&self, seconds: i32) -> Result<()>
```

按秒设置实体的燃烧时长。

- 参数：
    - seconds : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::teleport` {#Entity.teleport}

```rust
pub fn teleport(&self, x: f64, y: f64, z: f64) -> Result<()>
```

在同一个维度内传送到别处。

- 参数：
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)、[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::teleport_to` {#Entity.teleport_to}

```rust
pub fn teleport_to(&self, dim: i32, x: f64, y: f64, z: f64) -> Result<()>
```

传送到指定的维度。id 为 3 及以上的自定义维度也走这里。

- 参数：
    - dim : `i32`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_rotation` {#Entity.set_rotation}

```rust
pub fn set_rotation(&self, pitch: f64, yaw: f64) -> Result<()>
```

通过俯仰角和偏航角设置实体朝向。

- 参数：
    - pitch : `f64`
    - yaw : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::tags` {#Entity.tags}

```rust
pub fn tags(&self) -> Result<Vec<String>>
```

实体带有的标签，也就是 `/tag` 列出的那些。

- 返回值类型：`Result<Vec<String>>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::owner_id` {#Entity.owner_id}

```rust
pub fn owner_id(&self) -> Result<i64>
```

实体主人的 id，没有主人时为 -1。

- 返回值类型：`Result<i64>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::set_sitting` {#Entity.set_sitting}

```rust
pub fn set_sitting(&self, sitting: bool) -> Result<()>
```

设置实体是否坐下。

- 参数：
    - sitting : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::start_riding` {#Entity.start_riding}

```rust
pub fn start_riding(&self, vehicle: &Entity, force: bool) -> Result<()>
```

让这个实体骑上 `vehicle`；`force` 为真时即使载具没有空位也会骑上。

- 参数：
    - vehicle : `&Entity`
    - force : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::attribute_info` {#Entity.attribute_info}

```rust
pub fn attribute_info(&self, name: &str) -> Result<crate::data::types::AttributeValue>
```

按名字（例如 `"minecraft:health"` 或 `"minecraft:movement"`）读取一个属性的当前值、最小值、最大值和默认值。

- 参数：
    - name : `&str`
- 返回值类型：`Result<crate::data::types::AttributeValue>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_attribute` {#Entity.set_attribute}

```rust
pub fn set_attribute(&self, name: &str, value: f32) -> Result<()>
```

设置指定属性的当前值，例如 `minecraft:health`。

- 参数：
    - name : `&str`
    - value : `f32`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_attribute_max` {#Entity.set_attribute_max}

```rust
pub fn set_attribute_max(&self, name: &str, value: f32) -> Result<()>
```

设置指定属性的最大值。

- 参数：
    - name : `&str`
    - value : `f32`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_attribute_default` {#Entity.set_attribute_default}

```rust
pub fn set_attribute_default(&self, name: &str, value: f32) -> Result<()>
```

设置指定属性的默认值。

- 参数：
    - name : `&str`
    - value : `f32`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::attribute_names` {#Entity.attribute_names}

```rust
pub fn attribute_names(&self) -> Result<Vec<String>>
```

这个实体拥有的属性的名字，限于属性相关调用能叫出名字的那些。

- 返回值类型：`Result<Vec<String>>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_velocity` {#Entity.set_velocity}

```rust
pub fn set_velocity(&self, x: f64, y: f64, z: f64) -> Result<()>
```

使用给定的 `(x, y, z)` 分量替换实体速度。

- 参数：
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::apply_impulse` {#Entity.apply_impulse}

```rust
pub fn apply_impulse(&self, x: f64, y: f64, z: f64) -> Result<()>
```

按给定的 `(x, y, z)` 分量向实体施加冲量。

- 参数：
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_name_tag` {#Entity.set_name_tag}

```rust
pub fn set_name_tag(&self, name: &str) -> Result<()>
```

设置实体上方显示的名称。

- 参数：
    - name : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_name_tag_visible` {#Entity.set_name_tag_visible}

```rust
pub fn set_name_tag_visible(&self, on: bool) -> Result<()>
```

显示或隐藏实体上方的名称标签。

- 参数：
    - on : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_score_tag` {#Entity.set_score_tag}

```rust
pub fn set_score_tag(&self, text: &str) -> Result<()>
```

设置实体名称下方的计分文本。实体没有计分字段时返回错误。

- 参数：
    - text : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::add_tag` {#Entity.add_tag}

```rust
pub fn add_tag(&self, tag: &str) -> Result<bool>
```

添加标签，并返回标签集合是否发生变化。

- 参数：
    - tag : `&str`
- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::remove_tag` {#Entity.remove_tag}

```rust
pub fn remove_tag(&self, tag: &str) -> Result<bool>
```

移除标签，并返回标签集合是否发生变化。

- 参数：
    - tag : `&str`
- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::has_tag` {#Entity.has_tag}

```rust
pub fn has_tag(&self, tag: &str) -> Result<bool>
```

判断实体当前是否具有指定标签。

- 参数：
    - tag : `&str`
- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::add_effect` {#Entity.add_effect}

```rust
pub fn add_effect(
        &self,
        effect: &str,
        ticks: i32,
        amplifier: i32,
        visible: bool,
    ) -> Result<()>
```

添加一个状态效果。

- 参数：
    - effect : `&str`
    - ticks : `i32`
    - amplifier : `i32`
    - visible : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::remove_effect` {#Entity.remove_effect}

```rust
pub fn remove_effect(&self, effect: &str) -> Result<()>
```

移除实体身上指定的状态效果。

- 参数：
    - effect : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::attribute` {#Entity.attribute}

```rust
pub fn attribute(&self, name: &str) -> Result<f64>
```

读取一个属性的当前值，属性名的写法和 `minecraft:health` 一样。

- 参数：
    - name : `&str`
- 返回值类型：`Result<f64>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_variant` {#Entity.set_variant}

```rust
pub fn set_variant(&self, v: i32) -> Result<()>
```

设置此实体类型使用的变种值。

- 参数：
    - v : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_mark_variant` {#Entity.set_mark_variant}

```rust
pub fn set_mark_variant(&self, v: i32) -> Result<()>
```

设置此实体类型使用的花纹变种值。

- 参数：
    - v : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_persistent` {#Entity.set_persistent}

```rust
pub fn set_persistent(&self) -> Result<()>
```

将实体标为持久存在，使其免于常规自然消失。

- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_invisible` {#Entity.set_invisible}

```rust
pub fn set_invisible(&self, on: bool) -> Result<()>
```

设置实体是否隐形。

- 参数：
    - on : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_sneaking` {#Entity.set_sneaking}

```rust
pub fn set_sneaking(&self, on: bool) -> Result<()>
```

设置实体是否潜行。

- 参数：
    - on : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_skin_id` {#Entity.set_skin_id}

```rust
pub fn set_skin_id(&self, id: i32) -> Result<()>
```

设置实体元数据中的数值皮肤 ID。

- 参数：
    - id : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_strength` {#Entity.set_strength}

```rust
pub fn set_strength(&self, v: i32) -> Result<()>
```

设置此实体类型使用的力量值。

- 参数：
    - v : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_target` {#Entity.set_target}

```rust
pub fn set_target(&self, target: Entity) -> Result<()>
```

设置此实体的当前目标。

- 参数：
    - target : `Entity`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_owner` {#Entity.set_owner}

```rust
pub fn set_owner(&self, owner: Entity) -> Result<()>
```

设置拥有此实体的实体。

- 参数：
    - owner : `Entity`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::set_leash_holder` {#Entity.set_leash_holder}

```rust
pub fn set_leash_holder(&self, holder: Entity) -> Result<()>
```

设置牵引此实体的拴绳持有者。

- 参数：
    - holder : `Entity`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::execute_event` {#Entity.execute_event}

```rust
pub fn execute_event(&self, event: &str) -> Result<()>
```

运行实体类型定义的指定名称的实体事件。

- 参数：
    - event : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_action`](../cpp/entity.md#actor_action)

### `Entity::type_name` {#Entity.type_name}

```rust
pub fn type_name(&self) -> Result<String>
```

- 返回值类型：`Result<String>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::name_tag` {#Entity.name_tag}

```rust
pub fn name_tag(&self) -> Result<String>
```

显示在头顶上的名字。

- 返回值类型：`Result<String>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::score_tag` {#Entity.score_tag}

```rust
pub fn score_tag(&self) -> Result<String>
```

读取名称下方的计分文本。实体没有计分字段时返回错误。

- 返回值类型：`Result<String>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::filtered_name` {#Entity.filtered_name}

```rust
pub fn filtered_name(&self) -> Result<String>
```

经过脏话过滤以后的名字。

- 返回值类型：`Result<String>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::dimension` {#Entity.dimension}

```rust
pub fn dimension(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::health` {#Entity.health}

```rust
pub fn health(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::max_health` {#Entity.max_health}

```rust
pub fn max_health(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::speed` {#Entity.speed}

```rust
pub fn speed(&self) -> Result<f64>
```

当前的移动速度，单位是方块每刻。

- 返回值类型：`Result<f64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::fall_distance` {#Entity.fall_distance}

```rust
pub fn fall_distance(&self) -> Result<f64>
```

这一次下落已经落了多少格，着地时用来计算摔落伤害。

- 返回值类型：`Result<f64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::scale` {#Entity.scale}

```rust
pub fn scale(&self) -> Result<f64>
```

体型缩放，1.0 是原始大小。

- 返回值类型：`Result<f64>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::variant` {#Entity.variant}

```rust
pub fn variant(&self) -> Result<i32>
```

`variant` 数据值，含义随实体种类而不同。

- 返回值类型：`Result<i32>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::mark_variant` {#Entity.mark_variant}

```rust
pub fn mark_variant(&self) -> Result<i32>
```

`mark_variant` 数据值，编号和 [`Entity::variant`](entity.md#Entity.variant) 是两套。

- 返回值类型：`Result<i32>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::death_time` {#Entity.death_time}

```rust
pub fn death_time(&self) -> Result<i32>
```

死亡动画已经播放了多少刻。

- 返回值类型：`Result<i32>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_alive` {#Entity.is_alive}

```rust
pub fn is_alive(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_on_ground` {#Entity.is_on_ground}

```rust
pub fn is_on_ground(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_in_water` {#Entity.is_in_water}

```rust
pub fn is_in_water(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_in_lava` {#Entity.is_in_lava}

```rust
pub fn is_in_lava(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_on_fire` {#Entity.is_on_fire}

```rust
pub fn is_on_fire(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_invisible` {#Entity.is_invisible}

```rust
pub fn is_invisible(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_sneaking` {#Entity.is_sneaking}

```rust
pub fn is_sneaking(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_baby` {#Entity.is_baby}

```rust
pub fn is_baby(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_riding` {#Entity.is_riding}

```rust
pub fn is_riding(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_tame` {#Entity.is_tame}

```rust
pub fn is_tame(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_persistent` {#Entity.is_persistent}

```rust
pub fn is_persistent(&self) -> Result<bool>
```

不会因为离玩家太远而被清除。

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_leashed` {#Entity.is_leashed}

```rust
pub fn is_leashed(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_invulnerable` {#Entity.is_invulnerable}

```rust
pub fn is_invulnerable(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_frozen` {#Entity.is_frozen}

```rust
pub fn is_frozen(&self) -> Result<bool>
```

返回实体在细雪中的冻结程度是否已达到上限。

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_in_love` {#Entity.is_in_love}

```rust
pub fn is_in_love(&self) -> Result<bool>
```

处在繁殖状态。

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_in_rain` {#Entity.is_in_rain}

```rust
pub fn is_in_rain(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_in_snow` {#Entity.is_in_snow}

```rust
pub fn is_in_snow(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_in_thunderstorm` {#Entity.is_in_thunderstorm}

```rust
pub fn is_in_thunderstorm(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::has_totem` {#Entity.has_totem}

```rust
pub fn has_totem(&self) -> Result<bool>
```

主手或副手拿着不死图腾。

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::has_passenger` {#Entity.has_passenger}

```rust
pub fn has_passenger(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_sprinting` {#Entity.is_sprinting}

```rust
pub fn is_sprinting(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_swimming` {#Entity.is_swimming}

```rust
pub fn is_swimming(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_sleeping` {#Entity.is_sleeping}

```rust
pub fn is_sleeping(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_sitting` {#Entity.is_sitting}

```rust
pub fn is_sitting(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_angry` {#Entity.is_angry}

```rust
pub fn is_angry(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::strength` {#Entity.strength}

```rust
pub fn strength(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_player` {#Entity.is_player}

```rust
pub fn is_player(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_simulated_player` {#Entity.is_simulated_player}

```rust
pub fn is_simulated_player(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::entity_type` {#Entity.entity_type}

```rust
pub fn entity_type(&self) -> Result<i32>
```

引擎的实体类型编号，它的位可以区分生物、怪物和动物。

- 返回值类型：`Result<i32>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::is_surface_mob` {#Entity.is_surface_mob}

```rust
pub fn is_surface_mob(&self) -> Result<bool>
```

刷怪器是否将该实体归为地表生物。

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::can_fly` {#Entity.can_fly}

```rust
pub fn can_fly(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity::tags_json` {#Entity.tags_json}

```rust
pub fn tags_json(&self) -> Result<String>
```

- 返回值类型：`Result<String>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::owner_id_text` {#Entity.owner_id_text}

```rust
pub fn owner_id_text(&self) -> Result<String>
```

- 返回值类型：`Result<String>`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity::vehicle` {#Entity.vehicle}

```rust
pub fn vehicle(&self) -> Result<Option<Entity>>
```

正在骑乘的载具。什么都没骑时返回 `Ok(None)`，只有缺少槽位才是 `Err`。

- 返回值类型：`Result<Option<Entity>>`
- 对应槽位：[`actor_get_vehicle`](../cpp/entity.md#actor_get_vehicle)

### `Entity::first_passenger` {#Entity.first_passenger}

```rust
pub fn first_passenger(&self) -> Result<Option<Entity>>
```

返回引擎报告的第一名乘客。没有乘客时返回 `None`。

- 返回值类型：`Result<Option<Entity>>`
- 对应槽位：[`actor_get_first_passenger`](../cpp/entity.md#actor_get_first_passenger)

### `Entity::owner` {#Entity.owner}

```rust
pub fn owner(&self) -> Result<Option<Entity>>
```

返回实体的所有者。宿主报告没有所有者时返回 `None`。

- 返回值类型：`Result<Option<Entity>>`
- 对应槽位：[`actor_get_owner`](../cpp/entity.md#actor_get_owner)

### `Entity::target` {#Entity.target}

```rust
pub fn target(&self) -> Result<Option<Entity>>
```

返回实体的当前攻击目标。没有目标时返回 `None`。

- 返回值类型：`Result<Option<Entity>>`
- 对应槽位：[`actor_get_target`](../cpp/entity.md#actor_get_target)

### `Entity::distance_to` {#Entity.distance_to}

```rust
pub fn distance_to(&self, other: Entity) -> Result<f64>
```

两个实体之间的距离。跨维度时宿主返回失败。

- 参数：
    - other : `Entity`
- 返回值类型：`Result<f64>`
- 对应槽位：[`actor_distance_to`](../cpp/entity.md#actor_distance_to)

### `Entity::aabb` {#Entity.aabb}

```rust
pub fn aabb(&self) -> Result<Aabb>
```

碰撞箱。

- 返回值类型：`Result<Aabb>`
- 对应槽位：[`actor_get_aabb`](../cpp/entity.md#actor_get_aabb)

### `Entity::clone_at` {#Entity.clone_at}

```rust
pub fn clone_at(&self, dim: i32, x: f64, y: f64, z: f64) -> Result<Entity>
```

在指定的位置复制出一个。

- 参数：
    - dim : `i32`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<Entity>`
- 对应槽位：[`actor_clone`](../cpp/entity.md#actor_clone)

### `Entity::equipped_item` {#Entity.equipped_item}

```rust
pub fn equipped_item(&self, slot: EquipSlot) -> Result<ItemStack>
```

读取 `slot` 中装备的物品。空槽返回空气物品。

- 参数：
    - slot : `EquipSlot`
- 返回值类型：`Result<ItemStack>`
- 对应槽位：[`actor_get_equipped_item`](../cpp/entity.md#actor_get_equipped_item)

### `Entity::set_equipped_item` {#Entity.set_equipped_item}

```rust
pub fn set_equipped_item(&self, slot: EquipSlot, item: &ItemStack) -> Result<()>
```

替换 `slot` 中装备的物品。实体已消失或物品数据被拒绝时返回错误。

- 参数：
    - slot : `EquipSlot`
    - item : `&ItemStack`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_set_equipped_item`](../cpp/entity.md#actor_set_equipped_item)

### `Entity::effects` {#Entity.effects}

```rust
pub fn effects(&self) -> Result<Vec<Effect>>
```

身上的全部状态效果。

- 返回值类型：`Result<Vec<Effect>>`
- 对应槽位：[`actor_get_effects`](../cpp/entity.md#actor_get_effects)

### `Entity::status_flag` {#Entity.status_flag}

```rust
pub fn status_flag(&self, flag_index: i32) -> Result<bool>
```

读取 `ActorFlags` 的一位。

在 ABI 上，这个槽位把「实体不在了」和「这一位为 false」合成了同一个 `false`，这正是契约 §5.2 反对的形状。这个签名已经发布，所以这里只是如实写明。需要区分两者时，先调用 [`Entity::exists`](entity.md#Entity.exists)。

- 参数：
    - flag_index : `i32`
- 返回值类型：`Result<bool>`
- 对应槽位：[`actor_get_status_flag`](../cpp/entity.md#actor_get_status_flag)

### `Entity::set_status_flag` {#Entity.set_status_flag}

```rust
pub fn set_status_flag(&self, flag_index: i32, value: bool) -> Result<()>
```

按数值索引设置 `ActorFlags` 中的一位。标志未知、只读或实体已消失时，宿主会拒绝写入。

- 参数：
    - flag_index : `i32`
    - value : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`actor_set_status_flag`](../cpp/entity.md#actor_set_status_flag)

### `Entity::trace_ray` {#Entity.trace_ray}

```rust
pub fn trace_ray(
        self,
        max_dist: f32,
        include_actors: bool,
        include_blocks: bool,
    ) -> Result<RayHit>
```

沿实体视线投射射线。命中时返回精确坐标以及实体 ID 或方块坐标、面和名称；未命中返回 `RayHit::None`。

- 参数：
    - max_dist : `f32`
    - include_actors : `bool`
    - include_blocks : `bool`
- 返回值类型：`Result<RayHit>`
- 对应槽位：[`edit_trace_ray`](../cpp/edit.md#edit_trace_ray)

### `Entity::trace_ray_blocks` {#Entity.trace_ray_blocks}

```rust
pub fn trace_ray_blocks(
        self,
        max_dist: f32,
        include_actors: bool,
        include_blocks: bool,
    ) -> Result<RayHit>
```

与 [`Entity::trace_ray`](entity.md#Entity.trace_ray) 投射同一条射线，包含准确的方块格和命中面。

- 参数：
    - max_dist : `f32`
    - include_actors : `bool`
    - include_blocks : `bool`
- 返回值类型：`Result<RayHit>`
- 对应槽位：[`edit_trace_ray`](../cpp/edit.md#edit_trace_ray)

### `Entity::trace_ray_without_liquids` {#Entity.trace_ray_without_liquids}

```rust
pub fn trace_ray_without_liquids(self, max_dist: f32, include_actors: bool) -> Result<RayHit>
```

穿过液体材质寻找后方的第一个方块。将 `include_actors` 设为真还会检测沿途的实体。未命中返回 `RayHit::None`。

- 参数：
    - max_dist : `f32`
    - include_actors : `bool`
- 返回值类型：`Result<RayHit>`
- 对应槽位：[`actor_trace_without_liquids`](../cpp/entity.md#actor_trace_without_liquids)

## `Effect` {#Effect}

```rust
pub struct Effect {
    /// Effect identifier as text. A host that supplies numeric IDs reports speed as `"1"`.
    pub id: String,
    /// Remaining duration in game ticks.
    pub ticks: i32,
    /// Effect strength, using the host amplifier value.
    pub amplifier: i32,
    /// Whether particles and the effect icon are visible.
    pub visible: bool,
}
```

一个状态效果。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`CommandValue`

## `Aabb` {#Aabb}

```rust
pub struct Aabb {
    /// Minimum world-space coordinate on each axis.
    pub min: PositionF64,
    /// Maximum world-space coordinate on each axis.
    pub max: PositionF64,
}
```

实体的轴对齐碰撞箱。

- 实现的 trait：`serde::Deserialize`、`Debug`、`Clone`、`Copy`、`PartialEq`

## `ActorEntry` {#ActorEntry}

```rust
pub struct ActorEntry {
    /// Runtime actor identifier.
    pub id: i64,
    /// Namespaced actor type identifier.
    pub type_name: String,
}
```

`list_actors` 报告的一项。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`
