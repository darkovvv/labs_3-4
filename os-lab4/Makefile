CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic
HEADERS = menu.h contract.h numbers.h io.h
all: linked dynamic first.so second.so

first.so second.so: %.so: %.cpp contract.h
	$(CXX) $(CXXFLAGS) -fPIC -shared $< -o $@ -lm

linked: linked.cpp $(HEADERS) first.so
	$(CXX) $(CXXFLAGS) $< -L. -l:first.so -Wl,-rpath,'$$ORIGIN' -o $@

dynamic: dynamic.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $< -ldl -o $@

clean:
	rm -f linked dynamic first.so second.so
