#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "binary_writer.h"
#include "binary_reader.h"

int main(void)
{
    BinaryWriter writer;

    if (!writer_init(&writer, 4)) {
        return 1;
    }

    const char *message = "Hello";

    if (!writer_write_bytes(&writer,
        (const uint8_t *)message,
        strlen(message))) {
        writer_free(&writer);
        return 1;
    }

    printf("Offset: %zu\n", writer.offset);
    printf("Capacity: %zu\n", writer.capacity);

    for (size_t i = 0; i < writer.offset; i++) {
        printf("Buffer[%zu]: %u\n", i, (unsigned int)writer.data[i]);
    }

    BinaryReader reader = {
        .data = writer.data,
        .size = writer.offset,
        .offset = 0
    };

    writer_free(&writer);

    return 0;
}