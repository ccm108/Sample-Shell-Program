CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -ldl

# Your executable name
TARGET = shell

# Your source file(s)
SRC = main.c

# Shared library name for macOS (.dylib)
LIBNAME = libnameimpl.dylib
LIBSRC = nameimpl.c

all: $(TARGET) $(LIBNAME)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

$(LIBNAME): $(LIBSRC)
	$(CC) -dynamiclib -o $(LIBNAME) $(LIBSRC)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(LIBNAME)
