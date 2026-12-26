CXX = g++-14


SRC_DIR = src
INCL_DIR = src

BUILD_DIR = build

OBJ_DIR = $(BUILD_DIR)/obj
#DEP_DIR = $(BUILD_DIR)/dep
DEP_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin

CXXFLAGS = -MMD -Wall -Wextra -std=c++23 -I$(INCL_DIR) $(shell pkg-config --cflags)

LIBS = $(shell pkg-config --libs sdl3)

LDFLAGS = $(LIBS)


SRC := $(shell find $(SRC_DIR) -name '*.cpp')
OBJ := $(SRC:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEP := $(OBJ:$(OBJ_DIR)/%.o=$(DEP_DIR)/%.d)

TARGET := build/bin/nest



.PHONY: all clean run rebuild
.NOTPARALLEL: rebuild

all : $(TARGET)


run : $(TARGET)
	./$(TARGET)


$(TARGET) : $(OBJ)
	@mkdir -p $(dir $@)
	$(CXX) -o $@ $^ $(LDFLAGS)

-include $(DEP)

$(OBJ_DIR)/%.o : $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@mkdir -p $(DEP_DIR)/$(dir $*)
	$(CXX) $(CXXFLAGS) -MMD -MP -MF $(DEP_DIR)/$*.d -c $< -o $@




clean :
	rm -rf build


rebuild : clean all
