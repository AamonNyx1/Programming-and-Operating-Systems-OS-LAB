# Lab 2: Process Lifecycles and OS Interaction

Lab sheet title: "Lab 3: Investigating Process Lifecycles and OS Interaction" (file name `Lab_2`).

## Programs (`code/`)

| File | What it shows |
|---|---|
| `task1_alive.c` | A process that runs for 30 seconds, started in the background with `&` |
| `task2_identity.c` | Getting the PID and parent PID with `getpid()` and `getppid()` |
| `task3_exit.c` | Exit codes: `0` for success, `1` for failure, checked with `echo $?` |
| `task4_input.c` | Standard input and output (`scanf` and `printf`) |
| `task5_control.c` | Conditional execution and exit codes |

## How to run

```
gcc task1_alive.c -o task1
./task1 &
ps aux | grep task1
```

The other tasks are compiled the same way (`task2`, `task3`, and so on).

## Status

Code is taken from the lab sheet. Output screenshots are still to be added.
