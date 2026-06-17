# Arkanoid Game Makefile

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LDFLAGS = -lSDL2 -lSDL2_ttf -lm

# Source and object files
SOURCES = src/main.cpp src/game.cpp src/paddle.cpp src/ball.cpp src/brick.cpp src/brick_grid.cpp src/physics.cpp src/renderer.cpp
OBJECTS = $(SOURCES:.cpp=.o)
EXECUTABLE = Arkanoid

# Default target
all: $(EXECUTABLE)

# Link executable
$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Compile source files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(EXECUTABLE)

# Run the game
run: $(EXECUTABLE)
	./$(EXECUTABLE)

.PHONY: all clean run
