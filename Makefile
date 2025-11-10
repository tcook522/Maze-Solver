CC = gcc
CFLAGS = -Wall -lm -lpthread
TARGET = cyoa_1
SRC = CYOA1.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)