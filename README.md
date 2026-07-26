*This project has been created as part of the 42 curriculum by mtaheri.*

# Codexion 1.5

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
| `dongle_cooldown` | (ms) fter being released, a dongle is unavailable until its cooldown has passed. |
| `scheduler`       | he arbitration policy used by dongles to decide who gets them when multiple coders request them. The value must be exactly one of: `"fifo"` or `"edf"`. |

- `fifo` means First In, First Out: the dongle is granted to the coder whose request arrived first.
- `edf` means Earliest Deadline First with `deadline = last_compile_start + time_to_burnout`.

### Resources

- [DINING-PHILOSOPHERS PROBLEM: SIMPLIFIED - Youtube](https://www.youtube.com/watch?v=VSkvwzqo-Pk)
- [pthread @ k1m07s01 w/ ysumeral](https://github.com/0xmthan/griffonnage/blob/main/pthread.c)
- man clock_gettime
- man pthread_cond_init, man pthread_cond_wait
- [pthread_cond w/ claude](https://github.com/0xmthan/griffonnage/blob/main/pthread_cond.c)
- [C Program to Implement Priority Queue - geeksforgeeks](https://www.geeksforgeeks.org/c/c-program-to-implement-priority-queue/)
