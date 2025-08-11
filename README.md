# Multiplayer Game - CMake + VS Code Setup

This project is configured for C++ development with CMake and VS Code integration, including Raylib for graphics.

## Prerequisites

- CMake (3.5 or higher)
- GCC/G++ compiler
- GDB debugger
- VS Code with the following extensions:
  - C/C++ Extension Pack
  - CMake Tools

## Project Structure

```
multiplayer/
├── CMakeLists.txt          # CMake configuration
├── src/
│   └── main.cpp           # Main source file
├── build/                 # Build directory (generated)
└── .vscode/               # VS Code configuration
    ├── tasks.json         # Build tasks
    ├── launch.json        # Debug configuration
    ├── c_cpp_properties.json # IntelliSense settings
    └── settings.json      # Workspace settings
```

## Building and Running

### Using VS Code

1. **Build**: Press `Ctrl+Shift+P` and run "Tasks: Run Build Task" or press `Ctrl+Shift+B`
2. **Debug**: Press `F5` to start debugging (automatically builds first)
3. **Run**: Press `Ctrl+Shift+P` and run "Tasks: Run Task" → "Run Application"

### Using Terminal

```bash
# Configure CMake (debug build)
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

# Build the project
cmake --build build --config Debug

# Run the application
./build/multiplayer_game
```

### Build Types

- **Debug**: Includes debug symbols, no optimization (`-g -O0`)
- **Release**: Optimized build for production

## VS Code Tasks

- `CMake Configure`: Configure the CMake project
- `CMake Build Debug`: Build in debug mode (default build task)
- `CMake Build Release`: Build in release mode
- `CMake Clean`: Clean build artifacts
- `Run Application`: Build and run the application

## Debugging

The project is configured for GDB debugging:

1. Set breakpoints in your code
2. Press `F5` to start debugging
3. Use the Debug Console for GDB commands
4. Variables and call stack are shown in the side panels

## Dependencies

- **Raylib**: Graphics library (automatically downloaded by CMake)
- **GLFW**: Window management (included with Raylib)
- **OpenGL**: Graphics API

## CMake Features

- Automatic dependency management with FetchContent
- Debug/Release build configurations
- Compiler warnings enabled
- Export compile commands for IntelliSense
