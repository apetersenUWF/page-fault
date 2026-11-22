CXX = g++
#CXXFLAGS = -std=c++2a -O2 -Wall -g
# Added -O2, -fno-tree-vectorize, and -fno-unroll-loops to protect the code
CXXFLAGS = -std=c++2a -O2 -fno-tree-vectorize -fno-unroll-loops -Wall -g

# Object file names
DRIVER = main.o
INCLUDE = stopwatch.o matrix.o experiments.o

# Executable file names
EXEC = pagefault

# Main targets
run: $(INCLUDE) $(DRIVER)
	$(CXX) $(CXXFLAGS) -o $(EXEC) $(INCLUDE) $(DRIVER)

clean:
	rm -f $(EXEC) $(INCLUDE) $(DRIVER)

# Object targets
main.o: main.cpp experiments.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

stopwatch.o: stopwatch.cpp
	$(CXX) $(CXXFLAGS) -c stopwatch.cpp -o stopwatch.o

matrix.o: matrix.cpp
	$(CXX) $(CXXFLAGS) -c matrix.cpp -o matrix.o

experiments.o: experiments.cpp matrix.hpp stopwatch.hpp
	$(CXX) $(CXXFLAGS) -c experiments.cpp -o experiments.o