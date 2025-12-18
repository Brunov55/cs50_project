CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

SRC_DIR = .
BUILD_DIR = build
TARGET = pdb_parser

# Source files
SRCS = $(wildcard $(SRC_DIR)/domain/*.cpp) \
       $(wildcard $(SRC_DIR)/io/*.cpp) \
       $(SRC_DIR)/main.cpp

OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

INCLUDES = -I$(SRC_DIR)

.PHONY: all
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

