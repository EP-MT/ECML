# ECML file-by-file guide

This guide covers files included in the repository. The `lib` folder includes both ECML code and vendored third-party headers; those dependencies are identified below rather than explained line by line.

## Top-level files

| File | Purpose |
| --- | --- |
| [`README.md`](../README.md) | Project overview, requirements, build notes, support, and links to these documents. |
| [`LICENSE`](../LICENSE) | MIT license for the project. |

## `src/`

| File | Purpose |
| --- | --- |
| [`src/cml.cpp`](../src/cml.cpp) | Main shell entry point. Prints the startup message, initializes the current directory and command-handler objects, defines the command map and argument validation, parses submitted command lines (including quoted tokens), and starts the GLFW window/input loop. |
| [`src/usrAuth.cpp`](../src/usrAuth.cpp) | Defines the global `LoginSuccess` flag declared in `usrAuth.hpp`. It starts as `false`; the filesystem deletion handler consults it. |
| [`src/usrs.json`](../src/usrs.json) | Sample JSON with an empty `users` array. Runtime user operations use the path returned by `getUsersPath()`; this file is active only if it happens to be at that resolved path. |

## `lib/`

| File | Purpose |
| --- | --- |
| [`lib/main.hpp`](../lib/main.hpp) | Common include aggregator used by `cml.cpp`. It pulls in standard headers and the project headers, including `pac.hpp`, `rw.hpp`, `usrAuth.hpp`, `mdr.hpp`, and `winHandler.hpp`. |
| [`lib/mdr.hpp`](../lib/mdr.hpp) | `MakeDelete` class for creating a file, creating a directory, deleting, renaming, listing, and changing directories. Filesystem deletion checks the `LoginSuccess` flag from user authentication. |
| [`lib/rw.hpp`](../lib/rw.hpp) | `ReadWrite` class for printing a file's contents and appending text to a file. |
| [`lib/usrAuth.hpp`](../lib/usrAuth.hpp) | `UAuth` class for adding, logging in, and deleting users in JSON data. `getUsersPath()` resolves to the current user's profile directory (`USERPROFILE` on Windows, `HOME` otherwise) plus `ECML/src/usrs.json`. The header declares the shared `LoginSuccess` flag and uses `json.hpp`. |
| [`lib/winHandler.hpp`](../lib/winHandler.hpp) | `win` class: creates and manages the GLFW window, receives typed characters and key events, stores submitted commands/history, invokes the callback supplied by `cml.cpp`, and draws the prompt/history. |
| [`lib/winLib.hpp`](../lib/winLib.hpp) | Includes GLFW, Windows, standard container/string/function headers, and `stb_easy_font.h` for the window/rendering code. |
| [`lib/httplib.h`](../lib/httplib.h) | Vendored [cpp-httplib](https://github.com/yhirose/cpp-httplib) single-header HTTP library (version 0.20.0), used by the experimental request code. |
| [`lib/json.hpp`](../lib/json.hpp) | Vendored, single-header [nlohmann/json](https://github.com/nlohmann/json) library (version 3.11.3), used by `UAuth` to load and save JSON. |
| [`lib/stb_easy_font.h`](../lib/stb_easy_font.h) | Vendored public-domain bitmap-font helper. Generates simple quad geometry for text rendered by the OpenGL window. |

## `docs/`

| File | Purpose |
| --- | --- |
| [`docs/ARCHITECTURE.md`](ARCHITECTURE.md) | Diagram and narrative showing the main shell's command flow, code dependencies, separate request experiment, and runtime data paths. |
| [`docs/FILE_GUIDE.md`](FILE_GUIDE.md) | This file; inventory and explanation of the project's source, data, and asset files, with current implementation caveats. |

## `app.rc/`

| File | Purpose |
| --- | --- |
| [`app.rc/ECML.ico`](../app.rc/ECML.ico) | Application icon asset. |

## `bin/`

| File | Purpose |
| --- | --- |
| `bin/ECML.exe` | Prebuilt Windows main-shell executable. It is a build artifact, not source. |