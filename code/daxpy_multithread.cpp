#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <cstdlib>

// Daxpy function for each thread
void daxpy_thread(double a, const double* x, double* y, size_t start, size_t end) {
    for (size_t i = start; i < end; i++) {
        y[i] = a * x[i] + y[i];
    }
}

int main(int argc, char* argv[]) {
    const size_t N = (argc > 2) ? std::atoi(argv[2]) : 1000000;
    const double a = 2.5;
    int num_threads = (argc > 1) ? std::atoi(argv[1]) : 4;
    
    std::cout << "=== DAXPY Multi-threaded Benchmark ===" << std::endl;
    std::cout << "Vector size: " << N << std::endl;
    std::cout << "Threads: " << num_threads << std::endl;
    std::cout << "Scalar a: " << a << std::endl;
    
    // Initialize vectors
    std::vector<double> x(N);
    std::vector<double> y(N);
    
    for (size_t i = 0; i < N; i++) {
        x[i] = static_cast<double>(i);
        y[i] = static_cast<double>(i) * 2.0;
    }
    
    // Start timing
    auto start_time = std::chrono::high_resolution_clock::now();
    
    // Create threads
    std::vector<std::thread> threads;
    size_t chunk_size = N / num_threads;
    
    for (int t = 0; t < num_threads; t++) {
        size_t start = t * chunk_size;
        size_t end = (t == num_threads - 1) ? N : (t + 1) * chunk_size;
        threads.emplace_back(daxpy_thread, a, x.data(), y.data(), start, end);
    }
    
    // Join threads
    for (auto& thread : threads) {
        thread.join();
    }
    
    // End timing
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
    
    std::cout << "Execution time: " << duration.count() << " microseconds" << std::endl;
    std::cout << "Performance: " << (N * 2.0 / duration.count()) << " MFLOPS" << std::endl;
    
    // Verify result (spot check)
    std::cout << "Verification: y[0] = " << y[0] << " (expected: " << (a * 0 + 0) << ")" << std::endl;
    std::cout << "Verification: y[100] = " << y[100] << " (expected: " << (a * 100 + 200) << ")" << std::endl;
    
    return 0;
}
