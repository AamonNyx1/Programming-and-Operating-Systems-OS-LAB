# Lab 3.2 - Runtime memory map with GDB

### demo.c

Has an uninitialized global (`.bss`), a local variable (stack) and a `malloc`ed int (heap) and
prints the address of each.

![output of demo](Output/Demo.png)

## GDB

```
gcc -g demo.c -o demo
gdb ./demo
(gdb) break 23
(gdb) run
```

```
Breakpoint 1 at 0x1204: file .../Lab-03.2-Runtime-Memory-Map-GDB/code/demo.c, line 24.

Breakpoint 1, main () at .../demo.c:24
24	    printf("Ready for GDB inspection!\n");
```

Line 23 is a comment, so GDB moved the breakpoint to line 24.

### Section map (`info files`)

Only the program's own sections are shown here, the library ones are left out.

```
Symbols from "/tmp/labbin/demo".
Native process:
	Using the running image of child process 548.
	While running this, GDB does not access memory from...
Local exec file:
	`/tmp/labbin/demo', file type elf64-x86-64.
	Entry point: 0x555555555080
	0x0000555555554350 - 0x0000555555554374 is .note.gnu.build-id
	0x0000555555554374 - 0x0000555555554390 is .interp
	0x0000555555554390 - 0x00005555555543b4 is .gnu.hash
	0x00005555555543b8 - 0x00005555555544a8 is .dynsym
	0x00005555555544a8 - 0x0000555555554548 is .dynstr
	0x0000555555554548 - 0x000055555555455c is .gnu.version
	0x0000555555554560 - 0x0000555555554590 is .gnu.version_r
	0x0000555555554590 - 0x0000555555554650 is .rela.dyn
	0x0000555555554650 - 0x00005555555546b0 is .rela.plt
	0x0000555555555000 - 0x0000555555555017 is .init
	0x0000555555555020 - 0x0000555555555070 is .plt
	0x0000555555555070 - 0x0000555555555078 is .plt.got
	0x0000555555555080 - 0x0000555555555226 is .text
	0x0000555555555228 - 0x0000555555555231 is .fini
	0x0000555555556000 - 0x0000555555556062 is .rodata
	0x0000555555556064 - 0x0000555555556090 is .eh_frame_hdr
	0x0000555555556090 - 0x000055555555613c is .eh_frame
	0x0000555555556140 - 0x0000555555556160 is .note.gnu.property
	0x0000555555556160 - 0x0000555555556180 is .note.ABI-tag
	0x0000555555557dd0 - 0x0000555555557dd8 is .init_array
	0x0000555555557dd8 - 0x0000555555557de0 is .fini_array
	0x0000555555557de0 - 0x0000555555557fc0 is .dynamic
	0x0000555555557fc0 - 0x0000555555557fe8 is .got
	0x0000555555557fe8 - 0x0000555555558020 is .got.plt
	0x0000555555558020 - 0x0000555555558030 is .data
	0x0000555555558030 - 0x0000555555558038 is .bss
```

### The .bss variable

```
(gdb) print &bss_global_var
$1 = (int *) 0x555555558034 <bss_global_var>
```

`0x555555558034` is inside `.bss` (`0x555555558030 - 0x555555558038`).

### Mappings (`info proc mappings`)

Program rows, the heap and the stack (the library rows in between are left out):

```
Start Addr         End Addr           Size               Offset             Perms File
0x0000555555554000 0x0000555555555000 0x1000             0x0                r--p  /tmp/labbin/demo
0x0000555555555000 0x0000555555556000 0x1000             0x1000             r-xp  /tmp/labbin/demo
0x0000555555556000 0x0000555555557000 0x1000             0x2000             r--p  /tmp/labbin/demo
0x0000555555557000 0x0000555555558000 0x1000             0x2000             r--p  /tmp/labbin/demo
0x0000555555558000 0x0000555555559000 0x1000             0x3000             rw-p  /tmp/labbin/demo
0x0000555555559000 0x000055555557a000 0x21000            0x0                rw-p  [heap]
...
0x00007ffffffdd000 0x00007ffffffff000 0x22000            0x0                rw-p  [stack]
```

### Stack and heap values

```
(gdb) print stack_local_var
$2 = 42
(gdb) print &stack_local_var
$3 = (int *) 0x7fffffffdb44
(gdb) x/4wx $sp
0x7fffffffdb40:	0x00000000	0x0000002a	0x55559010	0x00005555
(gdb) print heap_ptr
$4 = (int *) 0x555555559010
(gdb) x/1wd heap_ptr
0x555555559010:	99
```

- `0x2a` in the stack dump is 42, the value of `stack_local_var` (at `0x7fffffffdb44`, which is `$sp + 4`).
- The last two words, `0x55559010 0x00005555`, are the pointer `heap_ptr` stored as 8 bytes: `0x0000555555559010`.
- `heap_ptr` points into the `[heap]` range, and `x/1wd` shows the 99 stored there.

## Readelf

```
readelf -l demo
```

The writable `LOAD` segment has `FileSiz 0x260` but `MemSiz 0x268`. The extra 8 bytes are the
`.bss`, which takes no space in the file but gets memory when the program loads.

## Address table

| Region | Start | End |
|---|---|---|
| .bss | 0x555555558030 | 0x555555558038 |
| [heap] | 0x0000555555559000 | 0x000055555557a000 |
| [stack] | 0x00007ffffffdd000 | 0x00007ffffffff000 |

## Questions

**Explain `x/1wd`.** `1` is how many units to show (one), `w` is the unit size (a word, 4 bytes) and `d` shows it as a decimal number. So it reads one 4-byte word and prints it in decimal.

**Post-lab**

1. **Prove the stack and heap move toward each other.** The heap starts low (`0x555555559000`) and grows upward, so its end (`0x55555557a000`) goes up as more is allocated. The stack starts high (`0x7ffffffff000`) and grows downward, so its start (`0x7ffffffdd000`) goes down. The gap between them is `0x7ffffffdd000 - 0x55555557a000 = 0x2aaaaaa63000`, and it gets smaller whenever either one grows.
2. **Same addresses in two terminals?** No, they would normally be different. The OS randomizes the layout on every run (ASLR), and each process has its own virtual address space, so one program cannot see another's memory. The same virtual address in two processes can even map to different physical memory. In this lab the plain run gave `0x563c2aa9d034` for BSS, while GDB showed `0x555555558034`, because GDB turns the randomization off.
