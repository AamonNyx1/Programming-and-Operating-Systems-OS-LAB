# Lab 3.2 - Runtime memory map with GDB

### demo.c

Has an uninitialized global (`.bss`), a local variable (stack) and a `malloc`ed int (heap) and
prints the address of each.

![output of demo](Output/Demo.png)

## GDB part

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

The GDB output is not added yet.
