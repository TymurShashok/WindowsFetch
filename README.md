<div align="center">

# WindowsFetch

Lightweight, live-updating system information tool for Windows written in C++.

![Platform](https://img.shields.io/badge/Platform-Windows%2010%20%2F%2011-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![License](https://img.shields.io/github/license/TymurShashok/WindowsFetch?style=for-the-badge&color=A3E635)

<br>

![WindowsFetch Screenshot](assets/screenshot.png)

</div>

## Features

- **Host & OS** — Computer hostname via WinAPI and accurate Windows 10 / 11 detection via the Registry.
- **CPU** — Processor model string read directly through `__cpuid`.
- **GPU** — Multi-GPU detection via `DXGI` (filters out Microsoft Basic Render Driver).
- **Live Monitoring** — RAM usage (`GiB`) and system uptime updated every second in place.
- **Custom ASCII Art & Color** — Loads logo from `assets/logo.txt` with 24-bit TrueColor ANSI rendering.

## Requirements

- Windows 10 / 11
- CMake 3.10+
- C++17 compiler (MSVC or MSYS2 MinGW-w64)

## Build & Run

```bash
git clone https://github.com/TymurShashok/WindowsFetch.git
cd WindowsFetch
cmake -B build
cmake --build build
cd build
./WindowsFetch.exe
```

Press `q` or `Esc` to exit.

## Customization

- **Logo:** Edit `assets/logo.txt` and rebuild.
- **Accent Color:** Update the ANSI RGB sequence in `include/ansiColor.hpp`.

## Project Structure

```text
WindowsFetch/
├── assets/
│   ├── logo.txt
│   └── screenshot.png
├── include/
│   ├── ansiColor.hpp
│   ├── asciiArtLoader.hpp
│   ├── cursor.hpp
│   └── terminalRenderer.hpp
├── src/
│   ├── asciiArtLoader.cpp
│   ├── main.cpp
│   └── terminalRenderer.cpp
└── CMakeLists.txt
```

## License

See [LICENSE](LICENSE) for details.