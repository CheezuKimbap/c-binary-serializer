#include "binary_writer.h"
#include "binary_codec.h"
#include <stdio.h>
#include <string.h>

static bool writer_has_space(const BinaryWriter *writer, size_t required)
{
    if (writer->offset > writer->capacity ||  writer->capacity - writer->offset  < required)
    {
        return false;
    }
    return true;

}
static bool writer_reserve(BinaryWriter *writer, size_t required){
    if (writer_has_space(writer, required))
    {
        // Enough space available; no resize required.
        return true;
    }
    if(required > SIZE_MAX - writer->offset){
        return false;
    }
    size_t min_capacity = writer->offset + required;


    size_t new_capacity = writer->capacity;

    while (new_capacity < min_capacity){

        if(new_capacity > SIZE_MAX / 2){
            new_capacity = min_capacity;
            break;
        }
        new_capacity *= 2;
    }

    uint8_t *new_data = realloc(writer->data, new_capacity);

    if(new_data == NULL){
        return false;
    }

    writer->data = new_data;
    writer->capacity = new_capacity;
    return true;

}

bool writer_init(BinaryWriter *writer, size_t initial_capacity){
    if(initial_capacity <= 0 || writer == NULL){
        return false;
    }

    writer->data = malloc(initial_capacity);

    if(writer->data == NULL){
        return false;
    }

    writer->capacity = initial_capacity;
    writer->offset = 0;

    return true;
}

void writer_free(BinaryWriter *writer){

    if(writer == NULL){
        return;
    }

    free(writer->data);
    writer->data = NULL;
    writer->capacity = 0;
    writer->offset = 0;
}




bool writer_write_u8(BinaryWriter *writer, uint8_t value){
    if (!writer_reserve(writer, 1))
    {
        return false;
    }

    writer->data[writer->offset] = value;

    writer->offset += 1;
    return true;
}


bool writer_write_u16(BinaryWriter *writer, uint16_t value)
{
    if (!writer_reserve(writer, 2))
    {
        return false;
    }

    serialize_u16(value, writer->data + writer->offset);

    writer->offset += 2;
    return true;
}

bool writer_write_u32(BinaryWriter *writer, uint32_t value)
{
    if (!writer_reserve(writer, 4))
    {
        return false;
    }
    serialize_u32(value, writer->data + writer->offset);

    writer->offset += 4;
    return true;
}

bool writer_write_u64(BinaryWriter *writer, uint64_t value)
{
    if (!writer_reserve(writer, 4))
    {
        return false;
    }
    serialize_u64(value, writer->data + writer->offset);

    writer->offset += 8;
    return true;
}

bool writer_write_bytes(BinaryWriter *writer, const uint8_t *data, size_t length)
{
    if(length == 0 ){
        return true;
    }
    if(writer == NULL){
        return false;
    }

    if(data == NULL){
        return false;
    }


    if (!writer_reserve(writer, length))
    {
        return false;
    }


    memcpy(writer->data + writer->offset, data, length);
    writer->offset += length;

    return true;
}

