# Lab 3.1 - Text and data segments

### demo2.c

Has an initialized global variable (`.data`), a string literal (`.rodata`) and a function (`.text`)
and prints the address of each of them.

![output of demo2](Output/Demo2.png)

The function has the lowest address, then the string, then the global variable, so the code sits
below the data.

## GDB

```
gcc -g demo2.c -o demo2
gdb ./demo2
(gdb) break 22
(gdb) run
```

```
Breakpoint 1 at 0x11d1: file .../Lab-03.1-Text-and-Data-Segments/code/demo2.c, line 23.
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, main () at .../demo2.c:23
23	    printf("Ready for Text/Data segment inspection!\n");
```

The breakpoint was set on line 22 but GDB says line 23. Line 22 is only a comment with no code, so
GDB moves the breakpoint to the next line that has code.

### Section map (`info files`)

Only the program's own sections are shown here, the library ones are left out.

```
Symbols from "/tmp/labbin/demo2".
Native process:
	Using the running image of child process 526.
	While running this, GDB does not access memory from...
Local exec file:
	`/tmp/labbin/demo2', file type elf64-x86-64.
	Entry point: 0x555555555060
	0x0000555555554350 - 0x0000555555554374 is .note.gnu.build-id
	0x0000555555554374 - 0x0000555555554390 is .interp
	0x0000555555554390 - 0x00005555555543b4 is .gnu.hash
	0x00005555555543b8 - 0x0000555555554478 is .dynsym
	0x0000555555554478 - 0x000055555555450c is .dynstr
	0x000055555555450c - 0x000055555555451c is .gnu.version
	0x0000555555554520 - 0x0000555555554550 is .gnu.version_r
	0x0000555555554550 - 0x0000555555554628 is .rela.dyn
	0x0000555555554628 - 0x0000555555554658 is .rela.plt
	0x0000555555555000 - 0x0000555555555017 is .init
	0x0000555555555020 - 0x0000555555555050 is .plt
	0x0000555555555050 - 0x0000555555555058 is .plt.got
	0x0000555555555060 - 0x00005555555551e7 is .text
	0x00005555555551e8 - 0x00005555555551f1 is .fini
	0x0000555555556000 - 0x00005555555560e8 is .rodata
	0x00005555555560e8 - 0x000055555555611c is .eh_frame_hdr
	0x0000555555556120 - 0x00005555555561ec is .eh_frame
	0x00005555555561f0 - 0x0000555555556210 is .note.gnu.property
	0x0000555555556210 - 0x0000555555556230 is .note.ABI-tag
	0x0000555555557dd0 - 0x0000555555557dd8 is .init_array
	0x0000555555557dd8 - 0x0000555555557de0 is .fini_array
	0x0000555555557de0 - 0x0000555555557fc0 is .dynamic
	0x0000555555557fc0 - 0x0000555555557fe8 is .got
	0x0000555555557fe8 - 0x0000555555558010 is .got.plt
	0x0000555555558010 - 0x0000555555558030 is .data
	0x0000555555558030 - 0x0000555555558038 is .bss
```

### Data and string (`print`, `x`)

```
(gdb) print &data_global_var
$1 = (int *) 0x555555558020 <data_global_var>
(gdb) x/wx &data_global_var
0x555555558020 <data_global_var>:	0x12345678
(gdb) x/4xb &data_global_var
0x555555558020 <data_global_var>:	0x78	0x56	0x34	0x12
(gdb) print text_string_literal
$2 = 0x555555556008 " Text_Segment_Verification"
(gdb) x/s text_string_literal
0x555555556008:	" Text_Segment_Verification"
(gdb) print &text_string_literal
$3 = (const char **) 0x555555558028 <text_string_literal>
```

## Address table

| Section | Start | End |
|---|---|---|
| .text | 0x555555555060 | 0x5555555551e7 |
| .rodata | 0x555555556000 | 0x5555555560e8 |
| .data | 0x555555558010 | 0x555555558030 |

## Questions

**Task B**

1. **Which hardware architecture is this?** The library path in the trace is `/usr/lib/x86_64-linux-gnu/...`, so it is a 64-bit x86 (x86-64) machine.
2. **Address of the initialized global variable?** `0x555555558020` in GDB (`&data_global_var`).
3. **Data vs text code, which is lower?** The text code is lower. In the plain run the function is at `0x559167d5f149` and the global variable is at `0x559167d62020`.
4. **Why line 23 and not 22?** Line 22 is a comment, so GDB puts the breakpoint on the next line with real code, which is line 23.

**Task C**

1. **What does `elf64-x86-64` tell us?** It is a 64-bit file (addresses are 8 bytes) for an x86-64 CPU. x86 is always little endian, so bytes are stored lowest byte first.
2. **Does `check_execution` fit in `.text`?** Yes. `.text` is `0x555555555060 - 0x5555555551e7`. The function was not printed in the GDB run, so I used its offset from the plain run (`0x...5f149` minus the base `0x...5e000` is `0x1149`), which makes it `0x555555555149` in GDB, inside the range.
3. **Does the string fit in `.rodata`?** Yes. `.rodata` is `0x555555556000 - 0x5555555560e8` and the string is at `0x555555556008`.
4. **Does the global variable fit in `.data`?** Yes. `.data` is `0x555555558010 - 0x555555558030` and the variable is at `0x555555558020`.
5. **Which is lower, `.data` or `.bss`?** `.data` is lower (`0x...8010`), and `.bss` comes right after it (`0x555555558030 - 0x555555558038`).

**Task D**

1. **What does the `x` output show?** The variable holds `0x12345678`, but in memory the bytes are `78 56 34 12`. The pointer `text_string_literal` itself is at `0x555555558028` in `.data`, while the text it points to is in `.rodata` at `0x555555556008`.

**Deliverable: hex order.** The source has `0x12345678` (most significant byte first), but memory shows `0x78 0x56 0x34 0x12` from the lowest address up.

**Post-lab**

1. **Little endian or big endian?** Little endian. The lowest address holds `0x78`, the least significant byte of `0x12345678`, and the highest holds `0x12`.
2. **Why keep `.text` and `.rodata` apart if both are read-only?** The OS sets permissions per memory page. Code pages are readable and executable (`r-x`), but constants are only readable (`r--`), so data can never be run as code. Keeping them apart also helps the CPU, which caches instructions (I-cache) and data separately. Lab 3.2 shows this with an `r-xp` page followed by an `r--p` page.
