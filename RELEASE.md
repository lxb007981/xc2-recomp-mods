# XC2 Recomp Mods v1.5.0

**AutoSalvage v1.0.0** gives full credit for each salvage prompt even without input. Enable it and run **Set up**. It works independently of battle settings.

**AutoSalvage v1.0.0** 让每次打捞按键挑战自动满分。启用后运行 **Set up**，无需修改必杀技设置。

## XC2 Recomp Mods v1.4.1

**CollectibleRadar v1.3.1** uses green for undiscovered landmarks on both maps. Pink stays reserved for the selected destination. Run **Set up** after updating. The icon sheets are unchanged.

**CollectibleRadar v1.3.1** 把两张地图上的未发现地标改为绿色，粉色仅用于当前选中的地标。更新后需运行 **Set up**，无需重新生成图标。

## XC2 Recomp Mods v1.4.0

**CollectibleRadar v1.3.0** marks undiscovered fast travel landmarks with pink spirals on both maps. After discovery the minimap hides them and the area map uses the original icons. Travel rules are unchanged. Run **Set up** after updating. You can keep the v1.2.1 icon sheets.

**CollectibleRadar v1.3.0** 在两张地图上用粉色旋涡标出未发现的快速移动地标。发现后小地图隐藏该标记，区域大地图恢复原版图标。传送规则保持不变。更新后需运行 **Set up**，可沿用 v1.2.1 图标表。

## XC2 Recomp Mods v1.3.1

**CollectibleRadar v1.2.1** fixes vertical strips mixing chests and other map icons. The icon sheets now retain their original height. To upgrade from v1.2.0, close the game, replace the script, run the command below from the game folder, then restart. The ExeFS patch is unchanged.

**CollectibleRadar v1.2.1** 修复宝箱、采集点等图标出现竖条、彼此错位的问题。新版图标表保持原有高度。从 v1.2.0 升级时，退出游戏，覆盖脚本，在游戏目录运行以下命令后重启即可。无需重新运行 Set up。

```powershell
.\app\tools\python\python.exe -B mods\CollectibleRadar\build_icons.py
```

## XC2 Recomp Mods v1.3.0

**CollectibleRadar v1.2.0** uses fixed-size gold chests. White ▲ above the lid means higher, cyan ▼ below the base means lower, and a blue diamond indicates a field skill. The threshold remains ±4 game units. AutoLoot is unchanged.

**CollectibleRadar v1.2.0** 改用固定大小的金色宝箱。白色 ▲ 表示上方，青色 ▼ 表示下方，蓝色菱形表示场景技能。高度阈值仍为 ±4 个游戏单位。AutoLoot 保持原样。

After extraction run this from the game folder, then run **Set up**. 解压后在游戏目录运行以下命令生成图标，再运行 **Set up**。

```powershell
.\app\tools\python\python.exe -B mods\CollectibleRadar\build_icons.py
```

## XC2 Recomp Mods v1.2.0

Built for XC2 Recomp 0.5.0 on Windows and XC2 Switch 2 Edition 3.0.1.

**CollectibleRadar v1.1.0** shows unopened chest height on the minimap and area map. Larger orange-red icons are more than 4 game units above you. Smaller violet icons are more than 4 below. Gold means within 4 units or no player marker on the area map. Both gathering and field skill icons follow these rules. AutoLoot v1.0.0 is unchanged.

Extract the standalone or combined ZIP into `mods`, replace the old copy and run **Set up**. Height and pane reuse checks passed in simulation. In-game appearance still needs verification.

**CollectibleRadar v1.1.0** 在小地图和区域大地图上为未开宝箱增加了高度提示。高差超过 4 个游戏单位时，上方的宝箱显示为放大的橙红色图标，下方的宝箱显示为缩小的紫色图标。上下相差不超过 4 个单位或区域地图不显示玩家位置时，图标保持金色。场景技能宝箱也有高度提示。AutoLoot v1.0.0 保持原样。

适用于 Windows 版 XC2 Recomp 0.5.0 和《异度神剑 2》Switch 2 版 3.0.1。将单独安装包或合集解压至 `mods` 覆盖旧版，重新运行 **Set up**。高差和图标复用模拟测试已通过，实际画面仍待游戏内确认。

## XC2 Recomp Mods v1.1.0

For XC2 Recomp 0.4.1 on Windows and XC2 Switch 2 Edition 3.0.1.

- **CollectibleRadar v1.0.0** adds gold unopened chests and dimmed depleted gathering points on the minimap and area map. Enable gathering, field skill and salvage filters on the area map.
- **AutoLoot v1.0.0** keeps the original release unchanged. Settled ordinary drops can be collected from a distance. HP potions retain normal range.
- **xc2-recomp-mods-v1.1.0-xc2-3.0.1.zip** includes both. Choose this or a standalone mod ZIP. Extract into `mods`, enable the desired mods and run **Set up**. Run **Set up** again after disabling a mod.

Joint build and simulations passed. In-game area map refresh, fast travel and pickup behavior still need verification.

### 简体中文

适用于 Windows 版 XC2 Recomp 0.4.1 和《异度神剑 2》Switch 2 版 3.0.1。

- **CollectibleRadar v1.0.0** 在小地图和区域大地图显示金色未开宝箱，已采集的点变暗。大地图请开启采集点、场景技能和打捞点筛选。
- **AutoLoot v1.0.0** 沿用原发布包。普通掉落物落稳后可远距离拾取，治疗瓶范围保持原样。
- 合集包 **xc2-recomp-mods-v1.1.0-xc2-3.0.1.zip** 包含两个模组。也可只选单独安装包。解压到 `mods`，在启动器中启用所需模组并运行 **Set up**。停用后也需重新运行 **Set up**。

已通过联合构建和模拟测试。区域大地图刷新、快速旅行和实际拾取效果仍待游戏内验证。
