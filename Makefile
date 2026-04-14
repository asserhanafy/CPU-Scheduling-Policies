CXX = g++

all: lab7

lab7: lab7.cpp lab7.h
	$(CXX) lab7.cpp -o lab7

run: lab7
	./lab7

clean:
	rm -f lab7
