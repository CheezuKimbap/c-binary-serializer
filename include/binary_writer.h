#ifndef BINARY_WRITER_H
#define BINARY_WRITER_H

#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>

typedef struct {
    uint8_t *data;
    size_t capacity;
    size_t offset;
} BinaryWriter;

bool writer_init(BinaryWriter *writer, size_t initial_capacity);
void writer_free(BinaryWriter *writer);

bool writer_write_u8(BinaryWriter *writer, uint8_t value);
bool writer_write_u16(BinaryWriter *writer, uint16_t value);
bool writer_write_u32(BinaryWriter *writer, uint32_t value);
bool writer_write_u64(BinaryWriter *writer, uint64_t value);

bool writer_write_bytes(BinaryWriter *writer, const uint8_t *data, size_t length);

#endif