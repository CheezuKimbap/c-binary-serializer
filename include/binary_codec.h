#ifndef BINARY_CODEC_H
#define BINARY_CODEC_H


#include "binary_reader.h"
#include "binary_writer.h"

void serialize_u16(uint16_t t_value, uint8_t buffer[2]);
uint16_t deserialize_u16(const uint8_t buffer[2]);

void serialize_u32(uint32_t t_value, uint8_t buffer[4]);
uint32_t deserialize_u32(const uint8_t buffer[4]);

void serialize_u64(uint64_t t_value, uint8_t buffer[8]);
uint64_t deserialize_u64(const uint8_t buffer[8]);



#endif
