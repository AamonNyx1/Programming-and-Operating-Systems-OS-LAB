# Lab 7: Structures and the Process Control Block (PCB)

Lab sheet file name: `OS_7_lab`.

## Programs (`code/`)

| File | What it shows |
|---|---|
| `struct.c` | A basic `struct Student`, accessing members with `.`, sizes with `sizeof` |
| `struct1.c` | A struct with ten members and how its total size (200 bytes) includes padding |
| `os7.c` | A `struct PCB` array used as a simple OS process table |

Output screenshots are in `output/` and have the same names as the programs.

## Known issues in `struct.c`

The code is kept exactly as it was run, so it matches the screenshot, but it has two problems:

- `grade` is declared as `int`, so `'A'` prints as `65` and the size shows 4 bytes.
  Use `char grade;` and print it with `%c` to get `A` and 1 byte.
- The last line uses `lu bytes` without the `%`, so it prints the letters `lu` instead of the size.
  It should be `%lu bytes`.
