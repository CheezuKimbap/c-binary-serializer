#ifndef BINARY_READER_H
#define BINARY_READER_H

#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const uint8_t *data;
    size_t size;
    size_t offset;
} BinaryReader;

bool reader_read_u8(BinaryReader *reader, uint8_t *value);
bool reader_read_u16(BinaryReader *reader, uint16_t *value);
bool reader_read_u32(BinaryReader *reader, uint32_t *value);
bool reader_read_u64(BinaryReader *reader, uint64_t *value);

bool reader_read_bytes(BinaryReader *reader,uint8_t *output,size_t length);

bool reader_read_string(BinaryReader *reader, char *output, size_t capacity);
#endif