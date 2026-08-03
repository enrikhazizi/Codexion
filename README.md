*This activity has been created as part of the 42 curriculum by ehazizi.*

# Codexion

## Description

Codexion is a multithreaded simulation inspired by the dining philosophers problem.
Several coders sit around a circular table. Each coder needs two USB dongles to
compile, then debugs and refactors before trying again. Dongles are shared and
limited: there is one dongle between each pair of neighbors.

The goal is to coordinate access to dongles fairly and safely using POSIX threads,
mutexes, condition variables, and a custom min-heap priority queue. The simulation
stops when every coder has compiled enough times, or when one coder burns out because
they did not start compiling within their deadline.

Two scheduling policies are supported:

- **edf** — Earliest Deadline First. The coder with the earliest burnout deadline
  (`last_compile_start + time_to_burnout`) is granted the dongle first.
- **fifo** — First In, First Out. The coder whose request arrived first is granted
  the dongle first.

After a dongle is released, it stays unavailable until its cooldown period ends.

## Instructions

### Requirements

- POSIX environment (Linux, macOS, WSL)
- `cc` with pthread support
- `make`

### Build

```bash
make
```

### Usage

```bash
./codexion n burnout compile debug refactor compiles cooldown scheduler
```

| Argument    | Description                                              |
|-------------|----------------------------------------------------------|
| `n`         | Number of coders (and dongles)                           |
| `burnout`   | Max time since last compile start before burnout (ms)    |
| `compile`   | Time spent compiling while holding dongles (ms)          |
| `debug`     | Time spent debugging (ms)                                |
| `refactor`  | Time spent refactoring (ms)                              |
| `compiles`  | Number of compile cycles required per coder              |
| `cooldown`  | Dongle cooldown after release (ms)                       |
| `scheduler` | Scheduling policy: `edf` or `fifo`                       |

### Examples

```bash
./codexion 4 10000 1000 500 500 3 200 edf
./codexion 4 10000 1000 500 500 3 200 fifo
./codexion 1 2000 200 100 100 99 0 edf
```

Example output:

```
0 1 has taken a dongle
1 1 has taken a dongle
1 1 is compiling
201 1 is debugging
401 1 is refactoring
...
800 2 burned out
```

Each line follows the format:

```
<timestamp_in_ms> <coder_id> <message>
```

Coder IDs are numbered from **1** to **n**.

Valid messages:

- `has taken a dongle`
- `is compiling`
- `is debugging`
- `is refactoring`
- `burned out`

### Clean

```bash
make clean    # remove object files
make fclean   # remove binary and object files
make re       # rebuild from scratch
```

### Project layout

```
Include/codexion.h   # types and function declarations
main.c               # entry point, setup, teardown
src/parser.c         # argument parsing and validation
src/threading.c      # thread and mutex initialization
src/processes.c      # coder loop and monitor thread
queue/queue.c        # min-heap priority queue
queue/scheduler.c    # dongle request/release and scheduling
queue/utils.c        # heap helpers and logging
queue/utils2.c       # time, cleanup, and shared helpers
```

## Blocking cases handled

### Deadlock prevention

Deadlock is prevented by breaking Coffman's circular-wait condition:

- Each dongle has its own mutex, condition variable, and wait heap.
- Coders do not grab dongles with a raw mutex race. They insert themselves into
  the dongle's wait heap and sleep on its condition variable until the scheduler
  allows them to take it.
- Acquisition order is asymmetric: the last coder requests left then right, while
  all other coders request right then left. This avoids the classic circular wait
  where every coder holds one dongle and waits for the other.

### Starvation prevention

- **EDF** always serves the coder with the earliest deadline from the min-heap root.
- **FIFO** serves requests in arrival order using a monotonic request counter.
- If two coders have the same deadline, the lower `thread_id` wins (tie-breaker).
- Waiters re-check the grant predicate in a `while` loop after every wakeup, so no
  thread can proceed unless it is actually allowed to take the dongle.

### Cooldown handling

When a dongle is released, `available_at` is set to:

```
current_time + dongle_cooldown
```

