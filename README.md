# fABs Accessible Step · Camera preview

**F8 → fABs Accessible Step → Config → Camera smoothing (ms)** controls how quickly the view follows an upward step. Start at **150 ms**. Try **200 ms** for a slower rise, or **0** for the original camera. This setting affects the local view only. The preview has passed timing tests and still needs an in-game check.

Use **Rollback.cmd** before returning to 0.1.0 to restore the previous settings format. The download link below points to the stable release.

Walk straight up a block without pressing jump. Step starts on. Sneaking keeps Bedrock’s normal step height so you can work along edges.

### Install

Once the [LeviMC catalog](https://levimc.org/mods/) lists the mod, search for **fABs Accessible Step** in LeviLauncher or use the launcher command below.

```sh
LeviLauncher.exe mod install fABsonSwitch/AccessibleStep -i "Your instance"
```

Or download [the Windows client ZIP](https://github.com/fABsonSwitch/AccessibleStep/releases/latest/download/AccessibleStep-client-windows-x64.zip).

Use **Bedrock for Windows 1.26.60.05**, **LeviLamina client 26.60.14** and **ModMenuBE 0.3.0**. Close the game, extract the ZIP and open **Install.cmd**. Pick the LeviLauncher instance you want. Your existing worlds and packs stay where they are.

For a manual install, copy the **fABs Accessible Step** folder inside **mods** to your instance’s **mods** folder. Keep the spaces in the name. If you already have a copy, keep its **config** folder. No packs or experimental switches are required.

### Try it

In a local world, walk straight at a single block with clear space above it. Keep walking. To compare, open **F8 → fABs Accessible Step → Config → Step assistance → Off**. Try the same block again. Pick **Step** to switch back. F8 is ModMenuBE’s default key. There’s no separate toggle key.

- **Step** uses collision stepping. Walking and sprinting start at 1.25 blocks.
- **Off** restores normal step height and requests no automatic jumps.
- **Auto Jump** uses the movement input’s automatic jump flag and normal step height.

Use the sliders for finer control. Clear **Use vanilla height when sneaking** to set a custom sneak height. **Full range** extends the sliders from 2.5 to 10 blocks. **Reset heights** leaves the selected mode alone.

**Only in this world** appears when a world identifier is available. Turn it on before changing settings to keep a separate copy. Turning it off discards that copy. Settings are shared by users of the same launcher instance. Language is always global.

### Compatibility

Test on a spare local world first. Remote servers control movement and may correct large steps. Use only where allowed. This build includes no remote server plugin. See [test notes](TESTS.md) for open issues.

### Remove

Close Minecraft and open **Rollback.cmd**. Select the same instance. It restores the previous installation or moves a first install out of the mods folder. Backups are under **Step Backups** in the instance. To remove manually, move the mod folder out of **mods** while the game is closed.

### Credits

Based on [Accessible Step 2.4.2+26.4](https://github.com/SecretOnline/accessible-step/tree/8d0105663c43588c0a00cf276c68b8ce0ed834ee) by secret_online and contributors. Bedrock port distributed under MPL 2.0. The matching source archive accompanies this build. [ModMenuBE](https://github.com/AFAlimru/ModMenuBE) API by AFAlimru, MIT. [LeviLamina mod template](https://github.com/LiteLDev/levilamina-mod-template/tree/82f3e2a1eab40c519eba0ed3427e8e779e6d99c3), CC0.



