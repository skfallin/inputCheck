# InputCheck

[![Windows 10 x64](https://img.shields.io/badge/Windows-10%20x64-0078D6)](https://github.com/skfallin/inputCheck)
[![Portable](https://img.shields.io/badge/portable-distribution-2ea44f)](https://github.com/skfallin/inputCheck)
[![License: MIT](https://img.shields.io/badge/license-MIT-yellow.svg)](LICENSE)
[![Build portable Windows executable](https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml/badge.svg)](https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml)

**InputCheck** is a portable keyboard and mouse tester for Windows 10 x64 laptops, especially older or offline machines where installing runtimes and packages is inconvenient or impossible. Copy only `InputCheck.exe`, launch it by double-clicking, keep the window in the foreground, and test the hardware.

## Why it exists

A quick diagnosis must distinguish a stuck key, dead key, or one that produces phantom events from a layout, driver, or firmware issue. On an older laptop, however, installing test software, a modern browser, or extra dependencies can be the main problem. InputCheck provides an immediate, local view of the events that Windows receives from the keyboard and mouse, with no installer, administrator privileges, network, or configuration files.

It is not a keylogger, remapping software, or an automated testing program: it is a manual tool for checking the physical input that Windows exposes to the active window.

## Features

- Full 105-key ISO keyboard display, including arrow keys, numeric keypad, distinct numpad `Enter`, and left/right modifiers (`Ctrl`, `Alt`, `Shift`, `Win`).
- Media and system keys exposed by Windows, such as volume, play/pause, browser, mail, and sleep.
- Press and release state; an active key or button is highlighted in the display.
- For controls without a keycap in the layout, a symbolic log of virtual key and scan code, without turning them into typed text.
- Mouse with left, right, middle, `X1`, and `X2` buttons; relative movement, absolute position when reported by the device, and vertical and horizontal wheel input.
- In-memory event log limited to 200 lines, with the **PULISCI LOG** (“Clear Log”) action.

## Quick start on the laptop being checked

1. Get `InputCheck.exe` from the GitHub Actions build artifact, or create one on the development computer.
2. Copy **only** `InputCheck.exe` to the laptop being checked and open it by double-clicking.
3. Keep the window in the foreground. Capture is intentionally limited to the active window.
4. Press and release every key, then test mouse buttons, wheels, and movement. Green indicates a press; amber highlights recent movement or wheel data.
5. Check the log for events with no corresponding graphical control, and clear it with **PULISCI LOG** (“Clear Log”) or `Ctrl+L`.

`Esc` is ignored to avoid accidentally closing the test; use `Alt+F4` to close the window. When focus is lost, InputCheck clears press states and does not process input in the background.

## Lightweight and portable

The application is written in native Unicode C++20 for Win32. It receives input through Raw Input and draws with double-buffered User32/GDI. It uses no framework, web engine, background threads, or external application libraries.

The local MinGW-w64 artifact observed during this preparation is approximately **228 KB**; its size is not guaranteed and can vary with the compiler, linker, and build options. The canonical distribution path is instead MSVC Release with the static `/MT` CRT.

“Portable” does not mean the executable uses no DLLs: it uses the system DLLs and API sets provided by Windows. It means the computer being tested does not need a separate VC++ Redistributable, .NET, WebView2, Tauri, or other application runtimes installed.

## Privacy and security

- The log keeps symbolic control names and `VK`/scan codes for unknown controls, not the contents of typed characters.
- The foreground gate prevents input processing while the window is inactive; losing focus clears the displayed states.
- It uses no global hooks, persistence, network, telemetry, elevation, or configuration files.
- The log stays in memory and is limited to 200 lines; it is lost when the application closes.

## Requirements and compatibility

- Windows 10 x64. Support and distributions for other architectures or operating systems are not claimed.
- Interface designed for DPI from 100% to 200%. `GetDpiForWindow` is resolved dynamically and uses a device-context-based fallback for early Windows 10 versions.
- The executable is unsigned. SmartScreen may show a warning: verify the source and checksum before running it.

### Real hardware limitations

Fn and certain OEM keys handled exclusively by firmware may not generate events for Windows and therefore cannot be detected reliably. Even for exposed controls, device behavior, BIOS/firmware, and drivers can change the result. A physical test on the relevant Windows laptop remains necessary.

## Download and distribution

Generated binaries are intentionally excluded from Git: a clone does not contain `dist/InputCheck.exe`. After a push or pull request, GitHub Actions runs the [Build portable Windows executable](https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml) workflow, produces an MSVC Release x64 build, and attaches `InputCheck.exe` together with `InputCheck.exe.sha256`.

To download them, open the repository’s **Actions** tab, choose a completed workflow run, scroll to **Artifacts**, and download `InputCheck-windows-x64`. No GitHub Release is claimed or published. Developers can generate their own local `dist/InputCheck.exe` using the following procedures.

## Building (development computer only)

Build tools are required only on the developer’s machine, not on the laptop being tested. Windows 10/11, Visual Studio or Visual Studio Build Tools with the Desktop C++ workload, and the Windows SDK are required.

### Canonical MSVC path

From an **x64 Native Tools Command Prompt for Visual Studio**:

```bat
build-msvc.bat
```

The script uses `cl` and `rc`, builds with `/MT`, and writes `dist\InputCheck.exe`.

Alternatively, CMake requires MSVC and an x64 configuration:

```bat
cmake -S . -B build -A x64
cmake --build build --config Release
```

`CMakeLists.txt` sets `MultiThreaded` (`/MT`) for Release; the result is `dist\InputCheck.exe` at the project root.

### Reproducing the existing MinGW-w64 artifact

This path reproduces the type of local artifact with an already installed x64 MinGW-w64 cross-toolchain, including the manifest as a resource. It is not the canonical CI path.

```sh
mkdir -p build-mingw dist
x86_64-w64-mingw32-windres -I src src/resources.rc -O coff -o build-mingw/InputCheck.res
x86_64-w64-mingw32-g++ -std=c++20 -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -DNOMINMAX -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -municode -mwindows -static -static-libgcc -static-libstdc++ src/main.cpp build-mingw/InputCheck.res -o dist/InputCheck.exe -luser32 -lgdi32
```

## Verifying the checksum

For the CI artifact, compare the obtained digest with the contents of `InputCheck.exe.sha256` downloaded with the executable.

PowerShell:

```powershell
Get-FileHash .\InputCheck.exe -Algorithm SHA256
```

Unix/macOS, if the file has been copied locally:

```sh
shasum -a 256 InputCheck.exe
```

## Architecture and repository layout

| Path | Role |
| --- | --- |
| `src/main.cpp` | Win32 window, Raw Input, key normalization, state, and GDI rendering. |
| `src/resources.rc`, `src/resource.h`, `src/app.manifest` | Application resources and manifest. |
| `CMakeLists.txt` | CMake build constrained to Windows, MSVC, and x64 with a static CRT. |
| `build-msvc.bat` | Direct, reproducible MSVC build. |
| `.github/workflows/build-windows.yml` | Windows CI: Release build, SHA-256, and downloadable artifact. |
| `README.md` | Usage, limitations, distribution, and development procedures. |

## CI, contributions, and testing

CI runs on pushes and pull requests: it configures CMake x64 on Windows, builds Release, creates the SHA-256, and fails if the executable is missing before the artifact upload.

To contribute, keep the app native and portable, try an MSVC Release build, and manually verify the keyboard/mouse on a real Windows 10 x64 PC when the change concerns input or rendering. The current validation status is: **strict cross-compilation, imports, resources, and checksum checks passed; no Windows hardware runtime test was run in this environment.**

## License

InputCheck is distributed under the license in [`LICENSE`](LICENSE).
