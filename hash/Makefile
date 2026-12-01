CXX = g++
CXXFLAGS = -Wall -std=c++11
LDFLAGS = -lcrypto++
TARGET = hash
SRC = hash.cpp

all: $(TARGET)
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
