*This project has been created as part of the 42 curriculum by mtaheri.*

# Codexion 1.5

## Description

Codexion is a C simulation of coders sharing USB dongles to compile quantum
code, a variant of the dining philosophers problem. Each coder cycles through
compiling, debugging, and refactoring, and must get hold of two dongles (one
per hand) to compile before their `time_to_burnout` runs out.

## Instructions

```
make        # build the codexion binary
make clean  # remove object files
make fclean # remove object files and the binary
make re     # rebuild
```

## Usage

```
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All arguments are mandatory.

## Arguments

| Argument           | Description |
|---                 |---|
| `number_of_coders` | The number of coders and also the number of dongles. |
| `time_to_burnout`  | (ms) If a coder did not start compiling within `time_to_burnout` milliseconds since the beginning of their last compile or the beginning of the simulation, they burn out. |
| `time_to_compile`  | (ms) The time it takes for a coder to compile. During that time, they must hold two dongles. |
| `time_to_debug`    | (ms) The time a coder will spend debugging. |
| `time_to_refactor` | (ms) The time a coder will spend refactoring. After completing the refactoring phase, the coder will immediately attempt to acquire dongles and start compiling again. |
| `number_of_compiles_required` | If all coders have compiled at least this many times, the simulation stops. Otherwise, it stops when a coder burns out. |
| `dongle_cooldown` | (ms) After being released, a dongle is unavailable until its cooldown has passed. |
| `scheduler`       | The arbitration policy used by dongles to decide who gets them when multiple coders request them. The value must be exactly one of: `"fifo"` or `"edf"`. |

- `fifo` means First In, First Out: the dongle is granted to the coder whose request arrived first.
- `edf` means Earliest Deadline First with `deadline = last_compile_start + time_to_burnout`.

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

- `printf_mutex` serializes all logging.
- `compile_mutex` (per coder) protects `last_compile`/`compile_count`, shared
  between the coder's own thread and the monitor thread.
- `have_burnout_mutex` guards the shared stop flag checked by every coder and
  the monitor.
- `lock` (per dongle) protects the dongle's `held` flag, its `available_at`
  cooldown, and its request queue. A coder registers on both of its dongles in
  one atomic step (both locks held), then retries every 200µs until it is the
  head of both queues, neither dongle is held, and both cooldowns have elapsed.
- Example: two coders requesting the same dongle both push a request under the
  dongle's `lock`; only the queue's head is ever allowed to take the dongle,
  which prevents both from acquiring it at once.

### Resources

- [DINING-PHILOSOPHERS PROBLEM: SIMPLIFIED - Youtube](https://www.youtube.com/watch?v=VSkvwzqo-Pk)
- [pthread @ k1m07s01 w/ ysumeral](https://github.com/0xmthan/griffonnage/blob/main/pthread.c)
- man clock_gettime
- man pthread_cond_init, man pthread_cond_wait
- [pthread_cond w/ claude](https://github.com/0xmthan/griffonnage/blob/main/pthread_cond.c)
- [C Program to Implement Priority Queue - geeksforgeeks](https://www.geeksforgeeks.org/c/c-program-to-implement-priority-queue/)

**AI usage:** Claude was used to discuss `pthread_cond_t` semantics (see link
above) and to review the priority-queue implementation and this README; the
concurrency design and code were written and debugged manually.
