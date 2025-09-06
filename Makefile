# Compiler and flags for good practice (enables warnings)
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# The name of the final executable program we want to build
TARGET = receiver

# The source code file needed to build the target
SRCS = receiver.c

# The default rule that runs when you just type 'make'
all: $(TARGET)

# The rule that tells make how to create the target from the source
$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

# A 'clean' rule to remove the compiled files
clean:
	rm -f $(TARGET)

.PHONY: all clean