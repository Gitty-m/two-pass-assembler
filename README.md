# Two-Pass Assembler in C

An assembler written from scratch in ANSI C. It translates a small assembly language into machine code for a simulated 12-bit computer and writes the result in Base64.

Built for the Systems Programming Lab at the Open University of Israel (grade: 97).

## What it does

- Expands macros before assembly
- Builds a symbol table and resolves labels that are used before they are defined
- Supports 16 instructions, three addressing modes (immediate, direct and register) and the `.data`, `.string`, `.entry` and `.extern` directives
- Reports errors with line numbers and continues, so one run can show several problems
- Accepts several source files in one command

## How it works

```mermaid
flowchart LR
    A[".as source"] --> B["Macro expansion"]
    B --> C[".am file"]
    C --> D["First pass: parse, encode, collect labels"]
    D --> E["Second pass: resolve labels, write Base64"]
    E --> F[".ob, .ent and .ext files"]
```

| File | Contents |
|---|---|
| `.am` | Source after macro expansion |
| `.ob` | Instruction and data word counts, then one Base64-encoded word per line |
| `.ent` | Addresses of labels declared with `.entry` |
| `.ext` | Addresses where `.extern` labels are used |

The object, entry and extern files are written only when the source has no errors.

## Build and run

You need GCC and Make on Linux, macOS or WSL.

```bash
make
./assembler examples/valid
```

Leave out the `.as` extension. The output files are created next to the source file.

## Example

```asm
MAIN: cmp 5, K
stop
K: .data 7
```

This produces the following `.ob` file:

```text
4 1
Is
AU
Gi
Hg
AH
```

The first line means four instruction words and one data word. The program is loaded at address 100, so `K` is at address 104.

## Tests

```bash
make test
```

The tests compare the output for valid programs with expected files, and check that invalid programs report errors without producing object files.

## Project structure

| Path | Contents |
|---|---|
| `src/assembler.c` | Entry point; processes each source file |
| `src/mcro.c` | Macro expansion |
| `src/first_pass.c` | First pass and symbol table |
| `src/code_handling.c` | Instruction and operand encoding |
| `src/data_handling.c` | Directives |
| `src/second_pass.c` | Label resolution and Base64 output |
| `src/file_handling.c` | Input and output files |
| `examples/`, `tests/` | Sample programs, expected output and test script |

## Known limitations

Operands and instruction names that are far longer than the language allows are not length-checked, so the assembler should only be used on trusted input.

## Changes since submission

The first commit contains the code as submitted, reorganized into folders. A later commit fixes three bugs: uninitialized text printed at a macro definition, an error in one file affecting the files after it, and the wrong operand being encoded in some `cmp` instructions.
