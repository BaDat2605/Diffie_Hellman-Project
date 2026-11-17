CXX = g++
CC = gcc
CXXFLAGS = -Ilib -std=c++11 -Wall -O2
CFLAGS = -Ilib -Wall

SRC_DIR = src
LIB_DIR = lib
BIN_DIR = bin

TARGET = $(BIN_DIR)/main

CPP_SRCS = $(filter-out $(SRC_DIR)/test.cpp, $(wildcard $(SRC_DIR)/*.cpp))
C_OBJS   = $(patsubst %.c, %.o, $(wildcard $(LIB_DIR)/*.c))
CORE_SRCS = $(filter-out $(SRC_DIR)/main.cpp,$(CPP_SRCS))
TEST_NAMES = test_big_int test_modular_operator test_prng test_rabin_miller
TEST_BINS = $(addprefix $(BIN_DIR)/,$(TEST_NAMES))
TEST_FLAGS = $(CXXFLAGS) -O2 -Isrc

all: $(TARGET)

$(TARGET): $(CPP_SRCS) $(wildcard $(SRC_DIR)/*.h) $(C_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(CPP_SRCS) $(C_OBJS) -o $@

$(LIB_DIR)/%.o: $(LIB_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/test_%: $(SRC_DIR)/test/test_%.cpp $(CORE_SRCS) $(wildcard $(SRC_DIR)/*.h) $(C_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(TEST_FLAGS) $< $(CORE_SRCS) $(C_OBJS) -o $@

test: $(TEST_BINS)
	@set -e; for test_bin in $(TEST_BINS); do ./$$test_bin; done

$(BIN_DIR)/benchmark_safe_prime: $(SRC_DIR)/test/benchmark_safe_prime.cpp $(CORE_SRCS) $(wildcard $(SRC_DIR)/*.h) $(C_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(TEST_FLAGS) $< $(CORE_SRCS) $(C_OBJS) -o $@

clean:
	rm -f $(TARGET) $(TEST_BINS) $(BIN_DIR)/benchmark_safe_prime $(C_OBJS)

.PHONY: all clean test
