# Basic Linux Command Shell

## Overview

The **Basic Linux Command Shell** is a simple command-line interpreter developed in C. It allows users to interact with the operating system by entering commands, executing external programs, navigating directories, and using pipes to connect commands.

The project demonstrates fundamental operating system concepts, including process creation, process execution, process management, and inter-process communication.

## Features

- **Command Execution:** Executes external Linux commands using `execvp()`.
- **Process Creation:** Uses `fork()` to create child processes.
- **Process Management:** Uses `waitpid()` to synchronise parent and child processes.
- **Directory Navigation:** Implements the `cd` command using `chdir()`.
- **Home Directory Navigation:** Supports navigation to the user's home directory.
- **Piping:** Connects two commands using the pipe (`|`) operator.
- **Shell Termination:** Allows users to exit the shell using the `exit` command.

## Technologies Used

- C Programming Language
- Linux / Unix
- GCC Compiler
- Git and GitHub

## Technical Skills Demonstrated

- **C Programming:** Functions, arrays, pointers, strings, and conditional statements.
- **Process Management:** Process creation and execution using `fork()` and `execvp()`.
- **Inter-Process Communication (IPC):** Implementing pipes to facilitate communication between processes.
- **System Calls:** Working with `fork()`, `execvp()`, `waitpid()`, `pipe()`, `dup2()`, and `chdir()`.
- **File Descriptors:** Managing standard input, standard output, and pipe file descriptors.
- **Input Parsing:** Reading and tokenising user commands for execution.
- **Input/Output Redirection:** Redirecting standard input and output using `dup2()`.
- **Linux Command-Line Operations:** Navigating directories, compiling programs, and executing commands.
- **Version Control:** Managing source code using Git and GitHub.

## Project Structure

```text
Basic_Linux_Command_Shell/
│
├── shell.c
└── README.md
```

## Requirements

- Linux environment or Windows Subsystem for Linux (WSL).
- GCC compiler.
- Terminal.

## Installation and Setup

### 1. Clone the repository

```bash
git clone https://github.com/AntonetteRobinson/Basic_Linux_Command_Shell.git
```

### 2. Navigate to the project directory

```bash
cd Basic_Linux_Command_Shell
```

### 3. Compile the program

```bash
gcc shell.c -o shell
```

### 4. Run the shell

```bash
./shell
```

## Usage

Once the shell starts, the following command prompt appears:

```text
basic_shell>>>
```

### Examples

**Display the current directory**
```bash
pwd
```

**List directory contents**
```bash
ls
```

**Display a message**
```bash
echo Hello World
```

**Change directories**
```bash
cd Documents
```

**Navigate to the home directory**
```bash
cd
```

**Use pipes**
```bash
ls | wc -l
```

This executes `ls` and passes its output to `wc -l`, which counts the number of lines.

**Exit the shell**
```bash
exit
```

## Operating System Concepts

| Concept | Implementation | Purpose |
|---|---|---|
| Process Creation | `fork()` | Creates child processes. |
| Program Execution | `execvp()` | Executes the requested program. |
| Process Synchronisation | `waitpid()` | Allows the parent process to wait for child processes. |
| Inter-Process Communication | `pipe()` | Establishes communication between processes. |
| Input/Output Redirection | `dup2()` | Redirects standard input and output. |
| Directory Management | `chdir()` | Changes the shell's current working directory. |

## Limitations

This is a basic shell implementation and does not aim to replicate all the functionality of a fully featured Linux shell.


## Author

**Antonette Robinson**

BSc Computer Science  
University of the West Indies
