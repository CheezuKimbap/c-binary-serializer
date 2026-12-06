#include "binary_codec.h"
#include "binary_reader.h"
#include "binary_writer.h"
#include <assert.h>

void Test32(){
    uint8_t buffer[12];

    BinaryWriter writer = {
        .data = buffer,
        .capacity = sizeof(buffer),
        .offset = 0
    };

    bool success;

    success = writer_write_u32(&writer, 100);
    assert(success == true);

    success = writer_write_u32(&writer, 5000);
    assert(success == true);

    success = writer_write_u32(&writer, 10000);
    assert(success == true);

    success = writer_write_u32(&writer, 20000);
    assert(success == false);

    BinaryReader reader = {
        .data = writer.data,
        .size = writer.offset,
        .offset = 0
    };

    uint32_t decoded;

    while (reader_read_u32(&reader, &decoded))
    {
        printf("Decoded: %" PRIu32 "\n", decoded);
    }

    assert(reader.offset == writer.offset);

}

void test_u8(void)
{
    uint8_t buffer[5];

    BinaryWriter writer = {
        .data = buffer,
        .capacity = sizeof(buffer),
        .offset = 0
    };

    uint8_t expected[] = {0, 10, 128, 254, 255};
    bool success;

    // Test serialization
    for (size_t i = 0; i < sizeof(expected); i++)
    {
        success = writer_write_u8(&writer, expected[i]);

        assert(success);
        assert(writer.offset == i + 1);
        assert(buffer[i] == expected[i]);
    }

    // Test writing to a full buffer
    success = writer_write_u8(&writer, 50);

    assert(!success);
    assert(writer.offset == 5);

    // Initialize reader
    BinaryReader reader = {
        .data = writer.data,
        .size = writer.offset,
        .offset = 0
    };

    // Test deserialization
    uint8_t decoded = 0;

    for (size_t i = 0; i < sizeof(expected); i++)
    {
        success = reader_read_u8(&reader, &decoded);

        assert(success);
        assert(decoded == expected[i]);
        assert(reader.offset == i + 1);

        printf("Decoded: %" PRIu8 "\n", decoded);
    }

    // Test reading beyond the buffer
    success = reader_read_u8(&reader, &decoded);

    assert(!success);
    assert(reader.offset == 5);
    assert(decoded == 255);

    printf("All uint8_t tests passed!\n");
}
void test_u16(void)
{
    uint8_t buffer[12];

    BinaryWriter writer = {
        .data = buffer,
        .capacity = sizeof(buffer),
        .offset = 0
    };

    uint16_t expected[] = {
        0, 255, 256, 4500, 32768, 65535
    };

    size_t count = sizeof(expected) / sizeof(expected[0]);
    bool success;

    // Test serialization
    for (size_t i = 0; i < count; i++)
    {
        success = writer_write_u16(&writer, expected[i]);

        assert(success);
        assert(writer.offset == (i + 1) * 2);
    }

    // Verify big-endian byte order
    uint8_t expected_bytes[] = {
        0x00, 0x00,
        0x00, 0xFF,
        0x01, 0x00,
        0x11, 0x94,
        0x80, 0x00,
        0xFF, 0xFF
    };

    for (size_t i = 0; i < sizeof(expected_bytes); i++)
    {
        assert(buffer[i] == expected_bytes[i]);
    }

    // Test writing to a full buffer
    success = writer_write_u16(&writer, 100);

    assert(!success);
    assert(writer.offset == 12);

    // Initialize reader
    BinaryReader reader = {
        .data = writer.data,
        .size = writer.offset,
        .offset = 0
    };

    uint16_t decoded = 0;

    // Test deserialization
    for (size_t i = 0; i < count; i++)
    {
        success = reader_read_u16(&reader, &decoded);

        assert(success);
        assert(decoded == expected[i]);
        assert(reader.offset == (i + 1) * 2);

        printf("Decoded: %" PRIu16 "\n", decoded);
    }

    // Test reading beyond the buffer
    success = reader_read_u16(&reader, &decoded);

    assert(!success);
    assert(reader.offset == 12);
    assert(decoded == 65535);

    printf("All uint16_t tests passed!\n");
}

void test_u64(void)
{
    uint8_t buffer[48];

    BinaryWriter writer = {
        .data = buffer,
        .capacity = sizeof(buffer),
        .offset = 0
    };

    uint64_t expected[] = {
        0,
        255,
        4294967296ULL,
        0x123456789ABCDEF0ULL,
        0x8000000000000000ULL,
        UINT64_MAX
    };

    size_t count = sizeof(expected) / sizeof(expected[0]);
    bool success;

    // Test serialization
    for (size_t i = 0; i < count; i++)
    {
        success = writer_write_u64(&writer, expected[i]);

        assert(success);
        assert(writer.offset == (i + 1) * 8);
    }

    // Verify big-endian byte order
    uint8_t expected_bytes[] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF,
        0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00,
        0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
        0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
    };

    for (size_t i = 0; i < sizeof(expected_bytes); i++)
    {
        assert(buffer[i] == expected_bytes[i]);
    }

    // Attempt to write to a full buffer
    success = writer_write_u64(&writer, 100);

    assert(!success);
    assert(writer.offset == 48);

    // Verify that the failed write did not corrupt data
    for (size_t i = 0; i < sizeof(expected_bytes); i++)
    {
        assert(buffer[i] == expected_bytes[i]);
    }

    BinaryReader reader = {
        .data = writer.data,
        .size = writer.offset,
        .offset = 0
    };

    uint64_t decoded = 0;

    // Test deserialization
    for (size_t i = 0; i < count; i++)
    {
        success = reader_read_u64(&reader, &decoded);

        assert(success);
        assert(decoded == expected[i]);
        assert(reader.offset == (i + 1) * 8);

        printf("Decoded: %" PRIu64 "\n", decoded);
    }

    // Attempt to read beyond the buffer
    success = reader_read_u64(&reader, &decoded);

    assert(!success);
    assert(reader.offset == 48);
    assert(decoded == UINT64_MAX);

    printf("All uint64_t tests passed!\n");
}
int main(void)
{
    // test_u8();
    test_u64();

    return 0;
}