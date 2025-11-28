# Makefile for SHA3-256 Keccak Implementation

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lm

# Object files
SHA3_OBJ = sha3_keccak_complete.o

# Targets
all: demo sha3_test

# Compile SHA3 library
$(SHA3_OBJ): sha3_keccak_complete.c sha3_keccak_complete.h
	$(CC) $(CFLAGS) -c sha3_keccak_complete.c -o $(SHA3_OBJ)

# Demo executable
demo: demo.c $(SHA3_OBJ)
	$(CC) $(CFLAGS) demo.c $(SHA3_OBJ) -o demo $(LDFLAGS)

# Test executable
sha3_test: sha3_test.c $(SHA3_OBJ)
	$(CC) $(CFLAGS) sha3_test.c $(SHA3_OBJ) -o sha3_test $(LDFLAGS)

# Run tests
test: sha3_test
	./sha3_test

# Run demo
run: demo
	./demo

# Clean up
clean:
	rm -f $(SHA3_OBJ) demo sha3_test

# Install dependencies for Flask app
install:
	pip3 install -r requirements.txt

# Run Flask app
flask:
	python3 app.py

.PHONY: all test run clean install flask
