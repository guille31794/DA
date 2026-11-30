CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2

TARGET   = mochila
OBJS     = main.o mochila.o

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

main.o: main.cpp mochila.hpp objeto.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp

mochila.o: mochila.cpp mochila.hpp objeto.hpp
	$(CXX) $(CXXFLAGS) -c mochila.cpp

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)