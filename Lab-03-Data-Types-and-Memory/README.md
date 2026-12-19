# Lab 3 - Data types and memory

Three programs about how big the data types are and where different kinds of variables end up in
memory.

### datatype_sizes.c

Prints the size of `char`, `int`, `float`, `double`, `long` and a pointer using `sizeof`.

![output of datatype_sizes](Output/Datatype_sizes.png)

### variable_addresses.c

Declares a global, an uninitialized global, a local, a static local and a `malloc`ed variable and
prints the address of each one.

![output of variable_addresses](Output/Variable_addresses.png)

The stack addresses are much higher than the data, BSS and heap ones, and all of them change every
time the program is run.

### heap_pointer.c

The pointer variable itself lives on the stack, but what it points to is on the heap.

![output of heap_pointer](Output/Heap_pointer.png)
