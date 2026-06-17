# Override with: make CXX=clang++
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS  :=

BUILD_DIR := build
SRC_DIR   := src
TEST_DIR  := tests
GTEST_DIR := googletest

SRCS      := $(wildcard $(SRC_DIR)/*.cpp)
OBJS      := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
LIB_OBJS  := $(filter-out $(BUILD_DIR)/main.o, $(OBJS))
TARGET    := $(BUILD_DIR)/app

TEST_SRCS := $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJS := $(TEST_SRCS:$(TEST_DIR)/%.cpp=$(BUILD_DIR)/%.o)
TEST_BIN  := $(BUILD_DIR)/run_tests

.PHONY: all clean test setup-gtest compdb

all: setup-gtest $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# --- Google Test ---
setup-gtest:
	@if [ ! -d "$(GTEST_DIR)" ]; then \
		echo "Downloading Google Test..."; \
		git clone --depth 1 https://github.com/google/googletest.git $(GTEST_DIR); \
	fi

GTEST_HEADERS := $(GTEST_DIR)/googletest/include/gtest/gtest.h
GTEST_LIB     := $(BUILD_DIR)/libgtest.a
GTEST_MAIN_LIB := $(BUILD_DIR)/libgtest_main.a

$(GTEST_LIB) $(GTEST_MAIN_LIB): setup-gtest
	$(CXX) $(CXXFLAGS) -I$(GTEST_DIR)/googletest/include \
		-I$(GTEST_DIR)/googletest -I$(GTEST_DIR)/googlemock/include \
		-I$(GTEST_DIR)/googlemock -c $(GTEST_DIR)/googletest/src/gtest-all.cc \
		-o $(BUILD_DIR)/gtest-all.o
	$(CXX) $(CXXFLAGS) -I$(GTEST_DIR)/googletest/include \
		-I$(GTEST_DIR)/googletest -I$(GTEST_DIR)/googlemock/include \
		-I$(GTEST_DIR)/googlemock -c $(GTEST_DIR)/googletest/src/gtest_main.cc \
		-o $(BUILD_DIR)/gtest_main.o
	ar rcs $(GTEST_LIB) $(BUILD_DIR)/gtest-all.o
	ar rcs $(GTEST_MAIN_LIB) $(BUILD_DIR)/gtest-all.o $(BUILD_DIR)/gtest_main.o

# --- Main executable ---
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -I$(GTEST_DIR)/googletest/include -I$(GTEST_DIR)/googlemock/include -c $< -o $@

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

# --- Tests ---
$(BUILD_DIR)/%.o: $(TEST_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -I$(GTEST_DIR)/googletest/include \
		-I$(GTEST_DIR)/googlemock/include -c $< -o $@

$(TEST_BIN): $(TEST_OBJS) $(LIB_OBJS) $(GTEST_MAIN_LIB)
	$(CXX) $(TEST_OBJS) $(LIB_OBJS) $(GTEST_MAIN_LIB) -o $@ -lpthread

test: setup-gtest $(TEST_BIN)
	./$(TEST_BIN)

# --- Compilation Database (clangd LSP) ---
compdb:
	@CXX='$(CXX)' CXXFLAGS='$(CXXFLAGS)' BUILD_DIR='$(BUILD_DIR)' \
	  SRC_DIR='$(SRC_DIR)' TEST_DIR='$(TEST_DIR)' GTEST_DIR='$(GTEST_DIR)' \
	  python3 tools/gen_compdb.py

# --- Utility ---
run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) compile_commands.json

deepclean: clean
	rm -rf $(GTEST_DIR)