# Simple Shell

This is our Holberton project: a simple UNIX command interpreter written in C.
Our shell is called `hsh`. It reads a command, finds the program, runs it in a
new process, waits for it to finish, and then asks for the next command, just
like `/bin/sh`.

## How it works

1. It prints a prompt `($) ` (only in interactive mode).
2. It reads a line with `getline`.
3. It splits the line into words with `strtok`.
4. It looks for the command in the folders of the `PATH` variable.
5. It creates a child process with `fork` and runs the command with `execve`.
6. The parent waits for the child with `wait`, then shows the prompt again.
7. It stops when the user types `exit` or presses `Ctrl+D` (end of file).

## How to compile

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## How to use it

Interactive mode:

```
$ ./hsh
($) /bin/ls
hsh main.c shell.c
($) exit
$
```

Non-interactive mode:

```
$ echo "/bin/ls" | ./hsh
hsh main.c shell.c
```

## Errors

When a command is not found, the shell prints the same error as `sh`, but with
its own name (`argv[0]`):

```
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## Built-in commands

- `exit` : leaves the shell
- `env` : prints the environment

## Files

- `shell.h` : the header with all the prototypes
- `main.c` : the main loop (prompt, read a line, run it)
- `split_line.c` : splits a line into words
- `execute.c` : runs a command with fork, execve and wait, and prints errors
- `README.md` : this file
- `man_1_simple_shell` : the manual page of the shell
- `AUTHORS` : the people who worked on this project

## Manual page

```
man ./man_1_simple_shell
```

## Authors

See the [AUTHORS](AUTHORS) file.
