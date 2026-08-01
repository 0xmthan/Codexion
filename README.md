*This project has been created as part of the 42 curriculum by mtaheri.*

# Codexion 1.5

## Description

Codexion is a C simulation of coders sharing USB dongles to compile quantum
code, a variant of the dining philosophers problem. Each coder cycles through
compiling, debugging, and refactoring, and must get hold of two dongles (one
per hand) to compile before their `time_to_burnout` runs out.

Every coder runs in its own thread, and the dongles are the shared resource
they contend for. A separate monitor thread watches the simulation and ends it
either when a coder burns out or when every coder has compiled
`number_of_compiles_required` times.

## Instructions

```
make        # build the codexion binary
make clean  # remove object files
make fclean # remove object files and the binary
make re     # rebuild
```

Run it with eight mandatory arguments:

```
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

```
./codexion 5 800 200 200 100 3 0 fifo
./codexion 4 410 200 100 100 5 50 edf
```

Every numeric argument must be a non-negative integer that fits in an `int`,
and `number_of_coders` must be greater than zero. Anything else prints which
argument was rejected and exits.

### Arguments

| Argument                      | Description                                                                                                                                                                |
| ----------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `number_of_coders`            | The number of coders and also the number of dongles.                                                                                                                       |
| `time_to_burnout`             | (ms) If a coder did not start compiling within `time_to_burnout` milliseconds since the beginning of their last compile or the beginning of the simulation, they burn out. |
| `time_to_compile`             | (ms) The time it takes for a coder to compile. During that time, they must hold two dongles.                                                                               |
| `time_to_debug`               | (ms) The time a coder will spend debugging.                                                                                                                                |
| `time_to_refactor`            | (ms) The time a coder will spend refactoring. After completing the refactoring phase, the coder will immediately attempt to acquire dongles and start compiling again.     |
| `number_of_compiles_required` | If all coders have compiled at least this many times, the simulation stops. Otherwise, it stops when a coder burns out.                                                    |
| `dongle_cooldown`             | (ms) After being released, a dongle is unavailable until its cooldown has passed.                                                                                          |
| `scheduler`                   | The arbitration policy used by dongles to decide who gets them when multiple coders request them. The value must be exactly one of: `"fifo"` or `"edf"`.                   |

- `fifo` means First In, First Out: the dongle is granted to the coder whose request arrived first.
- `edf` means Earliest Deadline First with `deadline = last_compile_start + time_to_burnout`.

## Output

Each state change prints one line, with a timestamp in milliseconds since the
start of the simulation followed by the coder id:

```
./codexion 5 1000 200 200 200 10 400 fifo
0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
0 3 has taken a dongle
0 3 has taken a dongle
0 3 is compiling
200 3 is debugging
200 1 is debugging
400 3 is refactoring
400 1 is refactoring
600 2 has taken a dongle
600 2 has taken a dongle
600 2 is compiling
600 5 has taken a dongle
600 5 has taken a dongle
600 5 is compiling
800 2 is debugging
800 5 is debugging
1000 5 is refactoring
1000 2 is refactoring
1000 1 burned out
```

A coder prints `has taken a dongle` twice, once per dongle, since it only ever
acquires them as a pair. No line is printed after the burnout line.


## Blocking cases handled

- **Deadlock (Coffman's conditions):** a coder never holds one dongle while
  waiting for the other — `try_take_pair` takes both or neither, under both
  locks, which removes hold-and-wait. The mutexes themselves are always locked
  in a fixed asymmetric order (odd coder IDs go left-then-right, even IDs
  right-then-left), so the lock-order graph stays acyclic.
- **Starvation and circular wait:** each dongle keeps a priority queue of
  pending requests; `fifo` serves arrival order and `edf` the earliest burnout
  deadline first, so no coder is perpetually skipped. A coder registers on both
  of its dongles as a single atomic event, which places all pending requests in
  a strict total order. Without that, the queue heads could form a ring in which
  every coder is head of one of its dongles and none is head of both — a state
  no one can leave, since a blocked coder never releases its place in line.
- **Cooldown:** a dongle stores `available_at` on release and is only handed
  out again once the current time passes it.
- **Precise burnout detection:** a dedicated monitor thread polls every ~1ms
  and reports a burnout within the required 10ms window.
- **Log serialization:** a single `printf_mutex` wraps every state-change
  print so lines are never interleaved.

## Thread synchronization mechanisms

Synchronization is `pthread_mutex_t` only — no `pthread_cond_t`, no custom
event. Every wait is a polling loop (`usleep(200)` while queued for dongles,
`500` inside `ft_wait`, `1000` in the monitor) that re-checks the burnout flag
on each pass, so no thread can sleep past the end of the simulation.

| Mutex                | Count      | Protects                                          |
| -------------------- | ---------- | ------------------------------------------------- |
| `printf_mutex`       | 1          | all logging                                       |
| `have_burnout_mutex` | 1          | the `have_burnout` stop flag                      |
| `compile_mutex`      | per coder  | `last_compile`, `compile_count`                   |
| `lock`               | per dongle | `held`, `available_at`, request queue, `next_seq` |

**Race on the dongles.** `try_take_pair` holds both dongle locks while it reads
`held`, the queue head and `available_at` *and* sets `held = 1` — check and
claim are one critical section, so two coders can never both take the same free
dongle. `usb_register_pair` locks both the same way, publishing a coder's two
queue entries together.

**Coder ↔ monitor.** A coder writes `last_compile` and `compile_count` under its
own `compile_mutex`; the monitor reads them under that same mutex, so it never
sees a half-updated compile. The monitor sets `have_burnout` under
`have_burnout_mutex`; coders read it only through `burnout_check`, at every
phase boundary and inside every wait.

**Nothing after `burned out`.** `print_coder_action` re-checks the flag *while
holding* `printf_mutex`, and the monitor prints the burnout line while still
holding that coder's `compile_mutex` — a coder either printed before the flag
was set, or sees it and prints nothing.

## Resources

- [DINING-PHILOSOPHERS PROBLEM: SIMPLIFIED - Youtube](https://www.youtube.com/watch?v=VSkvwzqo-Pk)
- [pthread @ k1m07s01 w/ ysumeral](https://github.com/0xmthan/griffonnage/blob/main/pthread.c)
- man clock_gettime
- man pthread_mutex_init, man pthread_mutex_lock
- man pthread_cond_init, man pthread_cond_wait — read while evaluating a
  condition-variable design; not used in the final implementation
- [pthread_cond w/ claude](https://github.com/0xmthan/griffonnage/blob/main/pthread_cond.c)
- [C Program to Implement Priority Queue - geeksforgeeks](https://www.geeksforgeeks.org/c/c-program-to-implement-priority-queue/)
- [codexion visualizer by sservant](https://codexion-visualizer.sacha-dev.me/)

**AI usage:** Claude was used to discuss `pthread_cond_t` semantics (see link
above) and to review the priority-queue implementation and this README; the
concurrency design and code were written and debugged manually.
