CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g

all: ranger_selection

ranger_selection: main.o Studentapplicant.o
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp Studentapplicant.h Comparators.h
	$(CXX) $(CXXFLAGS) $< -c -o $@

Studentapplicant.o: Studentapplicant.cpp Studentapplicant.h
	$(CXX) $(CXXFLAGS) $< -c -o $@

print: ranger_selection
	./ranger_selection

clean:
	rm -f *.o ranger_selection
