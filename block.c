#include "block.h"
#include "image.h"

#include <stddef.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

static off_t block_offset(int block_num)
{
    return (off_t)block_num * BLOCK_SIZE;
}

unsigned char *bread(int block_num, unsigned char *block)
{
    ssize_t bytes_read;

    memset(block, 0, BLOCK_SIZE);

    if (lseek(image_fd, block_offset(block_num), SEEK_SET) == (off_t)-1) {
        return NULL;
    }

    bytes_read = read(image_fd, block, BLOCK_SIZE);
    if (bytes_read < 0) {
        return NULL;
    }

    return block;
}

void bwrite(int block_num, unsigned char *block)
{
    size_t total_written = 0;

    if (lseek(image_fd, block_offset(block_num), SEEK_SET) == (off_t)-1) {
        return;
    }

    while (total_written < BLOCK_SIZE) {
        ssize_t bytes_written =
            write(image_fd, block + total_written, BLOCK_SIZE - total_written);

        if (bytes_written <= 0) {
            return;
        }

        total_written += (size_t)bytes_written;
    }
}
