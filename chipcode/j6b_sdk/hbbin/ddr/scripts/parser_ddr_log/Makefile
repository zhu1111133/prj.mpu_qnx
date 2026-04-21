# Define compiler
CC=gcc

# Define compiler flags
CFLAGS=-Wall -Wextra -O2

# Define the executable file name
TARGET=parser_raw_bin

# Default target
all: $(TARGET)

# Link the object files into the executable
$(TARGET): parser_raw_bin.o
	$(CC) $(CFLAGS) parser_raw_bin.o -o $(TARGET)

# Compile the main.c file into an object file
parser_raw_bin.o: parser_raw_bin.c
	$(CC) $(CFLAGS) -c parser_raw_bin.c

# Clean target to remove build artifacts
clean:
	rm -f $(TARGET) *.o

# Phony targets
.PHONY: all clean