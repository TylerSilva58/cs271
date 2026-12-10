# Project 6: Hack Assembler

A C-based assembler that converts the Hack assembly language (`*.asm`) to Hack machine code.

## Compilation

In the `6/` directory:

    make

This creates the executable file called `main`. Use `make clean` to clean the build files.

## Execution

Driver is `main` (source `main.c`). Pass the `.asm` file as argument to this program:

    ./main path/to/Prog.asm

This will produce the output in the adjacent `.hack` file:

    ./main max/Max.asm      # produces max/Max.asm.hack

If no file name provided, or the file cannot be opened, an error message will be printed.

## Files

- `main.c`: driver; checks argument and invokes the two passes
- `parser.c`/ `parser.h`: First pass (`parse`) and Second pass (`assemble`)
- `symtable.c`/ `symtable.h`: Symbol table for labels, predefined and variable symbols
- `hack.h`: predefined symbols, comp/dest/jump table and `OPCODE_TO_BINARY` macro
- `error.c`/ `error.h`: error codes and messages
- `Makefile`: build instructions

## Algorithm

1. **First pass (`parse`):** Removes comments and whitespace, records each label `(LABEL)` and its corresponding instruction address, and records each A and C-instruction.
2. **Second pass (`assemble`):** Each instruction is converted to a binary line.
    - If number is given in A-instruction, that is the address.
    - If the A-instruction contains a symbol, it is looked up in symbol table. Unseen symbols are variables with base address 16.
    - C-instruction is produced as `111 a cccccc ddd jjj`.

## Testing

This was tested with Add, Max, MaxL, Rect, RectL, Pong and PongL programs. The output `.hack` file for each program is present in respective directory.
