<p align="center">
  <img src="icon.png" width="176" height="176" alt="Accessible Step">
</p>

<h1 align="center">fABs Accessible Step</h1>

<p align="center">
  Walk up full blocks without jumping in Minecraft Bedrock.
</p>

<p align="center">
  <a href="https://github.com/fABsonSwitch/AccessibleStep/releases/latest/download/AccessibleStep-client-windows-x64.zip"><strong>Download for Windows x64</strong></a>
  &nbsp; · &nbsp; <a href="CHANGELOG.md">Release notes</a>
  &nbsp; · &nbsp; <a href="https://github.com/fABsonSwitch/AccessibleStep/issues">Report a bug</a>
</p>

Hold forward to walk up a hillside. The camera eases into each step, and sneaking keeps the usual Bedrock step height for building along edges.

## Install

| Minecraft Bedrock | LeviLamina client | ModMenuBE | Platform |
| --- | --- | --- | --- |
| 1.26.60.05 | [26.60.14](https://github.com/LiteLDev/LeviLamina/releases/tag/v26.60.14) | [0.3.0](https://github.com/AFAlimru/ModMenuBE/releases/tag/v0.3.0) | Windows x64 |

1. Close Minecraft and extract the [latest client ZIP](https://github.com/fABsonSwitch/AccessibleStep/releases/latest/download/AccessibleStep-client-windows-x64.zip).
2. Run **Install.cmd** and select your LeviLauncher instance.
3. Start the game and walk into a one-block ledge. Step is already on.

Prefer a manual install? Copy the **fABs Accessible Step** folder from the ZIP’s `mods` directory into your instance’s `mods` directory. Keep the folder name and any existing `config` files. No resource packs, behaviour packs or experiments are required.

## Adjust your step

Open **F8 → fABs Accessible Step → Config** in ModMenuBE.

| Setting | Default | What it controls |
| --- | --- | --- |
| Step assistance | Step | Choose Step, Auto Jump or Off. |
| Camera smoothing | 300 ms | Lower the value for a quicker rise. Set it to 0 for the original camera. |
| Walking | 1.25 blocks | Maximum ledge height at walking speed. |
| Sprinting | 1.25 blocks | Maximum ledge height while sprinting. |
| Sneaking | Vanilla | Clear **Use vanilla height when sneaking** to set a custom height. |

The height sliders move in 0.05-block increments. **Full range** raises the limit from 2.5 to 10 blocks. **Reset heights** leaves your camera and assistance mode alone.

To keep different settings in one world, enable **Only in this world** before making changes. Turning it off discards that world’s overrides. Camera smoothing and language apply across worlds.

**Multiplayer** · Remote servers decide which movements they accept. Large steps can cause the server to move you back. Check the server rules before using the mod.

## Updating and removal

Run **Install.cmd** again to update. It preserves your settings and backs up the previous version in `Step Backups`. With Minecraft closed, run **Rollback.cmd** to restore the previous installation or remove a first install.

## Project

Based on [Accessible Step](https://github.com/SecretOnline/accessible-step) by secret_online and contributors. Bedrock port by [fABsonSwitch](https://github.com/fABsonSwitch), built with [LeviLamina](https://github.com/LiteLDev/LeviLamina) and [ModMenuBE](https://github.com/AFAlimru/ModMenuBE).

[Build and test guide](TESTS.md) · [MPL 2.0](LICENSE) · [ModMenuBE license](ModMenuBE-MIT.txt) · [Template license](Template-CC0.txt)
