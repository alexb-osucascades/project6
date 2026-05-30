# Very, Very Simple File System

## Building

Command line:

* `make` builds `libvvsfs.a` and the `testfs` executable
* `make test` rebuilds what it needs and runs the tests
* `make clean` removes object files
* `make pristine` removes object files `libvvsfs.a` and `testfs`


## Files

* `image.c`: handles opening and closing the disk image file
* `image.h`: declares the image functions and the shared `image_fd`
* `block.c`: handles block reads and writes with `lseek()`, `read()`, and `write()`
* `block.h`: declares the block I/O functions and `BLOCK_SIZE`
* `testfs.c`: holds the test cases for image creation, truncation, and block I/O
* `ctest.h`: beej's lightweight test macros
* `Makefile`: builds the objects `libvvsfs.a` and `testfs`
* `.gitignore`: keeps generated files out of git

## Data

The main shared data item is `image_fd` which stores the file descriptor for
the currently opened disk image

Block I/O uses 4096 byte buffers. Each block number maps to a byte offset with:

`offset = block_num * 4096`

## Functions

* `main()`
  * `test_image_open_creates_file()`: checks that `image_open()` creates the image and saves the descriptor
  * `test_image_open_truncates_file()`: checks that truncate mode resets the file back to zero bytes
  * `test_block_round_trip()`: checks that writing and then reading a block gives back the same bytes
  * `test_unwritten_block_reads_as_zeroes()`: checks that unread parts of the image come back as zeroes
* `image_open()`: opens or creates the image file and stores the descriptor in `image_fd`
* `image_close()`: closes the current image file
* `bread()`: seeks to a block and copies its contents into the caller's buffer
* `bwrite()`: seeks to a block and writes one full buffer into the image

