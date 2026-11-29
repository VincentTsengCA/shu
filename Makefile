# Makefile #
# Shu Programming Lanaguage By Vincent Tseng #

CXX = g++
TARGET = bin/shu
SRC = shu.cpp

.PHONY: all

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(SRC) -o $(TARGET)
