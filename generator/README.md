# Hadwiger_Gencrit：14 点 CHI7

使用 nauty geng 生成搜索图 J，在 PRUNE/PREPRUNE 中对目标图 G=补图(J)执行连通度和 gencrit 临界性筛选，最终输出 G 的 graph6。Windows x64、Visual Studio 2022、C17。

## 正式条件

- J：14 个顶点、36～40 条边、每点度数 2～6、连通、无 K4、无 Independent_6。
- 对生成过程的目标图 G_r，r≥8 时要求 κ(G_r)≥r−7；包括最终 14 点图 κ(G)≥7。该最终条件也保证所有 8～13 点诱导子图的连通度至少为 r−7。
- 指定 `--crit` 时，要求目标图恰好 7 色、且删除任意边后可 6 着色，即边 7-临界。不是只检查色数等于 7。
- 输出已经是补图 G：51～55 条边，度数 7～11，无 K6、无 Independent_4。不要再次求补。

`TARGET_CHI=7`、`INDEPENDENT_LIMIT=6`、`WORDSIZE=64`、`MAXN=64`。阶数和边数、度数范围由命令行传入。所有构建/运行配置只保留 n14。

## 构建

安装 Visual Studio 2022 的 C++ 桌面开发组件和 Windows SDK。进入本项目目录，在 PowerShell 执行：

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\build.ps1 -Profile n14 -Activate
```

产生 `bin/n14/Hadwiger_Gencrit_n14.exe`；`-Activate` 还会复制为 `bin/x64/Release/Hadwiger_Gencrit.exe`，并写入本机 `active-profile.json`。

也可打开 `Hadwiger_Gencrit.sln`，选择 x64/Release 构建，默认程序为 `bin/x64/Release/Hadwiger_Gencrit.exe`。`build_n14.ps1 -Activate` 是正式配置的构建快捷入口。Debug 使用 `-Configuration Debug`，不能用于激活默认 Release。

Visual Studio 默认 Release 和 n14 构建脚本均开启 `CRIT_VERIFY_STATE` 父图缓存校验，与原 n14 程序保持一致。Debug 还启用断言和运行时检查。

编译输出和本机状态已加入 `.gitignore`，上传 Git 时不需要预先生成 EXE。

## 运行

```powershell
.\bin\x64\Release\Hadwiger_Gencrit.exe --help
.\bin\x64\Release\Hadwiger_Gencrit.exe --crit -k -c -d2 -D6 14 36:40 G14_crit.g6
```

分片运行（i/m，0≤i<m）：

```powershell
.\bin\x64\Release\Hadwiger_Gencrit.exe --crit -k -c -d2 -D6 14 36:40 1682/32768 G14_1682.g6
```

运行包装脚本可自动带上正式参数：

```powershell
.\run_profile.ps1 -Profile n14 -Crit -Shard 1682/32768 -Output G14_1682.g6
```

不带 `--crit`（包装脚本不带 `-Crit`）会关闭临界性筛选，其他回调条件仍执行。`--research` 不再支持；`--complement` 仅为兼容参数，输出总是补图。

所有分片必须使用同一 EXE、同一参数和分母；若显式指定 `-x`/`-X`，所有分片也必须一致。中断的分片没有分片内续算，需要重算。

## 云端调度

`cloud-chi7/servers/` 保留生产脚本：

- `Schedule-CHI7.ps1`：监控、补位、失败重试、恢复接管。
- `Server1.ps1`：0～16383/32768，每台最多 50 个计算 EXE。
- `Server2.ps1`：16384～32767/32768，每台最多 50 个计算 EXE。
- `使用说明.md`：部署和恢复说明。

把对应脚本和正式 EXE 副本放在云服务器同一个专用目录，将 EXE 副本命名为 `Hadwiger_Gencrit_CHI7.exe`。进入该目录后执行：

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\Server1.ps1
```

Server2 换为 `Server2.ps1`。同机两份调度器必须使用不同目录，合计最多 100 个计算 EXE。每个计算任务另有一个等待及退出码记录工作进程。保留调度窗口才能持续补位；重启后保留原 `.chi7-state`、日志、g6 文件并重新执行入口脚本。

## 日志

进度和最终统计写入 stderr，图输出不受影响。`>Z` 是 geng 最终图数；`[hadwiger summary]` 为累计回调统计：

| 字段 | 含义 |
|---|---|
| C | PRUNE+PREPRUNE 回调访问次数 |
| C1 | 补图连通度条件拒绝 |
| C2 | 色数/边临界及相关必要条件拒绝 |
| C3 | K4/Independent_6 条件拒绝 |
| C4 | 本次回调放行，包含中间图 |

C=C1+C2+C3+C4。统计不是不同图的数量，最终图数看 `>Z`；geng 原生条件在回调之前的拒绝不单独计入上述分类。

## 依赖与来源

- `vendor/nauty/`：随项目保留的构建依赖及 Apache 2.0 许可证、COPYRIGHT。
- `vendor/gencrit-original/`：上游 gencrit 原件、MIT 许可证和来源提交信息。
- `docs/GENCRIT_CHANGES.md`：位宽、缓存、回调和输出适配说明。
- `docs/vendor-sha256.json`：第三方文件校验记录。

不需要联网下载依赖才能构建。保留第三方版权和许可证；本项目整理未改变生成与筛选算法。

