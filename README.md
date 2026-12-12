# ECML

A C++ made shell for running short commands in a GLFW window. It is a learning project as well as a functional experiment, and is **not intended to replace PowerShell or Command Prompt**.

The window accepts commands, displays the current directory and command history, and passes submitted lines to the command dispatcher. The current commands perform filesystem operations, read and write files, and provide basic local user operations.

## Documentation

- [File-by-file guide](docs/FILE_GUIDE.md) describes the project files and their roles.
- [Architecture and flow](docs/ARCHITECTURE.md) shows how the main shell components connect.
- [LICENSE](LICENSE) contains the MIT license.

## Authors

- [@EP_MT](https://github.com/EP-MT)
- Ethan Portelli

## Installation and running

Clone the repository or download the `ECML` folder. A prebuilt Windows executable is included at `bin/ECML.exe`. Run it from a working directory where it can access the files it needs; filesystem commands use the process's current working directory.

## Commands and customization

The command names and argument validation are defined in the `commands` map in `src/cml.cpp`. Type `help` in the application for the built-in list; check the command map for exact argument requirements.

The project is open source and organized across several files and handler classes, such as `MakeDelete`, `ReadWrite`, and `UAuth`. To add a shell command, add an entry to the command map and call the relevant handler functionality. The graphical input loop and command-history display are implemented by `win` in `lib/winHandler.hpp`.

## Building

The project is Windows-specific and uses C++. There is currently no checked-in build script or compile-arguments file. The main shell source files are `src/cml.cpp` and `src/usrAuth.cpp`; include headers from `lib` and link GLFW, GLAD, and the required Windows/OpenGL libraries. The source also requires a compatible C++ standard library with `std::filesystem` support.

## Requirements

- Windows (the application currently uses Windows APIs and headers)
- GLFW 3
- GLAD
- A compatible C++ compiler and standard library

The repository includes vendored headers for JSON, and bitmap-font rendering. The exact build setup may need adjustment for your compiler and dependency installation.

## Support

The project is actively developed. For suggestions or improvements, email portelli.ethan@gmail.com. Please report bugs through the repository's GitHub issues.

## License

ECML is distributed under the [MIT License](LICENSE).
