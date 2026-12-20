# AutoLoot for XC2 Recomp

[简体中文](README.zh-CN.md) · [Patch details](PORTING.md)

Stay where you are after defeating an enemy or opening a chest. Once ordinary drops settle, the game can pick them up from a distance. **HP potions keep their normal pickup range.**

AutoLoot sets the extra pickup range to 1,000 game units for both horizontal distance and height. You still open chests and activate collection points yourself. Drops in unloaded areas and special scripted rewards may use different rules. The patch leaves drop rates and inventory handling alone.

## Install

Tested build combination: **XC2 Recomp 0.4.1 for Windows** and **Xenoblade Chronicles 2, Switch 2 Edition 3.0.1**. The patch targets a specific `main` Build ID. A launcher update may work with the same game build. Other versions are unverified.

1. Close the game. Download **AutoLoot-v1.0.0-xc2-3.0.1.zip** from Releases.
2. Extract it into the `mods` folder next to `xc2-launcher.exe`. If using a source checkout, copy only the [AutoLoot](AutoLoot/) folder into `mods`.
3. Check the path below, enable **AutoLoot** in the launcher and run **Set up**. Wait for the build to finish before pressing **Play**.

```text
mods/AutoLoot/exefs/AutoLoot.pchtxt
```

To uninstall, disable AutoLoot or move its folder out of `mods`, then run **Set up** again. The patch is compiled into the game executable.

## Verification

The patch passed a local rebuild and simulated distance checks. In-game enemy drops, chest drops and potion behavior still need playtesting. If the mod has no effect, check for a nested folder, an unmatched Build ID or another mod changing the same [eight bytes](PORTING.md).

When reporting an issue, include both version numbers, the drop type and what happened. Keep game files and saves out of the report.

## Build a release

The [IPSwitch patch](AutoLoot/exefs/AutoLoot.pchtxt) is the source. Packaging uses Python 3.9+ with no third-party dependencies or game files. From the repository root, run

```sh
python package.py
```

The script writes a player ZIP, source ZIP and `SHA256SUMS.txt` to `dist/`. For GitHub Releases, use tag `v1.0.0`, the [release notes](RELEASE.md) and the files in `dist/`. GitHub also provides its own source snapshots.

Unofficial community mod. No game or launcher is included.
