# Binary File Decoder & Converter

A systems programming project in C that reads, decodes, sorts, and converts binary file formats containing structured records. Built as part of a university assignment involving reverse-engineering unknown binary formats.

## Stages

### stage1.c — Print a hardcoded record
Defines a `Record` struct and initialises it with a single hardcoded entry. Prints all fields to stdout using the correct format specifiers for each type (octal, hex, signed/unsigned, float, double, etc.).

### stage2.c — Read and print records from a binary file
Reads records field-by-field from a binary input file using `fread`, then prints each record to stdout. Handles all field types including packed chars, 64-bit integers, and floating point values.

**Usage:**
```
./stage2 <input_file>
```

### stage3.c — Read, sort, and write records
Reads all records from a binary input file into a dynamically allocated array (using `malloc`/`realloc`), sorts them using `qsort` with a multi-key comparator, then writes the sorted records to a binary output file.

**Sort order** (first key takes priority):
`tin` → `instrument` → `squirrel` → `frogs` → `act` → `voyage` → `kiss` → `noise` → `roof` → `volleyball` → `ship` → `fairies` → `comb` → `secretary` → `thunder` → `swim` → `map`

**Usage:**
```
./stage3 <input_file> <output_file>
```

### stage4.c — Convert between binary formats
Reads records from an input binary file in one format (with type conversions, bit-masked fields, padding bytes, and different field widths) and writes them out in a different target format. Handles float-to-int casts, bit extraction from a mask byte, double-to-float narrowing, and zero-extension of integer fields.

**Usage:**
```
./stage4 <input_file> <output_file>
```

## Record Fields

| Field        | Type       | Notes                        |
| ------------ | ---------- | ---------------------------- |
| squirrel     | int16_t    |                              |
| kiss         | int32_t    |                              |
| voyage       | int16_t    |                              |
| swim         | uint8_t    |                              |
| ship         | int16_t    |                              |
| fairies      | int64_t    |                              |
| volleyball   | float      |                              |
| thunder      | uint64_t   |                              |
| instrument   | char[8]    | Fixed 8-byte string          |
| frogs        | double     |                              |
| secretary    | uint32_t   |                              |
| roof         | uint32_t   |                              |
| map          | char       |                              |
| tin          | int8_t     |                              |
| comb         | int16_t    |                              |
| act          | int16_t    |                              |
| noise        | float      |                              |

## Compilation

```bash
gcc -o stage1 stage1.c
gcc -o stage2 stage2.c
gcc -o stage3 stage3.c
gcc -o stage4 stage4.c
```

## Technologies

- C (C99)
- Unix/Linux CLI
- GDB for debugging
- `xxd` / `cmp` for binary inspection
