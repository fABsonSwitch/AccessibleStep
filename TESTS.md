# Building and testing

Build on Windows x64 with Visual Studio C++ tools, Git, LLVM and xmake on PATH. The release toolchain uses xmake 3.1.3, clang-cl 22.1.8, MSVC 14.52.37025 and Windows SDK 10.0.26100.0. The project pins LeviLamina 26.60.14 and LeviBuildScript 0.6.1.

From a developer PowerShell session in the repository root, run

```powershell
.\Build.ps1
cl.exe /nologo /EHsc /std:c++20 /utf-8 tests/StepTests.cpp /Fe:StepTests.exe
.\StepTests.exe
.\tests\InstallTests.ps1 -Zip '.\AccessibleStep-client-windows-x64.zip'
```

The installer test runs against a temporary directory with placeholder dependencies. It checks installation, upgrade, settings retention, rollback, removal and refusal of an incompatible game version.

## Camera smoothing

The camera tests simulate a grounded rise at 30, 60, 120 and 240 FPS. They cover 150 and 300 ms, the zero setting, jumps, falls, large position changes and settings migration. The 300 ms setting still needs a live gameplay check.

For a visual comparison, walk up three consecutive full blocks at 0 ms and again at 300 ms. The view should rise more gradually at 300 ms while the player clears the same ledges. Repeat with manual jumps and drops. A scene change should reset the filter.

## Local movement

The 0.1.0 gameplay test used Bedrock 1.26.60.05 and ModMenuBE 0.3.0 in an isolated LeviLauncher instance. All [39 sampled climbs](tests/LocalClimbs.csv) matched the integrated server position after aligning the two traces by four ticks. The tester reported no pullback. Disconnect and shutdown completed normally.

For a short diagnostic run, use `.\Build.ps1 -Probe` in a disposable instance. This build writes player coordinates to `motion.csv` and `host.csv` in the mod folder. The release build omits tracing.

Remote servers, LAN, controller navigation and touch input remain unverified.
