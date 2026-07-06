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

# Programas sueltos de experiments/ para verificar hipotesis puntuales
# durante el desarrollo (no forman parte del binario final).
EXPERIMENTS_SRC := $(wildcard experiments/*.cpp)
EXPERIMENTS_BIN := $(patsubst experiments/%.cpp,$(BUILD_DIR)/experiments/%,$(EXPERIMENTS_SRC))

experiments: $(EXPERIMENTS_BIN)

$(BUILD_DIR)/experiments/%: experiments/%.cpp | $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/experiments
	$(CXX) -std=c++17 -Iinclude $< -o $@

# test_load_volume tambien necesita VoxelVolume.cpp, asi que tiene su propia
# regla explicita (no encaja en el patron generico de un solo archivo).
$(BUILD_DIR)/experiments/test_load_volume: experiments/test_load_volume.cpp \
                                          src/VoxelVolume.cpp | $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/experiments
	$(CXX) -std=c++17 -Iinclude $^ -o $@

test-load-png: $(BUILD_DIR)/experiments/test_load_png
	./$(BUILD_DIR)/experiments/test_load_png

test-load-volume: $(BUILD_DIR)/experiments/test_load_volume
	./$(BUILD_DIR)/experiments/test_load_volume

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all run experiments clean
