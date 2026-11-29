# Makefile #
# Shu Programming Lanaguage By Vincent Tseng #

CXX = g++
CXXFLAGS = -Isrc
TARGET = bin/shu
SRC = src/shu.cpp

.PHONY: all

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)
