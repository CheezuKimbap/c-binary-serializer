#include "binary_reader.h"
#include "binary_writer.h"
#include <assert.h>
#include <string.h>

static void test_u8(void)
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
static void test_u16(void)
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

static void test_u32(void)
{
    const uint32_t expected[] = {
        0, 255, 256, 65536, UINT32_C(0x80000000), UINT32_MAX
    };
    const uint8_t expected_bytes[] = {
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0xFF,
        0x00, 0x00, 0x01, 0x00,
        0x00, 0x01, 0x00, 0x00,
        0x80, 0x00, 0x00, 0x00,
        0xFF, 0xFF, 0xFF, 0xFF
    };
    uint8_t buffer[sizeof(expected_bytes)];
    BinaryWriter writer = { .data = buffer, .capacity = sizeof(buffer), .offset = 0 };
    const size_t count = sizeof(expected) / sizeof(expected[0]);

    for (size_t i = 0; i < count; i++)
    {
        bool success = writer_write_u32(&writer, expected[i]);
        assert(success);
        assert(writer.offset == (i + 1) * 4);
    }
    assert(memcmp(buffer, expected_bytes, sizeof(buffer)) == 0);

    bool success = writer_write_u32(&writer, 100);
    assert(!success);
    assert(writer.offset == sizeof(buffer));
    assert(memcmp(buffer, expected_bytes, sizeof(buffer)) == 0);

    BinaryReader reader = { .data = buffer, .size = writer.offset, .offset = 0 };
    uint32_t decoded = 0;
    for (size_t i = 0; i < count; i++)
    {
        success = reader_read_u32(&reader, &decoded);
        assert(success);
        assert(decoded == expected[i]);
        assert(reader.offset == (i + 1) * 4);
    }
    success = reader_read_u32(&reader, &decoded);
    assert(!success);
    assert(reader.offset == sizeof(buffer));
    assert(decoded == UINT32_MAX);
    printf("All uint32_t tests passed!\n");
}

static void test_u64(void)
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

void test_dynamic_writer(void)
{
    BinaryWriter writer = {0};

    bool success = writer_init(&writer, 4);
    assert(success);

    assert(writer.capacity == 4);
    assert(writer.offset == 0);

    uint32_t expected[] = {
        100, 5000, 10000, 20000, 50000
    };

    size_t expected_capacity[] = {
        4, 8, 16, 16, 32
    };

    size_t count = sizeof(expected) / sizeof(expected[0]);

    // Test automatic buffer growth
    for (size_t i = 0; i < count; i++)
    {
        success = writer_write_u32(&writer, expected[i]);

        assert(success);
        assert(writer.offset == (i + 1) * 4);
        assert(writer.capacity == expected_capacity[i]);

        printf("Write: %" PRIu32
               " | Offset: %zu | Capacity: %zu\n",
               expected[i],
               writer.offset,
               writer.capacity);
    }

    // Verify that existing data survived reallocation
    BinaryReader reader = {
        .data = writer.data,
        .size = writer.offset,
        .offset = 0
    };

    uint32_t decoded = 0;

    for (size_t i = 0; i < count; i++)
    {
        success = reader_read_u32(&reader, &decoded);

        assert(success);
        assert(decoded == expected[i]);

        printf("Decoded: %" PRIu32 "\n", decoded);
    }

    assert(reader.offset == writer.offset);

    // Test reading beyond available data
    success = reader_read_u32(&reader, &decoded);

    assert(!success);
    assert(decoded == 50000);

    // Release allocated memory
    writer_free(&writer);

    assert(writer.data == NULL);
    assert(writer.capacity == 0);
    assert(writer.offset == 0);

    printf("Dynamic writer tests passed!\n");
}

void test_bytes(void)
{
    BinaryWriter writer;

    bool success = writer_init(&writer, 4);
    assert(success);

    uint8_t input[] = {10, 20, 30, 40, 50, 60};

    // Test 1: Write raw bytes
    success = writer_write_bytes(&writer, input, sizeof(input));
    assert(success);
    assert(writer.offset == 6);
    assert(writer.capacity >= 6);

    // Test 2: Verify serialized bytes
    assert(memcmp(writer.data, input, sizeof(input)) == 0);

    // Test 3: Write another set of bytes
    uint8_t extra[] = {70, 80};

    success = writer_write_bytes(&writer, extra, sizeof(extra));
    assert(success);
    assert(writer.offset == 8);

    BinaryReader reader = {
        .data = writer.data,
        .size = writer.offset,
        .offset = 0
    };

    // Test 4: Read first 6 bytes
    uint8_t output[6];

    success = reader_read_bytes(&reader, output, sizeof(output));
    assert(success);
    assert(reader.offset == 6);
    assert(memcmp(input, output, sizeof(input)) == 0);

    // Test 5: Read remaining 2 bytes
    uint8_t remaining[2];

    success = reader_read_bytes(&reader, remaining, 2);
    assert(success);
    assert(reader.offset == 8);
    assert(remaining[0] == 70);
    assert(remaining[1] == 80);

    // Test 6: Read beyond available data
    success = reader_read_bytes(&reader, remaining, 1);
    assert(!success);
    assert(reader.offset == 8);
    assert(remaining[0] == 70);

    // Test 7: Zero-length read and write
    success = reader_read_bytes(&reader, NULL, 0);
    assert(success);
    assert(reader.offset == 8);

    success = writer_write_bytes(&writer, NULL, 0);
    assert(success);
    assert(writer.offset == 8);

    // Test 8: Invalid pointers
    reader.offset = 0;

    success = reader_read_bytes(&reader, NULL, 1);
    assert(!success);
    assert(reader.offset == 0);

    success = writer_write_bytes(&writer, NULL, 1);
    assert(!success);
    assert(writer.offset == 8);

    writer_free(&writer);

    printf("Raw byte tests passed!\n");
}
int main(void)
{
    // test_u8();
    // test_u16();
    // test_u32();
    // test_u64();
    // test_dynamic_writer();
    test_bytes();
    return 0;
}
