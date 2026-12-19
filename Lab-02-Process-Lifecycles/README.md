# Lab 2 - Process lifecycles

Five small programs that show a process from the OS point of view: its PID, its parent, the exit
code it gives back, and standard input/output.

Compile each one like `gcc task1_alive.c -o task1_alive`.

### task1_alive.c

Prints a message, sleeps for 30 seconds (a loop of 30 x `sleep(1)`), then prints another message.

![output of task1_alive](Output/Task1_alive.png)

While it is running in the background (`./task1_alive &`), `ps` can find it from another command:

```
$ ./task1_alive & sleep 1; ps aux | grep task1_alive | grep -v grep
kali         426  0.0  0.0   2572  1280 pts/0    S+   14:04   0:00 ./task1_alive
```

### task2_identity.c

Prints its own PID and its parent PID using `getpid()` and `getppid()`, then sleeps for 20 seconds.

![output of task2_identity](Output/Task2_identity.png)

Checking the same PID with `ps` (the parent is the shell that started it):

```
$ ./task2_identity & sleep 1; ps -p $! -o pid,ppid,cmd
    PID    PPID CMD
    437     435 ./task2_identity
```

### task3_exit.c

Asks for a number. A positive number returns 0 (success), anything else returns 1 (failure).
The shell keeps that value in `$?`, so `echo $?` shows it.

![output of task3_exit](Output/Task3_exit.png)

```
$ echo 5 | ./task3_exit; echo "exit code: $?"
Enter a number (positive for success, negative for fail): Success
exit code: 0

$ echo -5 | ./task3_exit; echo "exit code: $?"
Enter a number (positive for success, negative for fail): Failure
exit code: 1
```

### task4_input.c

Reads a name with `scanf` and prints a greeting.

![output of task4_input](Output/Task4_input.png)

### task5_control.c

Prints its PID and asks if it should continue. Typing 1 waits 5 seconds and exits with 0, anything
else exits right away with 1.

![output of task5_control](Output/Task5_control.png)

```
$ echo 1 | ./task5_control; echo "exit code: $?"
Current PID: 463
Do you want to continue? (1 for Yes, 0 for No): Continuing...
exit code: 0

$ echo 0 | ./task5_control; echo "exit code: $?"
Current PID: 471
Do you want to continue? (1 for Yes, 0 for No): Exiting...
exit code: 1
```

The input in these checks is piped in with `echo`, so it doesn't show up on the prompt line.
