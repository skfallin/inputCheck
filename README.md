<a id="readme-top"></a>

<!-- PROJECT SHIELDS -->
[![Contributors][contributors-shield]][contributors-url]
[![Forks][forks-shield]][forks-url]
[![Stargazers][stars-shield]][stars-url]
[![Issues][issues-shield]][issues-url]
[![MIT License][license-shield]][license-url]
[![Build][build-shield]][build-url]

<!-- PROJECT HEADER -->
<br />
<div align="center">
  <a href="https://github.com/skfallin/inputCheck">
    <img src="images/logo.png" alt="Logo" width="80" height="80">
  </a>

  <h3 align="center">InputCheck</h3>

  <p align="center">
    Portable, zero-dependency keyboard and mouse tester for Windows 10 x64.
    <br />
    <a href="https://github.com/skfallin/inputCheck/releases/latest"><strong>Download Latest Release »</strong></a>
    <br />
    <br />
    <a href="https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml">CI Builds</a>
    &middot;
    <a href="https://github.com/skfallin/inputCheck/issues/new?labels=bug">Report Bug</a>
    &middot;
    <a href="https://github.com/skfallin/inputCheck/issues/new?labels=enhancement">Request Feature</a>
  </p>
</div>

<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li>
      <a href="#about-the-project">About The Project</a>
      <ul>
        <li><a href="#built-with">Built With</a></li>
      </ul>
    </li>
    <li>
      <a href="#getting-started">Getting Started</a>
      <ul>
        <li><a href="#prerequisites">Prerequisites</a></li>
        <li><a href="#installation">Installation</a></li>
      </ul>
    </li>
    <li><a href="#usage">Usage</a></li>
    <li><a href="#roadmap">Roadmap</a></li>
    <li><a href="#contributing">Contributing</a></li>
    <li><a href="#license">License</a></li>
    <li><a href="#contact">Contact</a></li>
    <li><a href="#acknowledgments">Acknowledgments</a></li>
  </ol>
</details>

<!-- ABOUT THE PROJECT -->
## About The Project

**InputCheck** is a portable keyboard and mouse tester for Windows 10 x64 laptops, aimed at older or offline machines where installing runtimes, browsers, or packages is inconvenient or impossible. Copy `InputCheck.exe`, double-click it, keep the window in the foreground, and test the hardware.

When diagnosing hardware, you need to distinguish a stuck key, dead key, or phantom event from a layout, driver, or firmware issue. InputCheck gives an immediate, local view of the events Windows delivers to the active window, with no installer, administrator privileges, account, network access, or configuration files.

It is a manual diagnostic tool, not a keylogger, key remapper, or automated test runner.

### Key Features

* Full 105-key ISO keyboard display, including arrow keys, numeric keypad, distinct numpad `Enter`, and left/right modifiers (`Ctrl`, `Alt`, `Shift`, `Win`).
* Media and system keys exposed by Windows (volume, play/pause, browser, mail, sleep, and similar controls).
* Real-time press and release state with visual highlighting on active keys and buttons.
* Symbolic log of virtual key (`VK`) and scan codes for controls without a keycap in the layout, without converting them into typed text.
* Mouse testing for left, right, middle, `X1`, and `X2` buttons, relative movement, absolute position (when reported by the device), and vertical/horizontal scroll wheels.
* In-memory event log capped at 200 lines, cleared with **PULISCI LOG** ("Clear Log") or `Ctrl+L`.

### Lightweight and Portable

InputCheck is written in native Unicode C++20 for Win32. It reads events via Raw Input and renders with double-buffered User32/GDI, using no UI framework, web engine, background threads, or third-party application libraries.

"Portable" does not mean the executable loads zero DLLs: it links against standard system DLLs and API sets already included in Windows. It means the tested machine needs no separate VC++ Redistributable, .NET, WebView2, Tauri, or other runtime.

The canonical distribution is an MSVC Release x64 build with the static `/MT` CRT (`InputCheck.exe` in `v1.0.0` is ~156 KB). A local MinGW-w64 build is around 228 KB; exact binary size varies with compiler, linker, and build flags.

### Privacy and Security

* The log records symbolic control names and `VK`/scan codes for unknown controls, never typed character content.
* A foreground gate blocks input processing while the window is inactive; losing focus clears all displayed press states.
* No global hooks, persistence, network calls, telemetry, elevation, or configuration files.
* The 200-line log lives strictly in memory and is discarded when the window closes.

### Requirements, Compatibility, and Hardware Limitations

