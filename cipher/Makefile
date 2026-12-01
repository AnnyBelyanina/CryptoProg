.PHONY: all clean

CXX = g++
CXXFLAGS = -Wall -std=c++11
LDFLAGS = -lcrypto++

all: cipher

cipher: cipher.cpp
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) -o $@

clean:
	rm -f cipher
