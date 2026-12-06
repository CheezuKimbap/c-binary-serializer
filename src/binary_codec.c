#include "binary_codec.h"



void serialize_u16(uint16_t t_value, uint8_t buffer[2]){
    buffer[0] = (uint8_t)((t_value >> 8)) & 0xFF;
    buffer[1] = (uint8_t)(t_value) & 0xFF;
}

uint16_t deserialize_u16(const uint8_t buffer[2]){
     return
        ((uint16_t)buffer[0] << 8) |
        (uint16_t)buffer[1];
}

void serialize_u32(uint32_t t_value, uint8_t buffer[4]){

    buffer[0] = (uint8_t)((t_value >> 24)) & 0xFF;
    buffer[1] = (uint8_t)((t_value >> 16)) & 0xFF;
    buffer[2] = (uint8_t)((t_value >> 8)) & 0xFF;
    buffer[3] = (uint8_t)(t_value) & 0xFF;
}

uint32_t deserialize_u32(const uint8_t buffer[4]){

    return
        ((uint32_t)buffer[0] << 24) |
        ((uint32_t)buffer[1] << 16) |
        ((uint32_t)buffer[2] << 8)  |
        (uint32_t)buffer[3];

}

void serialize_u64(uint64_t t_value, uint8_t buffer[8]){

    buffer[0] = (uint8_t)((t_value >> 56)) & 0xFF;
    buffer[1] = (uint8_t)((t_value >> 48)) & 0xFF;
    buffer[2] = (uint8_t)((t_value >> 40)) & 0xFF;
    buffer[3] = (uint8_t)((t_value >> 32)) & 0xFF;
    buffer[4] = (uint8_t)((t_value >> 24)) & 0xFF;
    buffer[5] = (uint8_t)((t_value >> 16)) & 0xFF;
    buffer[6] = (uint8_t)((t_value >> 8)) & 0xFF;
    buffer[7] = (uint8_t)(t_value) & 0xFF;
}

uint64_t deserialize_u64(const uint8_t buffer[8]){
    return
        ((uint64_t)buffer[0] << 56) |
        ((uint64_t)buffer[1] << 48) |
        ((uint64_t)buffer[2] << 40) |
        ((uint64_t)buffer[3] << 32) |
        ((uint64_t)buffer[4] << 24) |
        ((uint64_t)buffer[5] << 16) |
        ((uint64_t)buffer[6] << 8)  |
        (uint64_t)buffer[7];

}

