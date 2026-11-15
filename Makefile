CXX = g++
CC = gcc
CXXFLAGS = -Ilib -std=c++11 -Wall
CFLAGS = -Ilib -Wall

SRC_DIR = src
LIB_DIR = lib
BIN_DIR = bin

TARGET = $(BIN_DIR)/main

CPP_SRCS = $(filter-out $(SRC_DIR)/test.cpp, $(wildcard $(SRC_DIR)/*.cpp))
C_OBJS   = $(patsubst %.c, %.o, $(wildcard $(LIB_DIR)/*.c))

all: $(TARGET)

$(TARGET): $(CPP_SRCS) $(C_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(LIB_DIR)/%.o: $(LIB_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(C_OBJS)

.PHONY: all clean