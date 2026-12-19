# Lab 2.1 - C libraries, linking and ELF

### procinfo.c

Prints the process ID, the parent ID and the current time. It uses `getpid()`, `getppid()`,
`time()` and `asctime()`, which all come from the C library (libc), so it is a good program for
looking at how things get linked.

![output of procinfo](Output/procinfo.png)

## Static vs dynamic

```
gcc procinfo.c -o procinfo                  # dynamic (default)
gcc -static procinfo.c -o procinfo_static   # static
```

```
$ ls -lh procinfo procinfo_static
-rwxr-xr-x 1 kali kali  16K Dec 19 14:04 procinfo
-rwxr-xr-x 1 kali kali 893K Dec 19 14:04 procinfo_static
```

The static one is about 56 times bigger because the libc code is copied inside it.

## ELF header (`readelf -h procinfo`)

```
ELF Header:
  Magic:   7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00
  Class:                             ELF64
  Data:                              2's complement, little endian
  Version:                           1 (current)
  OS/ABI:                            UNIX - System V
  ABI Version:                       0
  Type:                              DYN (Position-Independent Executable file)
  Machine:                           Advanced Micro Devices X86-64
  Version:                           0x1
  Entry point address:               0x10b0
  Start of program headers:          64 (bytes into file)
  Start of section headers:          14264 (bytes into file)
  Flags:                             0x0
  Size of this header:               64 (bytes)
  Size of program headers:           56 (bytes)
  Number of program headers:         14
  Size of section headers:           64 (bytes)
  Number of section headers:         31
  Section header string table index: 30
```

- The magic bytes `7f 45 4c 46` spell `.ELF`, so it is a valid ELF file.
- ELF64 means 64-bit, little endian, built for x86-64.
- The type is DYN because it is a position-independent executable (PIE).

## Program headers (`readelf -l procinfo`)

```
Program Headers:
  Type           Offset             VirtAddr           PhysAddr
                 FileSiz            MemSiz              Flags  Align
  PHDR           0x0000000000000040 0x0000000000000040 0x0000000000000040
                 0x0000000000000310 0x0000000000000310  R      0x8
  INTERP         0x0000000000000374 0x0000000000000374 0x0000000000000374
                 0x000000000000001c 0x000000000000001c  R      0x1
      [Requesting program interpreter: /lib64/ld-linux-x86-64.so.2]
  LOAD           0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x0000000000000758 0x0000000000000758  R      0x1000
  LOAD           0x0000000000001000 0x0000000000001000 0x0000000000001000
                 0x0000000000000255 0x0000000000000255  R E    0x1000
  LOAD           0x0000000000002000 0x0000000000002000 0x0000000000002000
                 0x00000000000001a8 0x00000000000001a8  R      0x1000
  LOAD           0x0000000000002dd0 0x0000000000003dd0 0x0000000000003dd0
                 0x0000000000000278 0x0000000000000280  RW     0x1000
  DYNAMIC        0x0000000000002de0 0x0000000000003de0 0x0000000000003de0
                 0x00000000000001e0 0x00000000000001e0  RW     0x8
  GNU_STACK      0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x0000000000000000 0x0000000000000000  RW     0x10
```

(Shortened, the NOTE, GNU_PROPERTY, GNU_EH_FRAME and GNU_RELRO lines are left out.)

- `INTERP` is the dynamic linker the kernel loads first: `/lib64/ld-linux-x86-64.so.2`.
- The `LOAD` segments: `R E` is the code (`.text`), the `R` ones are read-only data (`.rodata`), and `RW` is the data and BSS.
- `GNU_STACK` is `RW`, so the stack is readable and writable but not executable. That is the safe setting.

## Dynamic section (`readelf -d procinfo`)

```
Dynamic section at offset 0x2de0 contains 26 entries:
  Tag        Type                         Name/Value
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
 0x000000000000000c (INIT)               0x1000
 0x000000000000000d (FINI)               0x124c
 ...
```

The only `NEEDED` library is `libc.so.6`.

## ldd

```
$ ldd procinfo
        linux-vdso.so.1 (0x00007ffe0edf6000)
        libc.so.6 => /usr/lib/x86_64-linux-gnu/libc.so.6 (0x00007482a7a74000)
        /lib64/ld-linux-x86-64.so.2 (0x00007482a7c7e000)

$ ldd procinfo_static
        not a dynamic executable
```

`ldd` shows where libc is found on disk. The static one has no shared libraries, so it says
"not a dynamic executable".

## Knowledge check

**1. What is the difference between a C header file and a shared library?**
A header file (`.h`, in `/usr/include`) only declares functions and has no machine code. A shared
library (`.so`, in `/lib`) has the real compiled code and is loaded when the program runs.

**2. What is static and dynamic linking?**
Static linking copies the library code into the executable when it is compiled (big file, needs
nothing else). Dynamic linking only keeps a reference and loads the `.so` file when the program runs
(small file, shares the library).

**3. What is the ELF header? Commands to check headers?**
It is the first part of an ELF file and says what kind of file it is: 64-bit or 32-bit, byte order,
CPU type and where the program starts. `readelf -h <file>` shows it, `readelf -l <file>` shows the
program headers and `readelf -d <file>` shows the dynamic section.

**5. Documentation pushed to GitHub?**
Yes, this repo has the code, the screenshots and a README for each lab.
