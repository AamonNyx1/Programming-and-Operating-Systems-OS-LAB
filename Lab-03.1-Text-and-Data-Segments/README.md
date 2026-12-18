# Lab 3.1: Text and Initialized Data Segments (GDB)

Lab sheet file name: `OS_3_1_Lab`.

## Program (`code/`)

`demo2.c` has one initialized global variable (`.data`), one string literal (`.rodata`)
and one function (`.text`), and prints the address of each.

## Commands used in this lab

```
gcc -g demo2.c -o demo2
gdb ./demo2
(gdb) break 22
(gdb) run
(gdb) info files
(gdb) print &data_global_var
(gdb) x/wx &data_global_var
(gdb) print text_string_literal
(gdb) x/s text_string_literal
(gdb) print &text_string_literal
(gdb) continue
(gdb) quit
```

## Status

Code is taken from the lab sheet. Output screenshots are still to be added.
