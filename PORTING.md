# Patch reference / 移植参考

| Target | Value |
| --- | --- |
| Game | XC2 Switch 2 Edition 3.0.1 |
| Module | `main` (AArch64) |
| Build ID | `8BEF68ED1EEBC24BF7278040E63B83F6E417E2E2000000000000000000000000` |
| Modified range | `main+0x2DFA0C` through `main+0x2DFA13` inclusive |

| Offset | Original bytes | Replacement bytes | Replacement instruction |
| --- | --- | --- | --- |
| `0x2DFA0C` | `08 01 40 F9` | `48 8F A8 52` | `mov w8, #0x447a0000` |
| `0x2DFA10` | `08 69 69 BC` | `08 01 27 1E` | `fmov s8, w8` |

## Why this location

In the drop update routine at `+0x2DF020`, the ordinary-drop path at `+0x2DF9FC` runs after the item settles. The patch loads the bits for `1000.0f` into `s8`. Both calls to the range check at `+0x2DFF40` receive this bonus through `s0`. The game still calls `+0x2E0190` to collect eligible drops. Type `0x9F` (HP potions) takes a separate path. Editing the shared range check itself could affect potions.

XC2 Recomp 0.4.1 adds the patch's `offset_shift 0x100` during parsing and subtracts the NSO header size when applying records. The listed offsets are relative to the mapped module. Do not seek to them in a compressed file.

## When the game changes

Check the new Build ID, original bytes and surrounding control flow. Trace the ordinary-drop and potion branches separately. Verify that both calls still receive the same range argument and that registers remain valid across intervening calls. Changing only the Build ID can patch unrelated code. Avoid overlapping mods.

## 中文说明

补丁只在普通掉落物落稳后的分支里将额外距离设为 `1000.0f`。两次距离检查都通过 `s0` 接收同一个值，游戏继续执行原有的拾取结算。治疗瓶（类型 `0x9F`）有独立分支，修改共享距离函数可能会误伤这个分支。

表中是模块内存相对偏移，右侧字节为小端序。解析器的 `offset_shift 0x100` 抵消了 NSO 头长度。移植时应重新确认模块 ID、原始字节、分支、寄存器和调用关系，不能只换 Build ID。请避免与其他修改相同地址的补丁叠加。

## Test plan / 测试清单

| Check / 检查 | Expected / 预期 |
| --- | --- |
| Simulation with base radius and height limits of 1 / 模拟基础半径与上下界均为 1 | Horizontal distance 15 or height ±30 passes with the bonus. Displacement (800, 800) on the horizontal plane or height ±1100 still fails. / 水平距离 15 或高差 ±30 可拾取，水平位移 (800, 800) 或高差 ±1100 仍不可拾取。 |
| Defeat an enemy and stand still / 击败敌人后站在原地 | Ordinary loot is collected once after settling. / 普通掉落物落稳后入包一次。 |
| Open a chest / 手动开箱 | Verify inventory changes without walking over the drops. / 无需走到掉落物旁，核对背包数量。 |
| Leave a potion at a distance / 远离治疗瓶 | Normal potion pickup rules still apply. / 治疗瓶沿用原有拾取规则。 |
| Disable, then rebuild / 停用后重新构建 | Original pickup range returns. / 恢复原拾取距离。 |
