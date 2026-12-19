# Lab 2 - Process lifecycles

Five small programs that show a process from the OS point of view: its PID, its parent, the exit
code it gives back, and standard input/output.

Compile each one like `gcc task1_alive.c -o task1`.

### task1_alive.c

Prints a message, sleeps for 30 seconds (a loop of 30 x `sleep(1)`), then prints another message.
It is meant to be run in the background with `./task1 &` and checked from a second terminal with
`ps aux | grep task1`.

![output of task1_alive](Output/Task1_alive.png)

### task2_identity.c

Prints its own PID and its parent PID using `getpid()` and `getppid()`, then sleeps for 20 seconds
so it can be checked with `ps -p <pid> -o pid,ppid,cmd`. The parent is the shell.

![output of task2_identity](Output/Task2_identity.png)

### task3_exit.c

Asks for a number. A positive number returns 0 (success), anything else returns 1 (failure).
The shell keeps that value in `$?`, so `echo $?` shows it.

![output of task3_exit](Output/Task3_exit.png)

### task4_input.c

Reads a name with `scanf` and prints a greeting.

![output of task4_input](Output/Task4_input.png)

### task5_control.c

Prints its PID and asks if it should continue. Typing 1 waits 5 seconds and exits with 0, anything
else exits right away with 1.

![output of task5_control](Output/Task5_control.png)
