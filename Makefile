CC = gcc
CFLAGS = -Wall -Wextra
LIBS = -lSDL2 -lSDL2main -lm
TARGET = solar.exe

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c $(LIBS)

clean:
	del $(TARGET)