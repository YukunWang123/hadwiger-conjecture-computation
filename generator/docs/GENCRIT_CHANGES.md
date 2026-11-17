# gencrit 接入与适配记录

来源：https://github.com/lalondeo/gencrit
提交：6bf7a836ec832b08c5053273b80b2ef240bd56ec（2024-01-19 UTC）。
未经修改的原件和 MIT 许可证保存在 `vendor/gencrit-original`。

## 位宽和编译器

* 所有 `__builtin_popcount` 替换为 nauty 的 `POPCOUNT`，匹配 `setword` 位宽。
* `pop_bit`、`expand_bit` 的位集变量 y 从 int 改为 setword。
* `list_colorings` 的 current_bit 从 int 改为 setword。
* 局部 max 宏改名为 CRIT_MAX 并补全括号，避免宏冲突。
* `test_clique` 参数增加 const；移除未使用的局部变量。

## 缓存和输出安全

* 跳过空颜色类，避免 weight-- 导致负下标；正常父图必须恰好 K-1 色，此项为防御处理。
* 独立集缓存达到容量时跳过额外条目，不再向 stdout 输出 RIP 文本，保护 graph6 流。
  该缓存只用于证明存在着色；少缓存仅减少提前拒绝，不会错误拒绝。
* 保留收缩着色缓存的完整性标记逻辑；只有完整缓存参与相应排除判断。
* 增加 gencrit_reset，用于每次进程内运行的明确初始化。
* Debug 包装器记录 base_owner 和 color_owner；使用缓存前检查当前图的诱导前缀。

## 回调顺序

geng 始终生成 J。每次用临时数组构造 G_r = complement(J_r)，保留原编号。
PRUNE 先检查禁子图和连通度；若拒绝，该节点不产生后代。
若保留且启用 --crit，则执行临界图最小度可达性检查，再调用 prune_crit。
保留的 maxn-2 / maxn-1 层由 prune_crit 更新缓存；PREPRUNE 在完整候选上使用它。
未启用 --crit 时不调用这两个 gencrit 回调。

最小度可达性条件为 degree(G_r,v)+(N-r)>=K-1，是无孤立顶点边 K-临界图的必要条件。
原版在直接生成临界图时使用 geng -d(K-1)；本工程生成补图，故不能把该参数原样套在 J 上。

当前任务中 r>=8 采用 kappa(G_r)>=r-7，包含最终 r=14。
这与原工程仅检查 r<=13 有意不同：最终检查保证所有指定阶数诱导子图满足要求。

原生 res/mod 分片、规范生成和 nauty 搜索代码未修改。
共享可变全局状态仅限于一个进程的一条深度优先调用链；多进程分片彼此隔离。
