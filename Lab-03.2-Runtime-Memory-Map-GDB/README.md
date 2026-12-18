# Lab 3.2: Runtime Memory Map with GDB (BSS, Heap, Stack)

Lab sheet file name: `OS_3_2_Lab`.

## Program (`code/`)

`demo.c` has one uninitialized global variable (`.bss`), one local variable (Stack) and
one `malloc` allocation (Heap), and prints the address of each.

## Commands used in this lab

```
gcc -g demo.c -o demo
gdb ./demo
(gdb) break 23
(gdb) run
(gdb) info files
(gdb) print &bss_global_var
(gdb) info proc mappings
(gdb) print stack_local_var
(gdb) print &stack_local_var
(gdb) x/4wx $sp
(gdb) print heap_ptr
(gdb) x/1wd heap_ptr
(gdb) continue
(gdb) quit

readelf -l demo
```

## Status

Code is taken from the lab sheet. Output screenshots are still to be added.
