CXX = g++
TARGET = shu
SRC = shu.cpp

.PHONY: all

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(SRC) -o $(TARGET)