A coder may only take a dongle if:

- the dongle is free (`thread_id == -1`),
- they are first in the wait queue (heap root),
- and `current_time >= available_at`.

Because cooldown expiry does not send a signal by itself, waiters use
`pthread_cond_timedwait` with a short 1 ms tick. This wakes sleeping threads
periodically so they can re-check the predicate after cooldown ends.

### Burnout detection

A dedicated monitor thread checks each coder's elapsed time since
`last_compile_start`. If a coder exceeds `time_to_burnout`, the monitor logs
`burned out` and stops the simulation. The monitor polls every 1 ms to keep
burnout detection within the required 10 ms tolerance.

### Single-coder case

With one coder, `dongle_left` and `dongle_right` point to the same dongle. Since
compiling requires two different dongles, the coder cannot compile. `compile()`
returns immediately when both pointers are equal. The coder keeps debugging and
refactoring, `compile_start` stays at 0, and the monitor eventually detects
burnout based on time since simulation start.

### Simulation shutdown

When the simulation ends, the monitor:

1. sets `is_finished` on every coder under `active_lock`,
2. broadcasts every dongle's condition variable.

Coders waiting inside `request_dongle()` check `is_finished(tid)` in their wait
loop, remove themselves from the heap, and return cleanly so `pthread_join` does
not hang.

### Log serialization

All output goes through `print_log()`, which is protected by `log_lock`. This
prevents two threads from interleaving characters on the same line.

## Thread synchronization mechanisms

### Mutexes

| Mutex          | Protects                                              |
|----------------|-------------------------------------------------------|
| `dongle.lock`  | dongle holder, wait heap, cooldown timestamp, cond var |
| `active_lock`  | coder state: `compile_start`, `completed_compiles`, `is_dead`, `is_finished`, FIFO counter |
| `log_lock`     | serialized `printf` output                            |

### Condition variables

Each dongle has a `pthread_cond_t` used with its own mutex.

Typical flow:

1. `request_dongle()` locks the dongle, inserts the coder into the wait heap.
2. While the grant predicate is false, the coder waits with
   `pthread_cond_timedwait()`.
3. `release_dongles()` clears the holder, updates `available_at`, and broadcasts
   the dongle's condition variable.
4. Woken threads re-check the predicate in a `while` loop.

`pthread_cond_broadcast` is used on release and on simulation shutdown so every
waiting neighbor can re-check whether it is their turn.

### Custom min-heap priority queue

Each dongle owns a small min-heap (`thread_queue`) with capacity 2, because at most
two neighboring coders can request the same dongle.

- **EDF key:** `compile_start + burnout`
- **FIFO key:** monotonically increasing arrival counter

The heap root is always the next coder to be served for that dongle. Nodes are
ordered by `value` first, then by lower `tid` as a tie-breaker.

### Monitor thread communication

The monitor thread shares the `t_thread` array with coder threads. Shared fields are
accessed under `active_lock`. Coders read `is_finished` through `is_finished()`,
which locks and unlocks `active_lock` around the read.

### Race condition prevention

Examples of protected shared state:

- `compile_start` is written in `compile()` and read by the monitor and EDF logic
  under `active_lock`.
- `completed_compiles` is incremented by coders and read by the monitor under
  `active_lock`.
- `is_finished` is written by the monitor and read by coders through `is_finished()`.
- Dongle wait queues are only modified while holding the corresponding `dongle.lock`.

## Resources

### Documentation

- [pthread_mutex_init man page](https://man7.org/linux/man-pages/man3/pthread_mutex_init.3.html)
- [pthread_cond_wait man page](https://man7.org/linux/man-pages/man3/pthread_cond_wait.3.html)
- [pthread_cond_timedwait man page](https://man7.org/linux/man-pages/man3/pthread_cond_timedwait.3.html)
- [Binary heap (Wikipedia)](https://en.wikipedia.org/wiki/Binary_heap)
- [Earliest Deadline First scheduling](https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling)

### AI usage

AI was used as a learning and debugging assistant during development, not as a
code generator for the full solution.
