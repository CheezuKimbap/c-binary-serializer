#include "binary_reader.h"
#include "binary_writer.h"
#include <assert.h>
#include <string.h>
#include <stdlib.h>

int main(void)
{
    BinaryWriter writer = {0};

    bool success = writer_init(&writer, 16);

    assert(success);
    assert(writer.data != NULL);
    assert(writer.capacity == 16);
    assert(writer.offset == 0);

    writer_free(&writer);

    assert(writer.data == NULL);
    assert(writer.capacity == 0);
    assert(writer.offset == 0);



    return 0;
}
