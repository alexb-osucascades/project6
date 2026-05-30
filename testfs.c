#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "block.h"
#include "ctest.h"
#include "image.h"

#define TEST_IMAGE "testfs.img"

void remove_test_image(void)
{
    unlink(TEST_IMAGE);
}

void test_image_open_creates_file(void)
{
    struct stat st;

    remove_test_image();

    CTEST_ASSERT(image_open(TEST_IMAGE, 0) >= 0, "image_open() should create the file");
    CTEST_ASSERT(image_fd >= 0, "image_fd should hold the open descriptor");
    CTEST_ASSERT(stat(TEST_IMAGE, &st) == 0, "the image file should exist");
    CTEST_ASSERT(S_ISREG(st.st_mode), "the image file should be a regular file");
    CTEST_ASSERT(image_close() == 0, "image_close() should close the file");

    remove_test_image();
}

void test_image_open_truncates_file(void)
{
    struct stat st;
    unsigned char block[BLOCK_SIZE];

    memset(block, 'A', sizeof(block));
    remove_test_image();

    CTEST_ASSERT(image_open(TEST_IMAGE, 0) >= 0, "the image should open before the write");
    bwrite(0, block);
    CTEST_ASSERT(image_close() == 0, "the image should close after the write");
    CTEST_ASSERT(stat(TEST_IMAGE, &st) == 0, "the image file should stat after the write");
    CTEST_ASSERT(st.st_size == BLOCK_SIZE, "one block write should set the file size");

    CTEST_ASSERT(image_open(TEST_IMAGE, 1) >= 0, "truncate mode should reopen the image");
    CTEST_ASSERT(fstat(image_fd, &st) == 0, "fstat() should work on the reopened image");
    CTEST_ASSERT(st.st_size == 0, "truncate mode should reset the file size");
    CTEST_ASSERT(image_close() == 0, "the image should close after truncation");

    remove_test_image();
}

void test_block_round_trip(void)
{
    unsigned char write_block[BLOCK_SIZE];
    unsigned char read_block[BLOCK_SIZE];
    size_t i;

    for (i = 0; i < BLOCK_SIZE; i++) {
        write_block[i] = (unsigned char)(i % 251);
    }

    memset(read_block, 0, sizeof(read_block));
    remove_test_image();

    CTEST_ASSERT(image_open(TEST_IMAGE, 1) >= 0, "the image should open for the block test");
    bwrite(7, write_block);
    CTEST_ASSERT(bread(7, read_block) == read_block, "bread() should return the same buffer");
    CTEST_ASSERT(memcmp(write_block, read_block, BLOCK_SIZE) == 0,
                 "bread() should return the bytes that bwrite() stored");
    CTEST_ASSERT(image_close() == 0, "the image should close after the round trip");

    remove_test_image();
}

void test_unwritten_block_reads_as_zeroes(void)
{
    unsigned char block[BLOCK_SIZE];
    size_t i;

    memset(block, 0xFF, sizeof(block));
    remove_test_image();

    CTEST_ASSERT(image_open(TEST_IMAGE, 1) >= 0, "the image should open for the zero read test");
    CTEST_ASSERT(bread(3, block) == block, "bread() should handle reads past EOF");

    for (i = 0; i < BLOCK_SIZE; i++) {
        if (block[i] != 0) {
            CTEST_ASSERT(0, "an unwritten block should read back as zeroes");
            break;
        }
    }

    if (i == BLOCK_SIZE) {
        CTEST_ASSERT(1, "an unwritten block should read back as zeroes");
    }

    CTEST_ASSERT(image_close() == 0, "the image should close after the zero read test");

    remove_test_image();
}

int main(void)
{
    CTEST_VERBOSE(1);

    test_image_open_creates_file();
    test_image_open_truncates_file();
    test_block_round_trip();
    test_unwritten_block_reads_as_zeroes();

    CTEST_RESULTS();
    CTEST_EXIT();
}
