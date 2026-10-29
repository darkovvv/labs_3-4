CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic
all: parent child

parent child: %: %.cpp channel.h common.h io.h
	$(CXX) $(CXXFLAGS) $< -pthread -lrt -o $@

clean:
	rm -f parent child
