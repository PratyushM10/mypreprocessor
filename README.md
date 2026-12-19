# Basic C Preprocessor

A basic C preprocessor implemented in C. This project processes C source files and generates a preprocessed `.i` file.

## Features

- Removes single-line comments (`//`).
- Removes multi-line comments (`/* ... */`).
- Handles comments inside string literals and character constants.
- Expands object-like macros.
- Expands function-like macros.
- Supports `#undef`.
- Includes local header file contents.
- Preserves standard system header directives.
- Generates a preprocessed output file with the `.i` extension.

## Project Structure

- `main.c` – Main program and processing pipeline.
- `comment_removal.c` – Removes comments.
- `file_inclusion.c` – Handles header file inclusion.
- `macro_handler.c` – Handles macro definitions and expansion.
- `header.h` – Function declarations and common header files.
- `Makefile` – Compiles the project.

## Requirements

- GCC compiler
- Linux / WSL / Ubuntu
- Make utility

## Compilation

```bash
make
```

## Execution

```bash
./mypreprocessor input.c
```

The program generates:

```text
input.i
```

## Limitations

This is a basic implementation and does not support all features of the standard C preprocessor, such as complete conditional compilation, recursive macro expansion, and advanced macro operators.

## Author

Pratyush M10