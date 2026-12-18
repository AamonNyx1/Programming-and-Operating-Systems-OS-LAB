# Lab 2.1: C Libraries, Linking and ELF Structure

Lab sheet title: "Lab 2: C Libraries, Linking, and ELF Executable Structure" (file name `Lab_2_1`).

## Program (`code/`)

`procinfo.c` prints the process ID, parent process ID and current time using library
functions from `stdio.h`, `unistd.h` and `time.h`.

## Commands used in this lab

```
gcc procinfo.c -o procinfo                  # dynamic linking (default)
gcc -static procinfo.c -o procinfo_static   # static linking
ls -lh procinfo procinfo_static             # compare file sizes
readelf -h procinfo                         # ELF header
readelf -l procinfo                         # program headers
readelf -d procinfo                         # dynamic section (NEEDED libraries)
ldd procinfo                                # where the shared libraries are found
ldd procinfo_static                         # "not a dynamic executable"
```

## Status

Code is taken from the lab sheet. Output screenshots are still to be added.
