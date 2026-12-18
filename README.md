# Programming and Operating System (ST5039CMD): Lab Work

C programs and their output screenshots for the Operating Systems course,
grouped by lab number in order.

## Contents

| Folder | Topic | Code | Output |
|---|---|---|---|
| [Lab-02-Process-Lifecycles](Lab-02-Process-Lifecycles) | PID, PPID, exit codes, standard I/O | Yes | Pending |
| [Lab-02.1-C-Libraries-Linking-ELF](Lab-02.1-C-Libraries-Linking-ELF) | C libraries, static vs dynamic linking, ELF | Yes | Pending |
| [Lab-03-Data-Types-and-Memory](Lab-03-Data-Types-and-Memory) | Data type sizes and memory segments | Yes | Pending |
| [Lab-03.1-Text-and-Data-Segments](Lab-03.1-Text-and-Data-Segments) | .text, .rodata and .data with GDB | Yes | Pending |
| [Lab-03.2-Runtime-Memory-Map-GDB](Lab-03.2-Runtime-Memory-Map-GDB) | .bss, heap and stack with GDB | Yes | Pending |
| [Lab-05-C-Function-Types](Lab-05-C-Function-Types) | Four types of C functions | Yes | Yes |
| [Lab-06-Process-Creation-fork](Lab-06-Process-Creation-fork) | fork() and wait() | Yes | Yes |
| [Lab-07-Structs-and-PCB](Lab-07-Structs-and-PCB) | Structures and the Process Control Block | Yes | Yes |
| [Lecture-08-Arrays-Strings-Struct](Lecture-08-Arrays-Strings-Struct) | Arrays, strings and pointers in C | Yes | Yes |

"Pending" means the code is here, but the output screenshots have not been added yet.

## Folder layout

Every folder follows the same pattern:

```
Lab-XX-Topic/
├── README.md    short description and how to run
├── code/        .c source files
└── output/      screenshots of the program output
```

## How to compile and run

```
cd Lab-05-C-Function-Types/code
gcc fetchdata.c -o fetchdata
./fetchdata
```

The GDB labs (3.1 and 3.2) need the `-g` flag, for example `gcc -g demo.c -o demo`.
Compiled programs are ignored by Git (see `.gitignore`), so only `.c` files are saved.

## Note on lab numbers

Folder numbers follow the lab sheet file names (`Lab_2`, `Lab_2_1`, `OS_3_Lab`, `OS_3_1_Lab`,
`OS_3_2_Lab`, `OS_5_lab`, `OS_6_lab`, `OS_7_lab`). Inside the sheets, the linking/ELF sheet is
headed "Lab 2" and the process lifecycle sheet "Lab 3", so the headings and file names
do not match exactly. The folder names always include the topic to avoid confusion.

## Adding new work

1. Copy an existing folder and rename it, for example `Lab-08-Topic`.
2. Put the code and the output screenshots in their folders.
3. Add one row to the table above.
4. Commit with a clear message, for example `Add Lab 8 code and output`.
