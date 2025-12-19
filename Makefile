CC = gcc
CFLAGS = -Wall -g -IC:/msys64/mingw64/include/SDL2
LIBS = -LC:/msys64/mingw64/lib -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf -mwindows

all: snake.exe

snake.exe: main.o snake.o 
	$(CC) -o snake.exe main.o snake.o  $(LIBS)

main.o: main.c snake.h 
	$(CC) $(CFLAGS) -c main.c

snake.o: snake.c snake.h
	$(CC) $(CFLAGS) -c snake.c



clean:
	rm -rf *.o snake.exe
