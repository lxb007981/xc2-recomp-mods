# XC2 Recomp Mods

[简体中文](README.zh-CN.md) · [Patch details and tests](PORTING.md) · [Release notes](RELEASE.md)

Two independent mods for **[XC2 Recomp](https://github.com/weile10000/xc2-ns2-recomp) 0.4.1 on Windows** and **Xenoblade Chronicles 2, Switch 2 Edition 3.0.1**. Pick one or install both.

| [Player ZIPs on GitHub Releases](https://github.com/lxb007981/xc2-recomp-mods/releases) | Effect |
| --- | --- |
| CollectibleRadar | Find unopened chests, gathering points and salvage points on the minimap and area map. |
| AutoLoot | Pick up ordinary drops from a distance once they settle. HP potions keep their usual range. |
| Both mods | Install both folders at once. Each has its own launcher toggle. |

## Install or update

1. Exit the game. Extract one player ZIP into the `mods` folder next to `xc2-launcher.exe`. From a source checkout, copy [CollectibleRadar](CollectibleRadar/) or [AutoLoot](AutoLoot/) directly into `mods`. Replace older copies of the same mod.
2. Check the paths below for the mods you selected. Enable them in the launcher and run **Set up**. Wait for it to finish before pressing **Play**.
3. To remove either mod, disable it or move its folder out of `mods`, then run **Set up** again. This rebuilds the executable.

```text
mods/CollectibleRadar/exefs/CollectibleRadar.pchtxt
mods/AutoLoot/exefs/AutoLoot.pchtxt
```

## What to expect

**CollectibleRadar** marks unopened chests in gold. A chest with an active field skill prompt uses its skill icon. Opened chests disappear when the map refreshes. Gathering points dim to about 34% while depleted and brighten again after respawning. Salvage points retain their usual color.

On the area map, enable the gathering, field skill and salvage filters to see all three categories. Ordinary chests share the gathering filter. Markers follow the game's loaded objects, floor checks and icon limits. Reopen the map to refresh. The world overview is unchanged. The minimap keeps gathering and salvage visible even with their filters off and uses a gold gathering icon for chests when skill icons are disabled.

**AutoLoot** adds 1,000 game units to horizontal and vertical pickup range for ordinary drops. You still open chests, gather and salvage manually. Unloaded areas and scripted rewards may have different rules. Drop rates, inventory handling and respawn timers are unchanged.

## Verification and packaging

Both patches passed a joint local rebuild. Simulations cover map markers, gathering state, chest visibility and pickup range. In-game area map refresh, fast travel and pickup behavior still need playtesting. For issues, include both version numbers, the location, filters and steps to reproduce. Keep game files and saves private.

Run `python package.py` with Python 3.9+ to reproduce the four ZIPs and checksums in `dist/`. Packaging requires only the standard library. The source ZIP omits generated archives. See [PORTING.md](PORTING.md) for optional assembly and simulation steps.

Unofficial community mods. No game or launcher is included.
