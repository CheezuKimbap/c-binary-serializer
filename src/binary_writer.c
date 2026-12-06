#include "binary_writer.h"
#include "binary_codec.h"

static bool writer_has_space(const BinaryWriter *writer, size_t required)
{
    if (writer->offset > writer->capacity ||  writer->capacity - writer->offset  < required)
    {
        return false;
    }
    return true;

}

bool writer_write_u8(BinaryWriter *writer, uint8_t value){
    if (!writer_has_space(writer, 1))
    {
        return false;
    }

    writer->data[writer->offset] = value;

    writer->offset += 1;
    return true;
}


bool writer_write_u16(BinaryWriter *writer, uint16_t value)
{
    if (!writer_has_space(writer, 2))
    {
        return false;
    }

    serialize_u16(value, writer->data + writer->offset);

    writer->offset += 2;
    return true;
}



bool writer_write_u32(BinaryWriter *writer, uint32_t value)
{
    if (!writer_has_space(writer, 4))
    {
        return false;
    }
    serialize_u32(value, writer->data + writer->offset);

    writer->offset += 4;
    return true;
}

bool writer_write_u64(BinaryWriter *writer, uint64_t value)
{
    if (!writer_has_space(writer, 4))
    {
        return false;
    }
    serialize_u64(value, writer->data + writer->offset);

    writer->offset += 8;
    return true;
}


