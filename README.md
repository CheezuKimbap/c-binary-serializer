# C Binary Serializer

A lightweight binary serialization and deserialization library written from scratch in C17.

This project is a hands-on exploration of C fundamentals, memory management, binary data representation, and systems programming without relying on third-party serialization libraries.

## Features

- Serialization and deserialization of unsigned integers.
  - `uint8_t`
  - `uint16_t`
  - `uint32_t`
  - `uint64_t`
- Consistent big-endian byte ordering.
- Automatically expanding write buffers.
- Automatic read and write offset management.
- Buffer bounds checking.
- Integer overflow protection during capacity expansion.
- Boolean-based error handling.
- Modular source and header files.
- Assertion-based testing.
- Makefile-based build system.

## Project Structure

```text
c-binary-serializer/
├── include/
│   ├── binary_codec.h
│   ├── binary_reader.h
│   └── binary_writer.h
├── src/
│   ├── binary_codec.c
│   ├── binary_reader.c
│   └── binary_writer.c
├── main.c
├── Makefile
└── README.md
```

## Building the Project

### Requirements

- GCC with C17 support
- GNU Make

Compile the project:

```bash
make
```

Build and execute:

```bash
make run
```

Remove compiled files:

```bash
make clean
```

## Usage

### Serialization

```c
BinaryWriter writer = {0};

if (!writer_init(&writer, 4))
{
    return 1;
}

if (!writer_write_u8(&writer, 10) ||
    !writer_write_u16(&writer, 4500) ||
    !writer_write_u32(&writer, 100000))
{
    writer_free(&writer);
    return 1;
}
```

The writer automatically expands its buffer when additional capacity is required.

### Deserialization

```c
BinaryReader reader = {
    .data = writer.data,
    .size = writer.offset,
    .offset = 0
};

uint8_t level;
uint16_t health;
uint32_t score;

if (reader_read_u8(&reader, &level) &&
    reader_read_u16(&reader, &health) &&
    reader_read_u32(&reader, &score))
{
    printf("Level: %" PRIu8 "\n", level);
    printf("Health: %" PRIu16 "\n", health);
    printf("Score: %" PRIu32 "\n", score);
}

writer_free(&writer);
```

Expected output:

```text
Level: 10
Health: 4500
Score: 100000
```

### Binary Representation

The preceding example produces seven bytes of serialized data:

| Field  | Type       |  Value | Hexadecimal   |
| ------ | ---------- | -----: | ------------- |
| Level  | `uint8_t`  |     10 | `0A`          |
| Health | `uint16_t` |   4500 | `11 94`       |
| Score  | `uint32_t` | 100000 | `00 01 86 A0` |

Complete binary buffer:

```text
0A 11 94 00 01 86 A0
```

## Architecture

The library is divided into three primary modules:

### BinaryCodec

Responsible for converting primitive values into byte sequences and reconstructing values using bitwise operations.

### BinaryWriter

Responsible for serialization, dynamic memory allocation, capacity management, bounds checking, and write offsets.

### BinaryReader

Responsible for deserialization, read offsets, and validation of available serialized data.

## Memory Ownership

The `BinaryWriter` owns its dynamically allocated buffer. Call `writer_free()` when the writer is no longer needed.

The `BinaryReader` borrows the serialized buffer and does not own its memory. The underlying buffer must remain valid throughout the reader's lifetime.

Do not resize or free a writer's buffer while a reader is using it.

## Roadmap

- [x] Unsigned integer serialization
- [x] Big-endian encoding
- [x] Binary reader and writer
- [x] Automatic offset management
- [x] Bounds checking
- [x] Dynamic memory allocation
- [x] Automatic buffer expansion
- [x] Integer overflow protection
- [x] Modular project structure
- [x] Makefile build system
- [ ] Raw byte serialization
- [ ] String serialization
- [ ] Signed integer serialization
- [ ] Floating-point serialization
- [ ] Array serialization
- [ ] Struct serialization
- [ ] Binary file persistence
- [ ] Comprehensive memory safety and malformed input testing

## Learning Objectives

This project was created to develop a deeper understanding of:

- C programming fundamentals
- Bits, bytes, and hexadecimal representation
- Bitwise operations
- Endianness
- Pointers and pointer arithmetic
- Structs and memory layout
- Dynamic memory management
- Memory ownership and lifetimes
- Modular programming and linking
- Defensive programming
- Binary data formats

## Project Status

Under active development.

This is an educational systems programming project focused on understanding how binary serialization works internally rather than replacing established serialization frameworks.

The current implementation is not yet intended for production use.
