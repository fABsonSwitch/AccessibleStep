# fABs Accessible Step 0.1.1-beta.1

The camera preview adds a render-time filter to the stable movement code. Unit tests passed at 30, 60, 120 and 240 FPS for a one-block rise, including resets on jumps, falls, large position changes and the zero setting. The preview has not been playtested. The live results below refer to 0.1.0.

Windows x64 preview for Bedrock 1.26.60.05, LeviLamina client 26.60.14 and ModMenuBE 0.3.0.

## Movement checks

The supplied Fabric JAR matched SHA-256 D514FAF8CA754DBE1077E199C4939E93A2CF7ADD02D7C92ACC3DF39C0FE7B8CE. The matching Java tag is v2.4.2+26.4. Comparison used bytecode and source. No side-by-side Java gameplay was recorded.

| Check | Result | Evidence |
|---|---|---|
| Client template | Passed | Isolated LeviLauncher instance loaded and enabled the baseline template. |
| First build | Failed | The first build modified client stepping only. Samples 388–396 and 412–420 show a one-block rise followed by a return to the same edge. Camera shake reported. |
| Integrated host | Passed on the sampled route | In the first 932 client ticks, 39 one-block grounded climbs matched the host position on all three axes at a four-tick trace offset. Both sides stayed grounded at the sampled tops. No grounded drops of 0.9 blocks or more occurred. See tests/LocalClimbs.csv in the source. |
| World exit | Passed on retest | First build crashed inside the exit callback. The new callback drops state without reading the departing player. The client logged a normal disconnect and shutdown on retest. |
| Step on by default | Passed | Initial trace showed mode 1, base 0.5625, requested height 1.25 and auto-jump flag 0. |
| Walk, sneak, sprint | Passed in isolation | All 16 combinations of sneak, sprint state, sprint input and forward input passed. Sneak follows the actual Bedrock baseline by default. |
| Step, Off, Auto Jump | Partial | Height selection passed. Native auto-jump input may be overwritten by the game. Verify with vanilla Auto Jump both on and off. |
| Height controls | Partial | Conversion and range limits passed. Normal and full maximums are 2.5 and 10. Check slider display and snapping in game. |
| Preferences | Partial | Profile inheritance, removal, serialization and malformed input passed. Separate remote identifiers and reconnect behavior need testing. |
| Controls | Intentional difference | Only ModMenuBE changes the mode. Step starts enabled. No cycle shortcut or vanilla settings entry. English, Italian, Russian and Simplified Chinese labels included. Controller and touch access untested. |
| Remote servers and LAN | Untested | Host synchronization runs only inside the local process. There is no dedicated server companion. |
| Camera | Passed on the sampled route | The tester reported smooth movement and no pullback after host synchronization. The rise itself uses Bedrock's own camera. No independent smoothing or camera modification. |

### Installation and scope

The official template and the port both built in Release mode. The live route used the diagnostic version. The release removes tracing and checks the loader version. A clean checkout produced the ZIP. The extracted package passed fixture tests for installation, upgrading, retaining a user setting, rollback, removal and refusing an incompatible game version. No production instance was changed.

### Repeat the ledge test

Use a disposable world. Approach a full cube on level ground with three blocks of clearance. Hold forward for two seconds without jumping. Step should clear it and continue forward. Off should stop at the face. Repeat while sprinting and sneaking, then diagonally and up three consecutive ledges. Check for a jump arc, camera shake or a return to the edge. Save and quit, rejoin and check the selected mode.

Also test slabs, snow layers, low ceilings, stairs, fences, 0 and 10 block settings, manual jumps, falls, water, flight, riding, death and dimension changes. Check a second player separately. These scenarios remain unverified unless noted above.

### Build and test

The build used xmake 3.1.3, LLVM clang-cl 22.1.8, VS 2026 MSVC 14.52.37025, Windows SDK 10.0.26100.0 and LeviBuildScript 0.6.1. In a Windows x64 developer shell with Git, xmake and LLVM on PATH, run the following from the extracted source folder.

```powershell
.\Build.ps1
cl.exe /nologo /EHsc /std:c++20 /utf-8 tests/StepTests.cpp /Fe:StepTests.exe
.\StepTests.exe
.\tests\InstallTests.ps1 -Zip '.\fABs Accessible Step 0.1.1-beta.1.zip'
```

Use Build.ps1 -Probe only for a short test in a disposable instance. That version writes client and host coordinates to motion.csv and host.csv in its mod directory. The release build omits these writes. The fixture test uses placeholder dependency files and checks file installation only. The lip package installs only the native mod folder. The Windows installer is available for manual setup.




