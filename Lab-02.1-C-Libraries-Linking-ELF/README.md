# Lab 2.1 - C libraries, linking and ELF

### procinfo.c

Prints the process ID, the parent ID and the current time. It uses `getpid()`, `getppid()`,
`time()` and `asctime()`, which all come from the C library (libc), so it is a good program for
looking at how things get linked.

![output of procinfo](Output/procinfo.png)

## Commands for this lab

```
gcc procinfo.c -o procinfo                  # dynamic (default)
gcc -static procinfo.c -o procinfo_static   # static
ls -lh procinfo procinfo_static             # compare the sizes
readelf -h procinfo                         # ELF header
readelf -l procinfo                         # program headers
readelf -d procinfo                         # dynamic section
ldd procinfo                                # shared libraries
ldd procinfo_static                         # not a dynamic executable
```

The readelf and ldd outputs are not added yet.
