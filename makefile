CXX = g++
BREW_PREFIX := $(shell brew --prefix)
CPPFLAGS = -std=c++17 -Wall -I$(BREW_PREFIX)/include -L$(BREW_PREFIX)/lib -lzim -llexbor
CXX_SRCS := main.cpp
OBJECTS = $(CXX_SRCS:.cpp=.o)
EXECUTABLE = fatZimReader

.PHONY: all clean
.SILENT: all clean

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CPPFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)
