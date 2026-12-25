# Patch reference / 移植参考

| Target | Value |
| --- | --- |
| Game | XC2 Switch 2 Edition 3.0.1 |
| Module | `main` (AArch64) |
| Build ID | `8BEF68ED1EEBC24BF7278040E63B83F6E417E2E2000000000000000000000000` |
| AutoLoot | One record at `main+0x2DFA0C` through `main+0x2DFA13` inclusive |
| AutoSalvage | One instruction at `main+0x381BDC` |
| CollectibleRadar | 46 records listed in [radar.asm](tools/radar.asm) |

## AutoSalvage

The dive handler consumes an event and checks for completion (type 2) before reading the score. Replace `ldr w21, [sp]` (`F50340B9`) with `mov w21, #100` (`950C8052`) at that read. The original perfect counter and three-perfect dive branch remain intact. When porting, locate the salvage consumer and verify the event gate, register and thresholds again. Leave shared button input code untouched.

The local simulation fed the rebuilt handler all 125 triples of 0, 49, 50, 99 and 100 with external game calls mocked. Empty queues and incomplete events left the counter unchanged. All triples reached the great success branch. Prompt effects still need in-game verification.

## CollectibleRadar

The [assembly source](tools/radar.asm) is grouped by mapped module offset. Each header gives the hexadecimal address, decimal byte count and intent. A branch operand such as `@53b458` is an absolute module offset. The assembler wrapper converts it to a PC-relative displacement before assembling the blocks together. Recheck the two page-relative ADRP targets at their in-game addresses when porting. The [player patch](CollectibleRadar/exefs/CollectibleRadar.pchtxt) records the original bytes for each block.

| Block starts | Purpose / 用途 |
| --- | --- |
| `2C6D4C`, `2C6D74` | Include type 9 without a field skill only in the shared map list. / 仅在地图共用对象列表中放行无场景技能的宝箱。 |
| `3DE310`, `3DEAD4`, `3DEC58`, `3DEC78` | Read depletion and store the height-aware tint. / 读取采集点状态并保存包含高差信息的颜色索引。 |
| `3DF1E0`, `3DF288`, `3DF294`, `3DF2A0`, `3DF2D0`, `3DF364` | Check opened state before routing minimap skill icons. / 先检查开箱状态，再选择小地图图标。 |
| `4E0DDC`, `4E0FD0` | Always show HUD groups 7 and 9. / 小地图常显采集点与打捞点。 |
| `53A924`, `53A9DC`, `53A9E8`, `53A9F8`, `53ABD8`, `53AC48`, `53AC78`, `53B450`, `53B498` | Area map routing, point height and skill fallback. / 区域大地图分组、高度和场景技能回退。 |
| `53BDEC`, `53B4AC`, `53B4B8` | Mark type 9 and compare world coordinates. / 标记宝箱并比较世界坐标。 |
| `4E1034`, `4E1048`, `4E1074`, `4E10C8` | Set the original frame on the checked HUD pane before choosing a chest sprite. / 小地图先设置原图标，再选择宝箱图案。 |
| `3DEA88`, `3DF1EC`, `3DF21C` | HUD landmark discovery and floor checks. / 小地图地标发现状态和楼层判定。 |
| `53A8B0`, `53AA14`, `53AB00`, `53AC4C`, `53ACE4`, `53AD14`, `53AD4C`, `53B40C` | Draw previews outside the destination list. / 绘制未发现地标，跳过传送列表。 |
| `53BF60`, `53BF64`, `53BFAC`, `53BFDC`, `53BFF8` | Shared sprite selection, tint and fallback. / 两张地图共用的图标选择、颜色和回退。 |

For type 21, categories 0 and 1 use HUD group 5 and area group 0. The HUD reads discovery through `+0x689340`. The area map reads the same flag at `+0x53AAF8` (bank 1, row ID + 0xC7D9). Keep the ordinary location and type 44 paths separate. Recheck the range of SYS_MapJumpList (1–361) and the FormationId mapping against FLD_LandmarkPop when porting.

Area map local `[sp+0x98]` uses 0 for ordinary icons, 1 for native travel markers and 2 for previews. The nonzero value selects the destination coordinates. Bit 1 skips list insertion and bit 0 stays clear to skip cursor association at `+0x53B354`. Both maps pass style 8, which applies tint 1 to the blue spiral in frame 1. This produces a green preview and leaves pink frame 2 for the selected destination. Verify that finding a landmark removes the HUD preview, restores the area icon and leaves other destinations selectable.

地标对象类型为 21，类别 0 和 1 对应快速移动地标。区域大地图用栈上的临时值 2 标记未发现地标，只绘制图标，跳过目的地登记和光标关联。两张地图都用样式 8，对原版 1 号蓝色旋涡应用色调 1，使其呈绿色。2 号粉色旋涡留给当前选中的地标。移植时请核对传送表范围、落点、发现标志和楼层筛选。

Check chest state via `+0x66A510` before resolving skills. State 1 hides the chest, while states 0 and 2 remain eligible. Type 28 reads the native depletion flag via `+0x68AFD0`. Tints 0 and 1 preserve the native RGB constants. Tint 2 is gray (11/32 per channel). Both maps retain native scale.

The HUD passes the chest sentinel (-1) in w22, point Y in s1 and player Y at [x29-0x4C]. Preserve x8–x11 and s0–s3 for the original projection. The area map saves point Y at [sp+8] and calls the native player position getter at `+0x307C80` only when [sp+0xC] permits the player marker. Otherwise it omits the triangle. The comparison at `+0x53B4B8` returns 3 within ±4 inclusive, 4 above or 5 below in w13.

