# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -O2 -std=c++17

# Debug flags
DEBUG_FLAGS = -g -DDEBUG

# Verbose flag for output control
ifdef VERBOSE
	Q :=
else
	Q := @
endif

# Option to enable debug mode
ifdef DEBUG
	CXXFLAGS += $(DEBUG_FLAGS)
endif

# Directories
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

# Target executable
TARGET = $(BIN_DIR)/project

# Source and object files
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))
DEPS = $(OBJS:.o=.d)

# Default target
all: debug

# Debug and Release targets
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)

release: CXXFLAGS += -O3
release: $(TARGET)

# Link object files to create the executable
$(TARGET): $(OBJS)
	$(Q)mkdir -p $(BIN_DIR)
	$(Q)$(CXX) $(CXXFLAGS) -o $@ $^ -luuid

# Compile source files to object files with dependency generation
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(Q)mkdir -p $(OBJ_DIR)
	$(Q)$(CXX) $(CXXFLAGS) -MMD -MP -c -o $@ $<

# Include dependency files
-include $(DEPS)

# Clean up build files
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR) $(TARGET)

# Phony targets
.PHONY: all clean debug release
