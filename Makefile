CXX := clang++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude $(shell pkg-config --cflags glfw3 glm)
LDFLAGS := $(shell pkg-config --libs glfw3) -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

SRC_DIR := src
BUILD_DIR := build
BIN_DIR := bin
BIN := $(BIN_DIR)/bone_visualizer

SRC := $(wildcard $(SRC_DIR)/*.cpp)
OBJ := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRC))

all: $(BIN)

run: $(BIN)
	./$(BIN)

$(BIN): $(OBJ) | $(BIN_DIR)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR) $(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all run clean
