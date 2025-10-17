CC=gcc
CFLAGS=-Wall
TARGET=huffman_compression
SOURCE=huffman_compression.c

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET) patient_record.txt compressed.txt decompressed.txt

.PHONY: clean
