# ==========================================
# Compiler configuration
# ==========================================
# compile for x86 by default.
# else run "make ARCH=arm64
ARCH 	?= x86
GDB		?= gdb

ifeq ($(ARCH),x86)
    CXX := g++
	GDB := gdb
else ifeq ($(ARCH),arm64)
    CXX := aarch64-linux-gnu-g++
	GDB := gdb-multiarch
else
    $(error Unsupported architecture: $(ARCH))
endif

CXXFLAGS    	:= -Wall -Wextra -std=c++20
DEBUG_FLAGS 	:= -g -O0
INCLUDE_DIR 	:= inc
CXXFLAGS 		+= -I$(INCLUDE_DIR)

BUILD_DIR   	:= build/$(ARCH)
TARGET_NAME  	:= main
TARGET			:=$(BUILD_DIR)/$(TARGET_NAME)

SRCS        	:= $(wildcard src/*.cpp)
OBJS        	:= $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS 			:= $(OBJS:.o=.d)

# External libraries (for future commits)
LDFLAGS 	:= -lcurl
LDLIBS 		:= -lcurl

.PHONY: all clean debug run

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "Linking $(ARCH) executable..."
	@$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)
	@echo "Built app in $(TARGET) for $(ARCH)!"
	@echo " "

$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	@echo "Compiling $< for $(ARCH)..."
	@$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) -c $< -o $@
	@echo "Compilation completed!"
	@echo " "

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

clean:
	@echo "Removing all objects..."
	@rm -rf $(BUILD_DIR) $(TARGET)
	@echo "Removed all parts!"

debug: $(TARGET)
	@echo "Starting GDB for $(ARCH)..."
	$(GDB) $(TARGET)

run: 
	@echo "Running app..."
	@$(TARGET)