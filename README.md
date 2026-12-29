# HideYourVersion

> **Educational & Research Purpose Only**
>
> This repository is provided strictly for educational purposes, Windows internals research, and controlled laboratory testing (e.g., studying how Windows build numbers are exposed via `KUSER_SHARED_DATA`, `nt!NtBuildNumber`, and registry views).
>
> Do **not** use this project to bypass licensing checks, deceive third-party software, evade security controls, or modify systems you do not own or have explicit authorization to test. Loading unsigned kernel drivers requires Windows Test-Signing mode or authorized signing and can cause system instability (BSOD) if misused.

---

## Overview

**HideYourVersion** (`v1.3`) is an experimental Windows internals study consisting of a WDK kernel-mode driver (`main.c`) and a Win32/WebView2 desktop controller (`HideYourVersion.cpp`). It explores how user-mode and kernel-mode components read OS build metadata, alongside local backup, diagnostics, and status inspection utilities.

## Repository Contents

| File | Description |
|---|---|
| `main.c` | WDK kernel driver (`\Device\WinVerPatch`) implementing `IOCTL_PATCH_BUILD` with MDL mapping and rollback checks for `KUSER_SHARED_DATA` / `NtBuildNumber`. |
| `HideYourVersion.cpp` | Win32 + WebView2 desktop interface (`v1.3`) for status inspection (CI / Test-Signing / HVCI), registry snapshot backup/restore (`hyv_registry_backup.dat`), Windows Restore Point creation, DbgEng crash dump inspection, and update checks. |
| `build.bat` | Build script for compiling the kernel driver (`hyv_early_fixed.sys`) using Visual Studio 2022 and WDK `10.0.26100.0`. |
| `trace_clean.bat` / `trace_clean.ps1` | Administrative helper scripts for cleaning temporary/local artifacts in test environments. |
| `version.txt` | Current version metadata (`1.3`). |
| `update.zip` | Packaged update archive referenced by the desktop app's version check. |

## Prerequisites (Lab / Build Environment)

- **OS:** Windows 10 / Windows 11 (x64)
- **Compiler & SDK:** Visual Studio 2022 (MSVC x64) + Windows Driver Kit (WDK `10.0.26100.0`)
- **Runtime:** Microsoft Edge WebView2 Runtime (for the desktop UI)
- **Privileges & Signing:** Administrator privileges and a valid test-signing environment (such as an isolated VM with Test Signing enabled) are required to build and test kernel drivers safely.

## Building the Driver

From an elevated environment with Visual Studio 2022 and WDK `10.0.26100.0` installed:

```bat
build.bat
```

This compiles `main.c` into `hyv_early_fixed.sys` with `/W4 /WX /GS /guard:cf`.

## Safety & Disclaimer

- Always test kernel-mode code inside an **isolated virtual machine** with snapshots enabled.
- Create a registry backup and Windows System Restore point before experimenting with system configuration changes.
- The author assumes no liability for system instability, data loss, or misuse of the code in this repository.