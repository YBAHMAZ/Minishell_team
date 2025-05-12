# Minishell

A simplified Unix shell written in C. This project replicates core features of a shell such as command execution, redirections, pipes, and built-in commands.

## 🧠 Features

- Prompt display and user input handling
- Command parsing and execution
- Support for:
  - Pipes (`|`)
  - Redirections (`>`, `>>`, `<`)
  - Built-in commands (`cd`, `echo`, `pwd`, `export`, `unset`, `env`, `exit`)
- Environment variable handling (`$HOME`, `$PATH`, etc.)
- Signal handling (`Ctrl+C`, `Ctrl+D`, etc.)
- Error messages similar to Bash
- Memory leak management

## 🛠 Build

To build the project, use `Makefile`:

```bash
make
```
