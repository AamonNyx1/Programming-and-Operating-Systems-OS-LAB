# Lab 3.1 - Text and data segments

### demo2.c

Has an initialized global variable (`.data`), a string literal (`.rodata`) and a function (`.text`)
and prints the address of each of them.

![output of demo2](Output/Demo2.png)

## GDB part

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

The GDB output is not added yet.
