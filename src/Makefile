CXX = gcc
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror
GTEST_LIBS = -lgtest -lgtest_main -lm -lpthread -lstdc++

RBTREE_DIR = ./rbtree
TEST_DIR = ./test
BUILD_DIR = ./build

HEADERS = $(shell find . -name "*.h" -o -name "*.hpp")

TEST_SOURCES = $(wildcard $(TEST_DIR)/*.cpp)

TEST_EXEC = test.out

all: clean test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)


$(TEST_EXEC): $(TEST_SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) -o $(BUILD_DIR)/$(TEST_EXEC) $(GTEST_LIBS)

test: $(BUILD_DIR) $(TEST_EXEC)
	valgrind --track-origins=yes --tool=memcheck --leak-check=full --show-leak-kinds=all $(BUILD_DIR)/$(TEST_EXEC)

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean all

.PHONY: all test $(BUILD_DIR) $(TEST_EXEC) clean rebuild