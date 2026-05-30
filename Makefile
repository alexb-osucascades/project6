CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic
AR = ar
ARFLAGS = rcs

LIBRARY = libvvsfs.a
LIB_OBJS = image.o block.o
TEST_OBJS = testfs.o

.PHONY: all test clean pristine

all: testfs

$(LIBRARY): $(LIB_OBJS)
	$(AR) $(ARFLAGS) $@ $(LIB_OBJS)

image.o: image.c image.h
	$(CC) $(CFLAGS) -c image.c

block.o: block.c block.h image.h
	$(CC) $(CFLAGS) -c block.c

testfs.o: testfs.c block.h image.h ctest.h
	$(CC) $(CFLAGS) -DCTEST_ENABLE -c testfs.c

testfs: $(LIBRARY) $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $@ $(TEST_OBJS) $(LIBRARY)

test: testfs
	./testfs

clean:
	rm -f *.o

pristine: clean
	rm -f testfs *.a
