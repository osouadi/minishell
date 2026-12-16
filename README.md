*This project has been created as part of the 42 curriculum by osouadi, ebabkran

# Minishell

## Description

Minishell is a lightweight Unix shell written in C as part of the 42 curriculum at 1337 Coding School. Inspired by Bash, it explores how command-line interpreters work and how Unix systems manage processes, file descriptors and inter-process communication.

The goal is to recreate a subset of Bash, including command parsing, program execution, environment variable expansion, pipelines, redirections, built-in commands and signal handling.

## Features

- Interactive prompt and command history using GNU Readline.
- Command parsing with single and double quotes.
- External command execution through `PATH`, absolute paths and relative paths.
- Environment variable expansion (`$HOME`, `$USER`) and exit status expansion (`$?`).
- Pipelines connecting multiple commands.
- Input, output, append and heredoc redirections.
- Built-in commands for directory navigation and environment management.
- Bash-like interactive signal handling.

## Instructions

### Prerequisites

- A Unix-like environment.
- A C compiler and Make.
- GNU Readline development library.

On Debian, Ubuntu or Kali Linux, install the dependencies:

```bash
sudo apt update
sudo apt install build-essential libreadline-dev
```

### Compilation and execution

From the root of the cloned repository:

```bash
make
./minishell
```

### Makefile commands

| Command | Description |
| --- | --- |
| `make` | Compile the project. |
| `make clean` | Remove object files. |
| `make fclean` | Remove object files and the executable. |
| `make re` | Rebuild the project from scratch. |

## Built-in commands

| Command | Description |
| --- | --- |
| `echo [-n]` | Print text, optionally without a trailing newline. |
| `cd [path]` | Change the working directory using a relative or absolute path. |
| `pwd` | Print the current working directory. |
| `export` | Set or export environment variables. |
| `unset` | Remove environment variables. |
| `env` | Display the environment. |
| `exit` | Exit the shell. |

## Redirections and pipes

| Operator | Description | Example |
| --- | --- | --- |
| `<` | Redirect input from a file. | `cat < input.txt` |
| `>` | Redirect output to a file, overwriting its contents. | `echo hello > output.txt` |
| `>>` | Append output to a file. | `echo world >> output.txt` |
| `<<` | Read input until a delimiter is reached (heredoc). | `cat << EOF` |
| `\|` | Connect the output of one command to the input of another. | `ls \| wc -l` |

## Usage examples

Run these commands inside Minishell:

```bash
pwd
ls -la | grep .c
export NAME=Minishell
echo "$NAME"
echo '$NAME'
echo "Hello" > output.txt
cat < output.txt
cat output.txt | wc -w
echo $?
```

Heredoc example:

```bash
cat << EOF
Hello from Minishell
EOF
```

## Keyboard shortcuts

| Shortcut | Interactive behavior |
| --- | --- |
| `Ctrl+C` | Interrupt the current input and display a new prompt. |
| `Ctrl+D` | Exit the shell when the input line is empty. |
| Ctrl + Backslash | Do nothing at the interactive prompt. |
| Up / Down arrows | Navigate command history. |

## How a shell works

```text
User input
    |
    v
Tokenization and parsing
    |
    v
Variable expansion and command preparation
    |
    v
Redirection and pipeline setup
    |
    v
Built-in or external command execution
    |
    v
Exit status and next prompt
```

This diagram illustrates a general command-processing flow. Unix functions such as `fork()`, `execve()`, `waitpid()`, `pipe()` and `dup2()` are central to understanding how shells execute programs and connect their input and output streams.

## Technical concepts

- C programming and dynamic memory management.
- Unix processes and system calls.
- File descriptors and inter-process communication.
- Lexical analysis, parsing and environment variable expansion.
- Signal handling and process synchronization.
- Error handling and resource cleanup.


## Resources

- [GNU Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html) — shell behavior, quoting, expansions and redirections.
- [GNU Readline Library](https://tiswww.case.edu/php/chet/readline/rltop.html) — interactive input and history.
- [Linux manual pages](https://man7.org/linux/man-pages/) — Unix system calls and library functions.
- [POSIX Shell Command Language](https://pubs.opengroup.org/onlinepubs/9799919799/utilities/V3_chap02.html) — shell syntax and behavior.
- Minishell subject, 42 curriculum, version 10.0 — project requirements.
