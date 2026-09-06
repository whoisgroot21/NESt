CXX = g++

SRC_DIR = src
INCL_DIR = src

CXXFLAGS = -MMD -Wall -Wextra -std=c++20 -I$(INCL_DIR) $(shell sdl2-config --cflags)

LIBS = $(shell sdl2-config --libs)

LDFLAGS = $(LIBS)


SRC = $(shell find src -name *.cpp)
OBJ := $(SRC:src/%.cpp=build/obj/%.o)
DEP := $(OBJ:build/obj/%.o=build/dep/%.d)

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

build/obj/%.o : src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $^ -o $@




clean :
	rm -rf build


rebuild : clean all