* **OS:** Windows 10 x64. Other architectures and operating systems are not supported.
* **DPI:** Designed for 100% to 200% scaling. `GetDpiForWindow` is resolved dynamically, with a device-context fallback for early Windows 10 builds.
* **SmartScreen:** The executable is unsigned, so Windows SmartScreen may show a warning. Verify the source and SHA-256 checksum before running it.
* **Hardware/firmware:** `Fn` and certain OEM keys handled solely by firmware may not emit Windows events and cannot be detected reliably. Device behavior, BIOS/firmware, and drivers can affect results, so physical testing on the target Windows laptop remains necessary.

### Repository Layout

| Path | Role |
| --- | --- |
| `src/main.cpp` | Win32 window, Raw Input handling, key normalization, state, and GDI rendering. |
| `src/resources.rc`, `src/resource.h`, `src/app.manifest` | Application resources and PerMonitorV2 DPI manifest. |
| `CMakeLists.txt` | CMake configuration enforcing Windows, MSVC, x64, and static CRT (`/MT`). |
| `build-msvc.bat` | Direct MSVC build script using `cl` and `rc`. |
| `.github/workflows/build-windows.yml` | Windows CI workflow: Release build, SHA-256 checksum, and downloadable artifact. |
| `README.md` | Usage, limitations, distribution, and build instructions. |

### Built With

* [![C++20][Cpp-badge]][Cpp-url]
* [![Win32 API][Win32-badge]][Win32-url]
* [![CMake][CMake-badge]][CMake-url]
* [![GitHub Actions][GHA-badge]][GHA-url]

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- GETTING STARTED -->
## Getting Started

You can download a ready-to-run `InputCheck.exe` or compile it yourself on a development machine.

### Prerequisites

* **Target laptop (running the app):** Windows 10 x64. No installer or extra runtimes required.
* **Development computer (building from source):**
  * Windows 10 or Windows 11
  * Visual Studio or Visual Studio Build Tools with the **Desktop development with C++** workload
  * Windows SDK (for `rc.exe`)
  * CMake 3.20+ (optional, if building with CMake instead of `build-msvc.bat`)

### Installation

#### Option 1: Download Prebuilt Binary

Generated binaries are excluded from Git (`.gitignore`), so cloning the repository does not include `dist/InputCheck.exe`.

