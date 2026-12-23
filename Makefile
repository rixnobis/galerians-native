CXX ?= g++
CXXFLAGS ?= -O2 -g
# The guest's arithmetic wraps, and its memory is read at whatever width the code asks for.
CXXFLAGS += -Isrc -std=c++20 -Wall -Wextra -fPIC -fwrapv -fno-strict-aliasing

SRCS := src/runtime.cpp $(sort $(wildcard src/functions/*.cpp))
OBJS := $(SRCS:src/%.cpp=build/%.o)

all: build/libgalerians.so

build/libgalerians.so: $(OBJS)
	$(CXX) -shared -o $@.new $^
	mv $@.new $@

build/%.o: src/%.cpp src/guest.h src/registry.h src/game.h src/ported.h Makefile
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Those that work in the GTE.
$(patsubst src/%.cpp,build/%.o,$(shell grep -l 'gte\.h' $(SRCS))): src/gte.h

clean:
	rm -rf build

.PHONY: all clean
