CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

.PHONY: all clean oop oop-run oop-format

all: oop

oop: main

main: src/main.cpp src/list.cpp src/list.h src/subj.h src/subj.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) -o $@ src/main.cpp src/list.cpp src/subj.cpp $(LDLIBS)

oop-run: main
	./main

oop-format:
	clang-format -i src/main.cpp src/list.cpp src/list.h src/subj.cpp src/subj.h

clean:
	rm -f main
