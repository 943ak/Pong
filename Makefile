CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
LIBS = -lsfml-graphics -lsfml-window -lsfml-system
TARGET = pong

all: $(TARGET)

$(TARGET): src/pong.cpp
	$(CXX) $(CXXFLAGS) src/pong.cpp -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
