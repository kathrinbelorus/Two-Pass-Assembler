# Two-Pass Assembler in C

![Language](https://img.shields.io/badge/language-C%20(ANSI%20C89)-blue)
![Build](https://img.shields.io/badge/build-make-brightgreen)
![Platform](https://img.shields.io/badge/platform-Linux%20%2F%20Unix-lightgrey)
![License](https://img.shields.io/badge/license-Academic-orange)

A full **two-pass assembler** written in ANSI C for a custom assembly language. The assembler supports macro expansion, symbol/label resolution, and outputs machine code in a custom encoded format.

> Academic project — Open University of Israel, Systems Programming course.

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Build](#build)
- [Usage](#usage)
- [Output Files](#output-files)
- [Project Structure](#project-structure)
- [How It Works](#how-it-works)
- [Assembly Language](#assembly-language)
  - [Instructions](#instructions)
  - [Directives](#directives)
  - [Addressing Modes](#addressing-modes)
  - [Macros](#macros)
- [Test Files](#test-files)
- [Error Handling](#error-handling)
- [Limitations](#limitations)

---

## Overview

This assembler takes one or more `.as` source files and processes them through three stages:

```
.as  ──►  Preprocessor  ──►  .am  ──►  First Pass  ──►  Second Pass  ──►  .ob / .ent / .ext
```

1. **Preprocessor** — expands macro definitions
2. **First Pass** — parses instructions, builds symbol table, encodes words into code/data images
3. **Second Pass** — resolves pending labels, writes final output files

---

## Features

- Macro definition and expansion (`mcro` / `mcroend`)
- Full symbol/label table management
- Support for `.entry` and `.extern` directives
- Four addressing modes: immediate, direct, matrix access, register direct
- Data directives: `.data`, `.string`, `.mat`
- Detailed error reporting with line numbers
- Multiple input files processed in a single run
- ANSI C compliant (C89 standard)

---

## Project Structure

```
.
├── main.c                  # Entry point — orchestrates all pipeline stages
│
├── preprocessor.c          # Macro expansion (.as → .am)
├── preprocessor.h
├── preprocessor_util.c     # Preprocessor helper functions
│
├── first_pass.c            # Instruction parsing, symbol table building
├── first_pass.h
├── first_pass_util.c       # First pass helper functions
│
├── second_pass.c           # Label resolution, output file writing
├── second_pass.h
├── second_pass_util.c      # Second pass helper functions
│
├── table.c                 # Data structure implementations
├── table.h                 # All core structs and type definitions
│
├── util.c                  # Shared utilities (filename helpers)
├── util.h
│
├── makefile                # Build system
├── README.md
├── .gitignore
│
└── tests/                  # All test input files
    ├── ex1.as              # Valid: program with macros and matrices
    ├── ex2.as              # Valid: program with .entry / .extern
    ├── double_label.as     # Error: duplicate label
    ├── illegal_char.as     # Error: illegal character
    ├── illegal_inst.as     # Error: unknown instruction
    ├── illegal_op.as       # Error: illegal operand
    ├── label_as_macro.as   # Error: label conflicts with macro name
    ├── missing_op.as       # Error: missing operand
    ├── too_long_label.as   # Error: label exceeds 31 characters
    ├── too_long_line.as    # Error: line exceeds 80 characters
    ├── two_commas.as       # Error: consecutive commas
    └── extraneous_text.as  # Error: extraneous text after instruction
```

---

## Build

**Requirements:** GCC, Make, Linux/Unix environment.

```bash
make
```

This compiles all source files with `-ansi -Wall -pedantic` flags and produces the `assembler` executable.

To clean build artifacts:

```bash
make clean
```

---

## Usage

```bash
./assembler file1 file2 file3 ...
```

Pass one or more file names **without extensions**. The assembler automatically appends `.as`, `.am`, `.ob`, `.ent`, `.ext` as needed.

**Example:**

```bash
./assembler tests/ex1 tests/ex2
```

This will:
1. Read `tests/ex1.as` and `tests/ex2.as`
2. Produce `tests/ex1.am` and `tests/ex2.am` (after macro expansion)
3. Produce `tests/ex1.ob` and `tests/ex2.ob` (machine code)
4. Produce `tests/ex2.ent` and `tests/ex2.ext` (if `.entry` / `.extern` directives are present)

---

## Output Files

| Extension | Description |
|---|---|
| `.am` | Macro-expanded assembly source (intermediate) |
| `.ob` | Object file — machine code encoded in base-4 (A/B/C/D) |
| `.ent` | Entry file — exported label names and their addresses |
| `.ext` | Extern file — external label references and the code addresses that use them |

### Example `.ob` format

The object file starts with a header line (instruction count, data count), followed by encoded 10-bit words:

```
  9  14
0100  ABDC
0101  ACBD
...
```

---

## Project Structure

---

## How It Works

### Stage 1 — Preprocessor

- Reads the `.as` file
- Detects `mcro` / `mcroend` blocks and stores them in a macro table
- Replaces all macro calls with their body
- Writes the expanded result to a `.am` file

### Stage 2 — First Pass

- Reads the `.am` file line by line
- Detects labels and adds them to the **symbol table** with their address
- Encodes each instruction into binary words stored in a **code image**
- Stores `.data` / `.string` / `.mat` values in a **data image**
- For labels not yet defined, adds them to a **pending table**
- Detects `.entry` and `.extern` declarations

### Stage 3 — Second Pass

- Iterates over the pending table and resolves all forward-referenced labels using the symbol table
- Merges the code and data images
- Writes the `.ob` file (object/machine code) in a custom base-4 encoded format (A–D characters)
- Writes `.ent` file listing all `.entry` labels with their addresses
- Writes `.ext` file listing all `.extern` labels and the addresses where they are referenced

---

## Assembly Language

### Instructions

The assembler supports 16 instructions:

| Instruction | Description |
|---|---|
| `mov src, dst` | Move source to destination |
| `cmp op1, op2` | Compare two operands |
| `add src, dst` | Add source to destination |
| `sub src, dst` | Subtract source from destination |
| `not dst` | Bitwise NOT |
| `clr dst` | Clear (set to zero) |
| `lea src, dst` | Load effective address |
| `inc dst` | Increment |
| `dec dst` | Decrement |
| `jmp dst` | Jump |
| `bne dst` | Branch if not equal |
| `red dst` | Read input into operand |
| `prn src` | Print operand |
| `jsr dst` | Jump to subroutine |
| `rts` | Return from subroutine |
| `stop` | Halt execution |

### Directives

| Directive | Description | Example |
|---|---|---|
| `.data` | Define integer constants | `.data 6, -9, 15` |
| `.string` | Define a null-terminated string | `.string "hello"` |
| `.mat` | Define a 2D integer matrix | `.mat [2][2] 1, 2, 3, 4` |
| `.entry` | Mark a label as exported | `.entry LOOP` |
| `.extern` | Declare an external label | `.extern L3` |

### Addressing Modes

| Mode | Syntax | Example |
|---|---|---|
| Immediate | `#value` | `prn #-5` |
| Direct | `LABEL` | `jmp END` |
| Matrix Access | `LABEL[ri][rj]` | `mov M1[r2][r7], r1` |
| Register Direct | `r0`–`r7` | `add r2, r3` |

### Macros

Macros are defined with `mcro` and `mcroend`, then called by name:

```asm
mcro my_macro
    add r1, r2
    inc r3
mcroend

; Later in code:
my_macro        ; expands to the two lines above
```

---

## Test Files

All `.as` test files are included in the project. Each covers a specific case:

| File | What it tests |
|---|---|
| `ex1.as` | Full valid program with macros, data, matrices |
| `ex2.as` | Valid program with `.entry` and `.extern` |
| `double_label.as` | Error: same label defined twice |
| `illegal_char.as` | Error: invalid character in source |
| `illegal_inst.as` | Error: unrecognized instruction name |
| `illegal_op.as` | Error: invalid operand for instruction |
| `label_as_macro.as` | Error: label name same as a defined macro |
| `missing_op.as` | Error: instruction is missing a required operand |
| `too_long_label.as` | Error: label name longer than 31 characters |
| `too_long_line.as` | Error: source line longer than 80 characters |
| `two_commas.as` | Error: two consecutive commas between operands |
| `extraneous_text.as` | Error: unexpected text after a valid instruction |

---

## Error Handling

The assembler detects and reports errors **without stopping** — it processes all remaining lines and files, collecting all errors before exiting. Errors are printed to `stderr` with the relevant line number.

Types of errors detected:
- Duplicate label definitions
- Unknown instructions or directives
- Illegal operand types for a given instruction
- Label names that are too long (> 31 chars) or conflict with reserved words/macros
- Lines that exceed the 80-character limit
- Missing or extra commas between operands
- Undefined labels referenced in code

---

## Limitations

- Maximum line length: **80 characters**
- Maximum label length: **31 characters**
- Maximum number of symbols: **156**
- Maximum number of macros: **156**
- Maximum number of pending (forward-referenced) labels: **312**
- Integer operand range: **-128 to 127**
- Memory addresses start at: **100**
- Designed and tested on **Linux** — the `makefile` uses Unix tools
