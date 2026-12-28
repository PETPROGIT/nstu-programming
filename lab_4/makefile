CXX      = g++
CXXFLAGS = -std=c++20 -pthread -Wall -Wextra

TARGETS = data_race philosophers students

all: $(TARGETS)

data_race: data_race.cpp $(wildcard include/*.hpp)
	$(CXX) $(CXXFLAGS) $< -o $@

philosophers: philosophers.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

students: students.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)