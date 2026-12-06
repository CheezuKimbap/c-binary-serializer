#include "binary_reader.h"
#include "binary_codec.h"


static bool reader_has_data(const BinaryReader *reader, size_t required){
    if (reader->offset > reader->size ||  reader->size - reader->offset  < required)
    {
        return false;
    }
    return true;
}

bool reader_read_u8(BinaryReader *reader, uint8_t *value){
    if (!reader_has_data(reader, 1))
    {
        return false;
    }

    *value = reader->data[reader->offset];

    reader->offset += 1;
    return true;
}

bool reader_read_u16(BinaryReader *reader, uint16_t *value){
    if (!reader_has_data(reader, 2))
    {
        return false;
    }

    *value =  deserialize_u16(reader->data + reader->offset);

    reader->offset += 2;
    return true;
}

bool reader_read_u32(BinaryReader *reader, uint32_t *value){
    if (!reader_has_data(reader, 4))
    {
        return false;
    }
    *value =  deserialize_u32(reader->data + reader->offset);

    reader->offset += 4;
    return true;
}


bool reader_read_u64(BinaryReader *reader, uint64_t *value)
{
    if (!reader_has_data(reader, 8))
    {
        return false;
    }
    *value =  deserialize_u64(reader->data + reader->offset);

    reader->offset += 8;
    return true;
}

bool reader_read_bytes(BinaryReader *reader, uint8_t *output, size_t length)
{
    if(reader == NULL ){
        return false;
    }
    if(length == 0){
        return true;
    }

    if(output == NULL){
        return false;
    }

    if (!reader_has_data(reader, length))
    {
        return false;
    }

    memcpy(output, reader->data + reader->offset, length);

    reader->offset += length;
    return true;

}
