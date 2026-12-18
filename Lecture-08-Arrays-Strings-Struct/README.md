# Lecture 8: Arrays, Strings and Pointers in C

## Programs (`code/`)

| File | What it shows |
|---|---|
| `array.c` | 1D array, reading elements by index |
| `1darray.c` | Write and read operations on an array |
| `address.c` | Array name as a pointer, `arr[i]` and `*(arr+i)` |
| `2darray.c` | 2D array (rows and columns) |
| `string.c` | A string as a char array with `\0` |
| `stringcon.c` | Array of strings (2D char array) |

Output screenshots are in `output/` and have the same names as the programs.

The struct programs from this lecture are in
[Lab-07-Structs-and-PCB](../Lab-07-Structs-and-PCB).

## Known issue in `address.c`

The line `printf("*arr = %d\n", arr);` passes the address `arr` to `%d`, so it prints a
meaningless number (for example `1070603488`). It should be `*arr`. There is also no `\n`
at the end of the `arr[0]` line. Corrected lines:

```c
printf("arr[0] = %d\n", arr[0]);
printf("*arr = %d\n", *arr);
```

The code in this folder is kept exactly as it was run, so it matches the screenshot.
