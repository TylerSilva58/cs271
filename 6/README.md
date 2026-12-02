# Project 6: Hack Assembler

An assembler written in C that translates Hack assembly (`.asm`) into Hack machine code (`.hack`).

## Building

```sh
make
```

This compiles the sources into an executable named `main`. To remove compiled files, run `make clean`.

## Running

The driver program is **`main`** (source: `main.c`). Pass the `.asm` file as a command-line argument:

```sh
./main path/to/Prog.asm
```

The output is written next to the input file, with `.hack` appended to the full filename:

```
path/to/Prog.asm  ->  path/to/Prog.asm.hack
```

Example:

```sh
./main max/Max.asm      # creates max/Max.asm.hack
```

## Errors

The program prints an error message and exits with a non-zero code when:

- no filename is given (`Usage: ./main [filename]`)
- the file cannot be opened
- the file has too many instructions
- a label is invalid or defined twice
- an A-instruction or C-instruction is invalid (bad destination, computation, or jump)

## Files

| File | Purpose |
| --- | --- |
| `main.c` | Driver: reads the argument, runs both passes |
| `parser.c` / `parser.h` | First pass (`parse`) reads instructions and records labels; second pass (`assemble`) converts each instruction to binary and writes the `.hack` file |
| `symtable.c` / `symtable.h` | Hash-table symbol table for labels, predefined symbols, and variables |
| `hack.h` | Predefined symbols, the comp/dest/jump tables, and the `OPCODE_TO_BINARY` macro |
| `error.c` / `error.h` | Error codes and messages |
| `Makefile` | Build rules |

## How it works

1. **First pass (`parse`):** removes whitespace and comments, records each `(LABEL)` with its instruction address, and stores every A- and C-instruction in an array.
2. **Second pass (`assemble`):** for each instruction:
   - A-instruction with a number: uses the number as the address.
   - A-instruction with a symbol: looks the symbol up in the table. If the symbol isn't there, it is treated as a new variable and given the next free address, starting at 16.
   - C-instruction: builds `111 a cccccc ddd jjj` from the comp, dest and jump parts.

   Each instruction is written as a 16-character line of `0`s and `1`s.

## Testing

The assembler was tested on `Add`, `Max`, `MaxL`, `Rect`, `RectL`, `Pong` and `PongL`. Its output matches the correct Hack binary for each one.
