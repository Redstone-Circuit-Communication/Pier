# Go：自定义维度

## 函数 {#functions}

### `AddGeneratedDimension` {#AddGeneratedDimension}

```go
func AddGeneratedDimension(name, spec string, materials, biomes []string, fill func(*ChunkRequest) bool) (int32, error)
```

注册生成维度并返回 ID。回调可在多个区块线程同时执行，必须线程安全、确定性，只能使用当前请求。返回 false 丢弃输出；材料调色板第 0 项必须为 `minecraft:air`。

- 参数：
    - name : `string`
    - spec : `string`
    - materials : `[]string`
    - biomes : `[]string`
    - fill : `func(*ChunkRequest) bool`
- 返回值类型：`(int32, error)`
- 对应槽位：[`md_add_dimension_generated`](../cpp/dimensions.md#md_add_dimension_generated)

### `DimensionsAvailable` {#DimensionsAvailable}

```go
func DimensionsAvailable() (bool, error)
```

判断这个宿主能不能注册自定义维度。

- 返回值类型：`(bool, error)`
- 对应槽位：[`md_is_available`](../cpp/dimensions.md#md_is_available)

### `AddDimension` {#AddDimension}

```go
func AddDimension(name, spec string) (int32, error)
```

用描述 SNBT 注册一个维度，返回它的 id。

- 参数：
    - name : `string`
    - spec : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`md_add_dimension`](../cpp/dimensions.md#md_add_dimension)

### `DimensionID` {#DimensionID}

```go
func DimensionID(name string) (int32, error)
```

一个已注册维度的 id。

- 参数：
    - name : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`md_get_dimension_id`](../cpp/dimensions.md#md_get_dimension_id)

### `ListDimensions` {#ListDimensions}

```go
func ListDimensions() ([]string, error)
```

列出已注册的自定义维度。

- 返回值类型：`([]string, error)`
- 对应槽位：[`md_list_dimensions`](../cpp/dimensions.md#md_list_dimensions)

### `SetDimensionRule` {#SetDimensionRule}

```go
func SetDimensionRule(dim, rule int32, allow bool) error
```

为一个维度设置一条规则，规则是某个 `PIER_DIMRULE_*` 值。

- 参数：
    - dim : `int32`
    - rule : `int32`
    - allow : `bool`
- 返回值类型：`error`
- 对应槽位：[`md_set_dimension_rule`](../cpp/dimensions.md#md_set_dimension_rule)

### `DimensionRule` {#DimensionRule}

```go
func DimensionRule(dim, rule int32) (allow, set bool, err error)
```

读取一条规则；这个维度在这条规则上沿用原版行为时 `set` 为 false，比这条规则更旧的宿主也这样回答。

- 参数：
    - dim : `int32`
    - rule : `int32`
- 返回值类型：`(allow, set bool, err error)`
- 对应槽位：[`md_get_dimension_rule`](../cpp/dimensions.md#md_get_dimension_rule)

### `ExistingDimensions` {#ExistingDimensions}

```go
func ExistingDimensions() ([]ExistingDimension, error)
```

ExistingDimensions 列出每个已注册的自定义维度。

- 返回值类型：`([]ExistingDimension, error)`
- 对应槽位：[`md_list_dimensions`](../cpp/dimensions.md#md_list_dimensions)

### `RetireDimension` {#RetireDimension}

```go
func RetireDimension(name string) (bool, error)
```

RetireDimension 注销一个自定义维度：把它从宿主的表和 dimension_config.json 里去掉，下次启动时就不会再有东西注册它。它写出的区块保留。返回是否存在这个名字的已注册维度。

- 参数：
    - name : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`md_retire_dimension`](../cpp/dimensions.md#md_retire_dimension)

### `ClearDimensionRules` {#ClearDimensionRules}

```go
func ClearDimensionRules(dim int32) error
```

ClearDimensionRules 清除一个维度的全部规则，用于它的世界被删除之后。

- 参数：
    - dim : `int32`
- 返回值类型：`error`
- 对应槽位：[`md_clear_dimension_rules`](../cpp/dimensions.md#md_clear_dimension_rules)

### `SetDimensionCells` {#SetDimensionCells}

```go
func SetDimensionCells(dimID, cell, gap int32) error
```

SetDimensionCells 给一个生成出来的维度设置它的限制规则所用的单元几何：cell 是单元的边长，gap 是单元之间的间隔，单位都是方块。cell 为 0 表示去掉这个几何。

- 参数：
    - dimID : `int32`
    - cell : `int32`
    - gap : `int32`
- 返回值类型：`error`
- 对应槽位：[`md_set_dimension_cells`](../cpp/dimensions.md#md_set_dimension_cells)

### `NewPlotMerge` {#NewPlotMerge}

```go
func NewPlotMerge(x, z int32, north, east, south, west bool) PlotMerge
```

NewPlotMerge 按北、东、南、西的顺序，用四个方向拼出一个掩码。

- 参数：
    - x : `int32`
    - z : `int32`
    - north : `bool`
    - east : `bool`
    - south : `bool`
    - west : `bool`
- 返回值类型：`PlotMerge`

### `SetPlotMerges` {#SetPlotMerges}

```go
func SetPlotMerges(dim int32, merges []PlotMerge) error
```

SetPlotMerges 整体替换一个维度的合并标记。只需要列出带标记的地块。

- 参数：
    - dim : `int32`
    - merges : `[]PlotMerge`
- 返回值类型：`error`
- 对应槽位：[`md_set_plot_merges`](../cpp/dimensions.md#md_set_plot_merges)

## `ChunkRequest` {#ChunkRequest}

```go
type ChunkRequest struct {
    Dim, ChunkX, ChunkZ int32
    MinY, Height        int32
    Materials           []uint16
    Biomes              []uint16
    // Extra is the secondary block layer; Biomes3D overrides column biomes (0xffff inherits).
    Extra, Biomes3D []uint16
    // NativeOverlay means unlisted original values are represented by 0xffff.
    NativeOverlay bool
    // PutBlockEntity stages SNBT at local X/Z and world Y. Use only inside fill.
    // Original copies the original block SNBT (0), extra SNBT (1), biome name (2), or actor SNBT (3).
    Original       func(kind int32, x uint8, y int32, z uint8) (string, bool)
    PutBlockEntity func(x uint8, y int32, z uint8, snbt string) bool
}
```

自供地形的生成器要填充的一个区块。`Materials` 有 `256*Height` 项，下标是 `(x*16+z)*Height + (y-MinY)`；`Biomes` 有 256 项，每列一项；两者存的都是注册时给出的调色板里的索引，材料 0 是空气。

## `ExistingDimension` {#ExistingDimension}

```go
type ExistingDimension struct {
    Name string `json:"name"`
    Dim  int32  `json:"dim"`
    SNBT string `json:"snbt"`
}
```

ExistingDimension 是一个已注册的自定义维度。

## `PlotMerge` {#PlotMerge}

```go
type PlotMerge struct {
    X, Z int32
    // Mask is a bitset: 1 north, 2 east, 4 south, 8 west.
    Mask uint32
}
```

PlotMerge 保存一个地块的合并标记。
