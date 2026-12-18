# Lab 6: Process Creation with fork() and wait()

Lab sheet file name: `OS_6_lab`.

## Program (`code/`)

`os6.c` forks three child processes. Each child calculates one sum and exits, and the
parent calls `wait(NULL)` three times before printing its final message.

```
gcc os6.c -o os6
./os6
```

Expected output: see `output/os6.png`. The order of the three child lines can change
between runs because the OS scheduler decides which child runs first.

## Note on output buffering

In a terminal the first line prints once. If the output is redirected to a file or pipe
(`./os6 > out.txt`), the first line can appear several times, because the buffered text
is copied into every child by `fork()`. Adding `fflush(stdout);` before the first
`fork()` avoids this.
