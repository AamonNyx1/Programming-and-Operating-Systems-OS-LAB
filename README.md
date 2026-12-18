# OS Lab (ST5039CMD)

This repo has the code and output from my Programming and Operating Systems course (ST5039CMD).
It is split into folders by lab number, and each folder has a README that shows every program
with its output under it. The `.c` files are in each `code/` folder and the screenshots are in
each `output/` folder. Everything was done in a Kali Linux terminal using `gcc`, `gdb`, `readelf` and `ldd`.

## What is in here

- [Lab-02-Process-Lifecycles](Lab-02-Process-Lifecycles/)
- [Lab-02.1-C-Libraries-Linking-ELF](Lab-02.1-C-Libraries-Linking-ELF/)
- [Lab-03-Data-Types-and-Memory](Lab-03-Data-Types-and-Memory/)
- [Lab-03.1-Text-and-Data-Segments](Lab-03.1-Text-and-Data-Segments/)
- [Lab-03.2-Runtime-Memory-Map-GDB](Lab-03.2-Runtime-Memory-Map-GDB/)
- [Lab-05-C-Function-Types](Lab-05-C-Function-Types/)
- [Lab-06-Process-Creation-fork](Lab-06-Process-Creation-fork/)
- [Lab-07-Structs-and-PCB](Lab-07-Structs-and-PCB/)
- [Lecture-08-Arrays-Strings-Struct](Lecture-08-Arrays-Strings-Struct/)

The lab numbers come from the file names of the lab sheets. The titles inside some of the PDFs
use different numbers, so the folder names also have the topic in them.

## Summary of each lab

**Lab 2 - Process lifecycles.** Five small programs that look at a process from the OS side.
One runs for 30 seconds so it can be found with `ps`, one prints its own PID and its parent's
PID, two use exit codes (0 for success, 1 for failure, checked with `echo $?`), and one reads
input with `scanf`. The main idea is that every program is a process that the kernel keeps track of.

**Lab 2.1 - C libraries, linking and ELF.** This one is about where `printf`, `getpid` and the
others actually come from. The header files in `/usr/include` only declare the functions, and the
real code is in the libc libraries. Static linking copies that code into the executable (big
file, no dependencies), and dynamic linking loads it at run time (small file, needs the `.so`
files). The ELF header, program headers and dynamic section are checked with `readelf -h`, `-l`
and `-d`, and `ldd` shows which libraries get loaded.

**Lab 3 - Data types and memory.** Prints the size of each data type with `sizeof`
(char 1, int 4, long 8 and pointer 8 on a 64-bit system) and prints the addresses of variables
to see the memory segments: data, BSS, heap and stack. Stack addresses start with `0x7ff...` and
the heap and data ones start with `0x55...`. The pointer variable sits on the stack while what
it points to sits on the heap.

**Lab 3.1 - Text and data segments.** A program with a global variable, a string literal and a
function, so one thing lands in each of `.data`, `.rodata` and `.text`. In GDB, `info files`
shows the section ranges and `x/wx` shows how the number `0x12345678` is stored byte by byte.

**Lab 3.2 - Runtime memory map with GDB.** Same idea for `.bss`, the heap and the stack. GDB is
used to stop the program at a breakpoint, `info proc mappings` shows the `[heap]` and `[stack]`
ranges, and `x/4wx $sp` and `x/1wd` read the raw memory.

**Lab 5 - Types of C functions.** Four programs, one for each combination of arguments and return
value: no args and no return, no args with return, args and no return, args with return. All four
print what they should (`Got: 42`, `Sum is: 8`, `Result: 8`).

**Lab 6 - fork() and wait().** The parent creates three child processes. Each child does one
addition and exits, and the parent waits for all three before it prints its last line. The child
has to `return 0` straight away, otherwise it would keep running the parent's code and fork its
own children. The order the children print in is not fixed because the scheduler picks it.

**Lab 7 - Structs and the process control block.** `struct.c` and `struct1.c` use a student
struct and print the size of every member. In `struct1.c` the members add up to 199 bytes but the
whole struct is 200, because of one byte of padding. `os7.c` uses a `struct PCB` array as a simple
OS process table with a PID, state, program counter, registers and burst time for each process.

**Lecture 8 - Arrays and strings.** 1D arrays are stored in one continuous block and the address of
an element is the base address plus index times element size. 2D arrays work with a row and a
column. The array name acts like a pointer to the first element, so `arr[i]` is the same as
`*(arr+i)`. A string is a char array that ends with `\0`, so `"Man"` takes 4 bytes. An array of
strings like `char list[3][10]` takes 30 bytes, and putting a word that is too long into a row is a
buffer overflow.

## What was done

- Wrote and compiled the C programs for every lab above.
- Ran them and took screenshots of the output for labs 5, 6 and 7 and for lecture 8. Labs 2 to 3.2
  only have a text sample of the output for now.
- Answered the questions from lecture 8 (arrays, pointers, strings, arrays of strings and structs)
  and the questions from lab 7.
- Wrote reports for labs 5 and 6, for the arrays and strings work, and for lab 7. The reports are
  not in this repo, only the code and output are.

## Things I noticed in the output

- In `struct.c` the grade is declared as `int`, so `'A'` prints as 65, and the last line is
  missing the `%` in `%lu`, so it prints the letters `lu` instead of the size.
- In `address.c` the `*arr` line passes `arr` to `%d` instead of `*arr`, so it prints a random
  number instead of 1.
- The code is left the way it was run so it matches the screenshots. Both READMEs show the fix.

## Still to do

- Run labs 2 to 3.2 on my own machine and replace the sample outputs with real screenshots.
- Add the GDB outputs for labs 3.1 and 3.2, and the `readelf` and `ldd` outputs for lab 2.1.
- Answer the knowledge check questions in the Lab 2.1 and post-lab questions in labs 3.1 and 3.2.

## Running the programs

```
cd Lab-05-C-Function-Types/code
gcc fetchdata.c -o fetchdata
./fetchdata
```

For the GDB labs compile with `-g`, like `gcc -g demo.c -o demo`.
