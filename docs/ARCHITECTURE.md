# ECML architecture and execution flow

## Main shell

```mermaid
flowchart TD
    Entry["src/cml.cpp<br/>main() and command map"]
    MainHeader["lib/main.hpp<br/>shared includes"]
    Window["lib/winHandler.hpp<br/>GLFW window, input, history"]
    Render["lib/winLib.hpp + lib/stb_easy_font.h<br/>OpenGL setup and text rendering"]
    Dispatch["dispatch(line)<br/>tokenize, validate, select handler"]
    Files["lib/mdr.hpp<br/>filesystem commands"]
    ReadWrite["lib/rw.hpp<br/>read and append to files"]
    Auth["lib/usrAuth.hpp<br/>JSON user operations"]
    AuthState["src/usrAuth.cpp<br/>LoginSuccess definition"]
    UserData["User profile ECML/src/usrs.json<br/>used by user operations"]
    SampleData["src/usrs.json<br/>repository sample"]
    Filesystem["Process working directory and filesystem"]

    Entry --> MainHeader
    Entry --> Window
    MainHeader --> Files
    MainHeader --> ReadWrite
    MainHeader --> Auth
    MainHeader --> Render
    Window --> Render
    Window -->|"submitted line"| Dispatch
    Dispatch --> Files
    Dispatch --> ReadWrite
    Dispatch --> Auth
    Auth --> AuthState
    Auth --> UserData
    Files -->|"delete checks login flag"| AuthState
    Files --> Filesystem
    ReadWrite --> Filesystem
    Auth -.->|"not necessarily used at runtime"| SampleData
```

`src/cml.cpp` creates the command handlers and a map from command names to lambdas. It passes a callback to `win::pullWindow`. When the user submits a line, the window queues it; the callback parses the command and its arguments, looks up the command, validates its argument count, and invokes the matching handler.

The window draws the current directory and input line, plus recent submitted commands. The handlers currently write their status and file contents to standard output/error. The window does not currently collect those streams and draw their messages in its own history display.

### Main shell command routing

```text
User types a line
    -> win::SubmitCommand stores it in the command queues
    -> win::pullWindow calls the callback for pending lines
    -> cml.cpp dispatch parses quoted tokens
    -> commands map selects a lambda
    -> validateArgs checks the argument count
    -> handler class performs the operation
```

The command handler classes and the shared login flag are declared/defined across headers and source files as follows:

```text
cml.cpp
 ├─ MakeDelete (mdr.hpp) ── reads LoginSuccess
 ├─ ReadWrite  (rw.hpp)
 ├─ UAuth      (usrAuth.hpp) ── JSON via json.hpp; flag defined in usrAuth.cpp
 └─ win        (winHandler.hpp) ── uses winLib.hpp ── GLFW + stb_easy_font.h
```