1. Download `InputCheck.exe` and `InputCheck.exe.sha256` from [GitHub Releases](https://github.com/skfallin/inputCheck/releases/latest).
   Alternatively, open the [Actions](https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml) tab, select a completed run, and download the `InputCheck-windows-x64` artifact.
2. Verify the SHA-256 checksum against `InputCheck.exe.sha256`.

   PowerShell:
   ```powershell
   Get-FileHash .\InputCheck.exe -Algorithm SHA256
   ```

   macOS / Linux:
   ```sh
   shasum -a 256 InputCheck.exe
   ```

3. Copy only `InputCheck.exe` to the Windows 10 x64 machine you want to test and double-click it to launch.

#### Option 2: Build from Source (Development Computer Only)

1. Clone the repository:
   ```sh
   git clone https://github.com/skfallin/inputCheck.git
   cd inputCheck
   ```
2. **Canonical MSVC script:** open an **x64 Native Tools Command Prompt for Visual Studio** and run:
   ```bat
   build-msvc.bat
   ```
   This invokes `rc` and `cl` with `/MT` and writes `dist\InputCheck.exe`.

3. **Alternative CMake build (MSVC x64):**
   ```bat
   cmake -S . -B build -A x64
   cmake --build build --config Release
   ```
   `CMakeLists.txt` configures `MultiThreaded` (`/MT`) for Release and outputs `dist\InputCheck.exe` at the repository root.

4. **Optional MinGW-w64 cross-build (non-canonical):** if you have an x64 MinGW-w64 cross-toolchain installed, you can reproduce the local cross-compiled artifact (including the embedded manifest) with:
   ```sh
   mkdir -p build-mingw dist
   x86_64-w64-mingw32-windres -I src src/resources.rc -O coff -o build-mingw/InputCheck.res
   x86_64-w64-mingw32-g++ -std=c++20 -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -DNOMINMAX -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -municode -mwindows -static -static-libgcc -static-libstdc++ src/main.cpp build-mingw/InputCheck.res -o dist/InputCheck.exe -luser32 -lgdi32
   ```

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- USAGE EXAMPLES -->
## Usage

1. Copy `InputCheck.exe` to the laptop being tested and open it by double-clicking.
2. Keep the InputCheck window in the foreground. Input capture is intentionally restricted to the active window.
3. Press and release every key on the keyboard, then test mouse buttons (`Left`, `Right`, `Middle`, `X1`, `X2`), vertical/horizontal scroll wheels, and pointer movement.
   * **Green** indicates an active press.
   * **Amber** highlights recent movement or scroll wheel activity.
4. Check the event log for keys or controls that have no matching keycap in the layout.
5. Clear the log with the **PULISCI LOG** ("Clear Log") button or `Ctrl+L`.
6. Close the window with `Alt+F4`. `Esc` is intentionally ignored to prevent closing the test by mistake.

When the window loses focus, InputCheck clears active press states and stops processing input until it regains focus.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- ROADMAP -->
## Roadmap

- [x] Native C++20 Win32 portable executable with static CRT (`/MT`)
- [x] 105-key ISO keyboard layout, media/system keys, and mouse/wheel diagnostics via Raw Input
- [x] PerMonitorV2 DPI scaling (100% to 200%) with fallback for early Windows 10 builds
- [x] Automated Windows x64 Release CI workflow with SHA-256 checksums and GitHub Releases (`v1.0.0`)

See the [open issues](https://github.com/skfallin/inputCheck/issues) for a full list of proposed features and known issues.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- CONTRIBUTING -->
## Contributing

Contributions are welcome. Keep the application native, lightweight, and portable without adding external runtimes or dependencies.

* Verify your changes with an MSVC Release x64 build (`build-msvc.bat` or CMake).
* Manually test keyboard and mouse input on a real Windows 10 x64 machine when changing input handling or GDI rendering.
* CI automatically runs on every push and pull request: it configures CMake x64 on Windows, builds Release, generates `InputCheck.exe.sha256`, and uploads the artifact.

1. Fork the Project
2. Create your Feature Branch (`git checkout -b feature/AmazingFeature`)
3. Commit your Changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the Branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Top contributors:

<a href="https://github.com/skfallin/inputCheck/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=skfallin/inputCheck" alt="contrib.rocks image" />
</a>

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- LICENSE -->
## License

Distributed under the MIT License. See [`LICENSE`](LICENSE) for more information.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- CONTACT -->
## Contact

* GitHub: [@skfallin](https://github.com/skfallin)
* Website: [https://torinz.it](https://torinz.it)
* Project Link: [https://github.com/skfallin/inputCheck](https://github.com/skfallin/inputCheck)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- ACKNOWLEDGMENTS -->
## Acknowledgments

* [Microsoft Win32 Raw Input Documentation](https://learn.microsoft.com/en-us/windows/win32/inputdev/raw-input)
* [Best-README-Template](https://github.com/othneildrew/Best-README-Template)
* [Img Shields](https://shields.io)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- MARKDOWN LINKS & IMAGES -->
[contributors-shield]: https://img.shields.io/github/contributors/skfallin/inputCheck.svg?style=for-the-badge
[contributors-url]: https://github.com/skfallin/inputCheck/graphs/contributors
[forks-shield]: https://img.shields.io/github/forks/skfallin/inputCheck.svg?style=for-the-badge
[forks-url]: https://github.com/skfallin/inputCheck/network/members
[stars-shield]: https://img.shields.io/github/stars/skfallin/inputCheck.svg?style=for-the-badge
[stars-url]: https://github.com/skfallin/inputCheck/stargazers
[issues-shield]: https://img.shields.io/github/issues/skfallin/inputCheck.svg?style=for-the-badge
[issues-url]: https://github.com/skfallin/inputCheck/issues
[license-shield]: https://img.shields.io/github/license/skfallin/inputCheck.svg?style=for-the-badge
[license-url]: https://github.com/skfallin/inputCheck/blob/main/LICENSE
[build-shield]: https://img.shields.io/github/actions/workflow/status/skfallin/inputCheck/build-windows.yml?style=for-the-badge&label=build
[build-url]: https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml
[Cpp-badge]: https://img.shields.io/badge/C%2B%2B20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white
[Cpp-url]: https://isocpp.org/
[Win32-badge]: https://img.shields.io/badge/Win32_API-0078D6?style=for-the-badge&logo=windows&logoColor=white
[Win32-url]: https://learn.microsoft.com/en-us/windows/win32/
[CMake-badge]: https://img.shields.io/badge/CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white
[CMake-url]: https://cmake.org/
[GHA-badge]: https://img.shields.io/badge/GitHub_Actions-2088FF?style=for-the-badge&logo=github-actions&logoColor=white
[GHA-url]: https://github.com/features/actions
