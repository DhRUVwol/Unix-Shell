# Mini Unix Shell

A lightweight, custom Unix-like command shell implemented in C++. This project was built to understand and work directly with POSIX system calls, process management, and inter-process communication.

## Features

- **Process Execution:** Supports running standard Unix commands using `fork()` and `execvp()`.
- **Command Piping:** Connect multiple commands together using the `|` operator (e.g., `ls -l | grep txt | wc -l`).
- **I/O Redirection:** Redirect standard input and output using `<`, `>`, and `>>`.
- **Background Jobs:** Run commands in the background by appending `&` to the command. The shell won't block and will clean up the zombie processes automatically.
- **Signal Handling:** Gracefully handles `SIGINT` (Ctrl+C) and `SIGTSTP` (Ctrl+Z) so the shell itself doesn't crash when you try to kill a running child process. It also uses a `SIGCHLD` handler to reap background jobs asynchronously.
- **Built-in Navigation:** Supports basic built-in commands like `cd` and `exit`.

## Tech Stack
- **Language:** C++17
- **APIs:** POSIX (Linux/macOS compatible)

## Build Instructions

You can build the shell using the provided Makefile. Just make sure you have `g++` or `clang++` installed on your machine.

```bash
# Clone the repository and navigate into the folder
cd "Unix Shell"

# Build the project
make
```

If you prefer using CMake, a `CMakeLists.txt` is also included:
```bash
mkdir build && cd build
cmake ..
make
```

## Usage

After building, start the shell by running:

```bash
./minish
```

You'll be greeted with the `minish>` prompt. From here, you can run normal terminal commands:

```bash
minish> echo "Hello World" > test.txt
minish> cat < test.txt
Hello World
minish> sleep 5 &
[Background] Started 1 jobs
minish> ls -l | wc -l
```

## Project Structure
- `src/main.cpp`: Entry point.
- `src/shell.cpp` & `include/shell.h`: The main REPL loop and signal handlers.
- `src/parser.cpp` & `include/parser.h`: String tokenization and parsing logic for pipelines and redirections.
- `src/executor.cpp` & `include/executor.h`: Handling `fork`, `exec`, `pipe`, `dup2` and managing process lifecycles.
