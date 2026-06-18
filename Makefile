CC     = g++
CFLAGS = -Wall -std=c++17
TARGET = spotify_db
SRCS   = main.cpp Track.cpp Database.cpp

all: $(TARGET)

$(TARGET): $(SRCS) Track.h Database.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	del $(TARGET).exe 2>nul || rm -f $(TARGET)

.PHONY: all clean
