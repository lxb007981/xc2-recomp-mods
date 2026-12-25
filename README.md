# XC2 Recomp Mods

[简体中文](README.zh-CN.md) · [Patch details and tests](PORTING.md) · [Release notes](RELEASE.md)

Three independent mods for **[XC2 Recomp](https://github.com/weile10000/xc2-ns2-recomp) 0.5.0 on Windows** and **Xenoblade Chronicles 2, Switch 2 Edition 3.0.1**. Install any combination.

| [Player ZIPs on GitHub Releases](https://github.com/lxb007981/xc2-recomp-mods/releases) | Effect |
| --- | --- |
| CollectibleRadar | Find undiscovered fast travel landmarks, unopened chests, gathering points and salvage points on both maps. |
| AutoLoot | Pick up ordinary drops from a distance once they settle. HP potions keep their usual range. |
| AutoSalvage | Score 100 on each salvage button challenge, even without input. |
| Bundle | Install all three folders at once. Each has its own launcher toggle. |

## Install or update

1. Exit the game. Extract one player ZIP into the `mods` folder next to `xc2-launcher.exe`. From a source checkout, copy [CollectibleRadar](CollectibleRadar/), [AutoLoot](AutoLoot/) or [AutoSalvage](AutoSalvage/) directly into `mods`. Replace older copies of the same mod.
2. For CollectibleRadar, run `.\app\tools\python\python.exe -B mods\CollectibleRadar\build_icons.py` in PowerShell from the game folder. This builds two icon sheets from your local game data inside the mod's `romfs/menu/image` folder. The original files remain untouched.
3. Check the paths below for the mods you selected. Enable them in the launcher and run **Set up**. Wait for it to finish before pressing **Play**.
4. To remove a mod, disable it or move its folder out of `mods`, then run **Set up** again. This rebuilds the executable.

```text
mods/CollectibleRadar/exefs/CollectibleRadar.pchtxt
mods/AutoLoot/exefs/AutoLoot.pchtxt
mods/AutoSalvage/exefs/AutoSalvage.pchtxt
```

## What to expect

Enable landmark icons to see **green spirals** for undiscovered fast travel landmarks. Visit a landmark to unlock it. Once discovered, it disappears from the minimap and appears blue on the area map. The selected destination turns pink. Story restrictions and other travel rules still apply.

**CollectibleRadar** shows the height of unopened chests relative to the player on both maps.

| Chest height | Fixed-size gold chest |
| --- | --- |
| More than 4 game units above | White ▲ above the lid |
| Within 4 units, or no player marker on the area map | No triangle |
| More than 4 units below | Cyan ▼ below the base |

A blue diamond marks an active field skill prompt. If the game loads the original icon sheet, the original shapes use red for above, gold for near level and magenta for below. Opened chests disappear when the map refreshes. Gathering points dim to about 34% while depleted and brighten again after respawning. Salvage points retain their usual color.

On the area map, enable the gathering, field skill and salvage filters to see all three categories. Ordinary chests share the gathering filter. Markers follow the game's loaded objects, floor checks and icon limits. Reopen the map to refresh. The world overview is unchanged. The minimap keeps gathering and salvage visible even with their filters off and hides the blue diamond when skill icons are disabled.

**AutoLoot** adds 1,000 game units to horizontal and vertical pickup range for ordinary drops. You still open chests, gather and salvage manually. Unloaded areas and scripted rewards may have different rules. Drop rates, inventory handling and respawn timers are unchanged.

**AutoSalvage** scores all three prompts as perfect once you start salvaging. The prompts still appear and immediate effects may reflect missed inputs. Cylinder use, loot rolls and battle settings are unchanged.

## Verification and packaging

All three patches passed a joint local rebuild. Simulations cover landmark discovery, destination selection, height thresholds, marker scale and position, gathering state, chest visibility and pickup range. In-game icons, map refresh, fast travel and pickup behavior still need playtesting. For issues, include both version numbers, the location, filters and steps to reproduce. Keep game files and saves private.

Run `python package.py` with Python 3.9+ to reproduce the five ZIPs and checksums in `dist/`. Packaging requires only the standard library. The source ZIP omits generated archives. See [PORTING.md](PORTING.md) for optional assembly and simulation steps.

Unofficial community mods. No game or launcher is included.
