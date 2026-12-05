TARGET   = lox.exe

CXX      ?= g++
CXXFLAGS ?= -static -std=c++20 -Wall -Wextra -Ilib 

SRCS = $(wildcard *.cpp) $(wildcard src/*.cpp)
OBJS = $(SRCS:.cpp=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

ifeq ($(OS),Windows_NT)
    CLEAN_CMD = del /Q /F *.o src\*.o $(TARGET) 2>nul
else
    CLEAN_CMD = rm -f $(OBJS) $(TARGET)
endif

clean:
	-$(CLEAN_CMD)