CollectibleRadar v1.3.1 | XC2 Recomp 0.5.0 (Windows) | Switch 2 Edition 3.0.1

Run Set up after updating. You can reuse the v1.2.1 or v1.3.0 icons.
升级后需重新运行 Set up，可沿用 v1.2.1 或 v1.3.0 的图标。

Exit the game. Extract CollectibleRadar into mods next to xc2-launcher.exe.
From the game folder run this command in PowerShell to build the icons locally.
  .\app\tools\python\python.exe -B mods\CollectibleRadar\build_icons.py
Enable the mod and run Set up. Run Set up again after disabling it.

Enable landmark icons. Green spirals mark undiscovered fast travel landmarks
on both maps. Visit a landmark to unlock it. It then disappears from the
minimap and appears blue on the area map. The selected destination turns
pink. The game still controls which destinations are available.

Gold chests stay the same size. A white triangle above means more than 4
game units higher. A cyan triangle below means more than 4 units lower.
No triangle means within 4 units or no player marker on the area map.
A blue diamond indicates an active field skill prompt.
Without the generated icons, native shapes use red above, gold near your
height and magenta below. Depleted gathering points dim until they
respawn. Salvage points retain their original color. On the area map, enable
gathering, field skill and salvage icons. Ordinary chests share the gathering
filter. Reopen the map to refresh. The minimap always shows gathering and
salvage points. Existing area, floor and icon limits apply. Open chests,
gather and salvage manually. The world overview is unchanged.

退出游戏，将 CollectibleRadar 文件夹解压到 xc2-launcher.exe 旁的 mods 目录。
在游戏目录打开 PowerShell，运行下列命令从本机游戏文件生成图标。
  .\app\tools\python\python.exe -B mods\CollectibleRadar\build_icons.py
在启动器中启用模组并运行 Set up。停用后也要重新运行 Set up。

开启地标图标后，两张地图上的绿色旋涡表示尚未发现的快速移动地标。
区域大地图上，蓝色表示已发现，粉色表示当前选中。
仍需亲自到达才能解锁。发现后，小地图隐藏该地标，区域大地图恢复原版图标。
是否能传送仍由游戏判定。

小地图和区域大地图的金色宝箱大小固定，有蓝色菱形表示有场景技能提示。
箱盖上方白色 ▲ 表示宝箱在上方，高差超过 4 个游戏单位。
箱底下方青色 ▼ 表示宝箱在下方，高差超过 4 个游戏单位。
上下相差不超过 4 个单位或区域地图不显示玩家位置时，宝箱不带三角。
缺少图标文件时沿用原图标，上方为红色，同高为金色，下方为品红色。
开箱后标记随地图刷新消失。
采集点等待刷新时亮度降至约 34%，可采集时恢复正常。打捞点保持原色。
大地图请开启采集点、场景技能和打捞点筛选。普通宝箱归入采集点，
带有效场景技能提示的宝箱归入场景技能。状态未更新时可重新打开地图。
小地图常显采集点和打捞点，关闭场景技能图标后宝箱不带蓝色菱形。
显示范围受游戏的对象加载、楼层和图标数量限制。世界总览保持原样。
仍需手动开箱、采集和打捞。模组不改动资源刷新计时或存档。
