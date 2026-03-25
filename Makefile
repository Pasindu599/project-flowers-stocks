CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -pedantic
SRCS := main.cpp Exchange.cpp OrderBookSide.cpp
OBJS := $(SRCS:.cpp=.o)
TARGET := flowers_stocks

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)
