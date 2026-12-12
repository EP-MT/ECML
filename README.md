# ECML

A C++ made shell for running short commands in a GLFW window. It is a learning project as well as a functional experiment; it is **not intended to replace PowerShell or Command Prompt**.

The window accepts commands, displays the current directory and command history, and passes submitted lines to the command dispatcher. The current command implementations perform filesystem operations, read and write files, and manage a basic local user list.

## Repository guide

- [File-by-file guide](docs/FILE_GUIDE.md) describes the source, data, and asset files in this folder.
- [Architecture and flow](docs/ARCHITECTURE.md) shows how the application pieces connect.
- [LICENSE](LICENSE) contains the project's MIT license.

## Installation and running

Clone the repository or download the `ECML` folder. A prebuilt Windows executable is included at `bin/ECML.exe`; run it from a working directory where it can access the files it needs. Filesystem commands use the process's current working directory.

## Commands

The main shell's command names and argument validation are defined in `src/cml.cpp`. Type `help` in the application for the built-in list.
## Building

The project is Windows-specific and uses C++. There is currently no checked-in build script or build configuration. The main shell source files are `src/cml.cpp` and `src/usrAuth.cpp`; include headers from `lib` and link GLFW, GLAD, and the required Windows/OpenGL libraries. The source also requires a compatible C++ standard library with `std::filesystem` support.

## Customization

ECML is open source; you can add or modify commands. The dispatcher is the `commands` map in `src/cml.cpp`. Add a command entry there and call the relevant functionality from the headers in `lib`. The existing command handlers are organized into small classes, such as `MakeDelete`, `ReadWrite`, and `UAuth`.

The graphical input loop and command-history display are implemented by `win` in `lib/winHandler.hpp`; rendering helpers and GLFW includes are in `lib/winLib.hpp`. See the architecture guide before changing how commands are submitted or displayed.

## Project history and support

- GitHub: [@EP_MT](https://github.com/EP-MT)
- Suggestions or improvements: portelli.ethan@gmail.com
- Report bugs through the repository's GitHub issues.

## Requirements

- Windows (the application currently uses Windows APIs and headers)
- GLFW 3
- GLAD
- A C++ compiler and standard library compatible with the source

The repository includes vendored headers for JSON, and bitmap-font rendering. The exact build setup may need adjustment for your compiler and dependency installation.

## License

ECML is distributed under the [MIT License](LICENSE).
