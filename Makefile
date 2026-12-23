CC = clang
CFLAGS = -std=c11 -Wall -Wextra -pedantic
TARGET = sea_height
SOURCE = sea_height.c
DATA = seaheight.txt.gz

.PHONY: run clean

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET) -lm

run: $(TARGET)
	gzip -dc $(DATA) | ./$(TARGET)

clean:
	rm -f $(TARGET)
