CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
TARGET    = option_pricing
SRC       = main.cpp black_scholes.cpp

$(TARGET): $(SRC) black_scholes.hpp
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

test: $(TARGET)
	./$(TARGET) selftest

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: test clean
