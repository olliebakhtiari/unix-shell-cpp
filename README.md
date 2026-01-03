# Shell Implementation in C++

A simple Unix-like shell implemented in C++. This shell supports basic commands, redirection, pipelines, and command history.

## Features

### Built-in Commands
- `echo [args]` - Print arguments to stdout
- `exit` - Exit the shell
- `type <command>` - Show whether a command is a builtin or external executable
- `pwd` - Print the current working directory
- `cd [directory]` - Change directory (defaults to HOME if no argument)
- `history` - Display command history
  - `history <n>` - Show last n commands
  - `history -r <file>` - Read history from file
  - `history -w <file>` - Write history to file
  - `history -a <file>` - Append new history to file

### External Programs
Execute any program found in PATH, with full argument support.

### Advanced Features
- **Redirection**: `>`, `>>`, `2>`, `2>>` for stdout/stderr redirection
- **Pipelines**: Chain commands with `|`
- **Quoting**: Single and double quotes for argument parsing
- **Escaping**: Backslash escaping (with differences between single/double quotes)
- **Autocompletion**: Tab completion for commands and executables
- **Command History**: Persistent history with readline integration

## Building

This project uses CMake for building.

### Prerequisites
- CMake 3.10+
- C++17 compatible compiler
- readline library
- vcpkg (for dependency management)

### Build Steps
1. Clone the repository
2. Run the build script: `./shell.sh`
3. The executable will be in `build/shell`

### Running Tests
```bash
cd build
./tests
```

## Usage

Run the shell:
```bash
./shell.sh
```

Or directly:
```bash
./build/shell
```

The shell provides an interactive prompt `$ ` where you can enter commands.

## Examples

```bash
$ echo hello world
hello world
$ pwd
/home/user
$ cd /tmp
$ pwd
/tmp
$ ls | grep txt
file.txt
$ echo "hello > output.txt" > output.txt
$ cat output.txt
hello > output.txt
$ history
  1  echo hello world
  2  pwd
  ...
```

## Project Structure

- `src/` - Source code
  - `main.cpp` - Entry point
  - `shell.cpp` - Shell implementation
  - `shell.hpp` - Header file
- `tests/` - Unit tests (Catch2)
- `CMakeLists.txt` - Build configuration
- `shell.sh` - Build script
- `vcpkg.json` - Dependencies

## Implementation Details

- **Parsing**: Custom tokenization with quote and escape handling
- **Execution**: Fork/exec for external programs, direct execution for builtins
- **Pipelines**: Implemented using pipes and process management
- **Redirection**: File descriptor manipulation
- **History**: Integration with readline library

## Contributing

This is a Codecrafters challenge implementation. For the challenge requirements, see [Codecrafters Shell](https://codecrafters.io/challenges/shell).

## License

This project is part of Codecrafters and follows their licensing terms.