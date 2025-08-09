# Makefile for OpenGL projects

CC = g++
CFLAGS = -Wall -Wextra -std=c++11
LIBS = -lGL -lGLU -lglut

# Default target
all: ball clock main

# Ball simulation
ball: ball.cpp
	$(CC) $(CFLAGS) -o ball ball.cpp $(LIBS)

# Clock program
clock: clock.cpp
	$(CC) $(CFLAGS) -o clock clock.cpp $(LIBS)

# Main program
main: main.cpp
	$(CC) $(CFLAGS) -o main main.cpp $(LIBS)

# Clean compiled files
clean:
	rm -f ball clock main *.o

# Install dependencies (Ubuntu/Debian)
install-deps:
	sudo apt-get update
	sudo apt-get install freeglut3-dev

# Run ball simulation
run-ball: ball
	./ball

# Run clock
run-clock: clock
	./clock

# Run main
run-main: main
	./main

.PHONY: all clean install-deps run-ball run-clock run-main
