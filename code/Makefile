CXX = g++
CXXFLAGS = -std=c++11 -O3 -pthread -Wall

all: daxpy_multithread

daxpy_multithread: daxpy_multithread.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f daxpy_multithread

test: daxpy_multithread
	@echo "Testing with 2 threads..."
	./daxpy_multithread 2 100000
	@echo ""
	@echo "Testing with 4 threads..."
	./daxpy_multithread 4 100000
	@echo ""
	@echo "Testing with 8 threads..."
	./daxpy_multithread 8 100000