The shared routine receives the style in w0, the pane handle in x1 and the group in w2. Groups 7/2 use frames 12–14 and groups 13/8 use 15–17. The frame count check at `+0x78A690` guards the extension. The original frame remains as a color fallback on an unmodified atlas. Keep both entries within the lifted function boundaries and exercise the fallback on both maps.

[build_icons.py](CollectibleRadar/build_icons.py) verifies the two local LAHD files and repacks each 4×3 grid into 6×3 in frame order. Keep the original texture height (192 or 204 pixels) and 8-GOB block height. The earlier 4×5 sheets decoded offline but showed interleaved vertical strips in game. The first 12 frames preserve their compressed BC7 blocks. The six new frames share one body footprint. Generated RomFS files stay local. When porting, check the archive entries, pixel format, UV table and block layout before updating source digests.

移植时需重新确认地图列表的归属、对象类型、状态函数和跳转目标，以及各段可用的指令空间和寄存器。宝箱状态 1 表示已开，0 和 2 仍可显示。采集点读取游戏自身的耗尽标志，不写入刷新计时。大地图的分组 2、4、8 分别对应采集点、打捞点和场景技能。

### Developer checks / 开发验证

From the repository root, set `$game` to the XC2 Recomp 0.5.0 installation directory. These examples assume the repo is inside it. A normal release build only needs `python package.py`.

```powershell
$game = (Resolve-Path ..).Path
$python = Join-Path $game 'app/tools/python/python.exe'
& $python -B tools/build_radar.py $game
& $python -B tests/run_radar.py $game "$game/work/pre-radar/lift"
& $python -B tests/check_icons.py $game --preview "$game/work/chest-frames.png"
```

The first command assembles the source using the bundled Zig compiler and compares it with the repository patch. Add `--write` to update only the checkout's patch after edits. Review the diff and update the pinned digest in `package.py` before releasing. Reinstall and run **Set up** before testing changed code.

For the second command, save a copy of `build/lift/main` **before** enabling radar, then rebuild with radar enabled. Pass the saved directory as the final argument. The harness reads both local lifts, mocks frame selection and runs the native color setter on a simulated pane. The third command verifies both installed overrides and decodes the sprites. Verify icon placement, height transitions, map filters, refresh and fast travel in-game separately.

第一条命令只比对补丁。加上 `--write` 可更新仓库中的补丁，发布前需复核改动并更新 `package.py` 中的哈希。第二条命令要求当前安装已启用收集标记并完成构建。最后一个参数指向启用前另存的 `build/lift/main`，按本机实际位置调整。模拟测试从两份本地构建中提取对应函数，替代界面和状态调用，不需要在仓库中保存游戏代码。

## AutoLoot

The [IPSwitch patch](AutoLoot/exefs/AutoLoot.pchtxt) is the source for this mod.

| Offset | Original bytes | Replacement bytes | Replacement instruction |
| --- | --- | --- | --- |
| `0x2DFA0C` | `08 01 40 F9` | `48 8F A8 52` | `mov w8, #0x447a0000` |
| `0x2DFA10` | `08 69 69 BC` | `08 01 27 1E` | `fmov s8, w8` |

### Why this location

In the drop update routine at `+0x2DF020`, the ordinary-drop path at `+0x2DF9FC` runs after the item settles. The patch loads the bits for `1000.0f` into `s8`. Both calls to the range check at `+0x2DFF40` receive this bonus through `s0`. The game still calls `+0x2E0190` to collect eligible drops. Type `0x9F` (HP potions) takes a separate path. Editing the shared range check itself could affect potions.

XC2 Recomp 0.4.1 adds the patch's `offset_shift 0x100` during parsing and subtracts the NSO header size when applying records. The listed offsets are relative to the mapped module. Do not seek to them in a compressed file.

### When the game changes

Check the new Build ID, original bytes and surrounding control flow. Trace the ordinary-drop and potion branches separately. Verify that both calls still receive the same range argument and that registers remain valid across intervening calls. Changing only the Build ID can patch unrelated code. Avoid overlapping mods.

### 中文说明

补丁只在普通掉落物落稳后的分支里将额外距离设为 `1000.0f`。两次距离检查都通过 `s0` 接收同一个值，游戏继续执行原有的拾取结算。治疗瓶（类型 `0x9F`）有独立分支，修改共享距离函数可能会误伤这个分支。

表中是模块内存相对偏移，右侧字节为小端序。解析器的 `offset_shift 0x100` 抵消了 NSO 头长度。移植时应重新确认模块 ID、原始字节、分支、寄存器和调用关系，不能只换 Build ID。请避免与其他修改相同地址的补丁叠加。

### Test plan / 测试清单

| Check / 检查 | Expected / 预期 |
| --- | --- |
| Simulation with base radius and height limits of 1 / 模拟基础半径与上下界均为 1 | Horizontal distance 15 or height ±30 passes with the bonus. Displacement (800, 800) on the horizontal plane or height ±1100 still fails. / 水平距离 15 或高差 ±30 可拾取，水平位移 (800, 800) 或高差 ±1100 仍不可拾取。 |
| Defeat an enemy and stand still / 击败敌人后站在原地 | Ordinary loot is collected once after settling. / 普通掉落物落稳后入包一次。 |
| Open a chest / 手动开箱 | Verify inventory changes without walking over the drops. / 无需走到掉落物旁，核对背包数量。 |
| Leave a potion at a distance / 远离治疗瓶 | Normal potion pickup rules still apply. / 治疗瓶沿用原有拾取规则。 |
| Disable, then rebuild / 停用后重新构建 | Original pickup range returns. / 恢复原拾取距离。 |
