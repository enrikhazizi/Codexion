# Codexion

A multithreaded simulation where coders share dongles around a table. Each coder
repeatedly compiles, debugs, and refactors until they finish their work or burn
out. Inspired by the dining philosophers problem.

## Requirements

- POSIX environment (Linux, macOS, WSL)
- `cc` with pthread support
- `make`

## Build

```bash
make
```

## Usage

```bash
./codexion n burnout compile debug refactor compiles cooldown scheduler
```

| Argument    | Description                                      |
|-------------|--------------------------------------------------|
| `n`         | Number of coders (and dongles)                   |
| `burnout`   | Max lifetime per coder (ms)                      |
| `compile`   | Time spent compiling while holding dongles (ms)  |
| `debug`     | Time spent debugging (ms)                        |
| `refactor`  | Time spent refactoring (ms)                      |
| `compiles`  | Number of compile cycles required per coder      |
| `cooldown`  | Dongle cooldown after compile (ms)               |
| `scheduler` | Scheduling strategy: `FIFO` or `EDF`             |

## Example

```bash
./codexion 4 10000 1000 500 500 3 200 FIFO
```

Example output:

```
0 0 is compiling
0 1 is compiling
...
500 0 is debugging
...
Thread 0 done, Compilation done 3
```

Timestamps are milliseconds since the simulation started. Each line shows
`<timestamp> <coder_id> is <activity>`.

## Clean

```bash
make clean    # remove object files
make fclean   # remove object files and binary
make re       # rebuild from scratch
```

## Project layout

```
include/codexion.h   # types and function declarations
src/main.c           # entry point, setup, teardown
src/parser.c         # argument parsing and validation
src/threading.c      # thread and mutex initialization
src/processes.c      # coder activity loop (compile, debug, refactor)
```

## Naming conventions

This project follows a simple 42-style naming scheme:

| Kind              | Pattern              | Example                          |
|-------------------|----------------------|----------------------------------|
| Struct tag        | `s_<name>`           | `s_table`, `s_thread`            |
| Typedef alias     | `t_<name>`           | `t_table`, `t_arg`               |
| Functions         | `snake_case`         | `create_threads`, `parse_args`   |
| Variables         | `snake_case`         | `thread_id`, `dongle_left`       |
| Mutex pointers    | descriptive + `_`    | `dongle_left`, `logging`         |

Guidelines:

- Type names use the `t_` prefix; struct tags use `s_`.
- Names describe role, not type: `table` not `t_table_var`.
- One concept, one name: `t_table` holds coders and dongles; the variable is `table`.
- Avoid abbreviations unless they are project terms (`arg`, `ms` in comments).
