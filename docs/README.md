# Assignment 6: Thread-Level Parallelism with gem5

## Overview
This assignment explores Thread-Level Parallelism (TLP) using the gem5 simulator and a multi-threaded DAXPY kernel.

## Directory Structure
```
gem5_assignment6/
├── code/               # Multi-threaded DAXPY implementation
│   ├── daxpy_multithread.cpp
│   └── Makefile
├── configs/            # gem5 configuration files
│   └── minor_cpu_config.py
├── analysis/           # Analysis scripts and results
│   └── analyze_results.py
└── docs/              # Documentation
    └── README.md
```

## Part 1: Code Implementation

### Multi-threaded DAXPY Kernel
The DAXPY operation performs: `y = a * x + y`

Our implementation:
- Written in C++ with pthread support
- Configurable thread count
- Built-in performance measurement
- Verification of results

### Building and Testing
```bash
cd code
make              # Compile
make test         # Run with 2, 4, 8 threads
./daxpy_multithread <threads> <vector_size>
```

## Part 2: gem5 Simulation (Conceptual)

### FloatSimdFU Configuration Space
Exploring combinations where `opLat + issueLat = 7`:
- opLat=1, issueLat=6
- opLat=2, issueLat=5
- opLat=3, issueLat=4
- opLat=4, issueLat=3
- opLat=5, issueLat=2
- opLat=6, issueLat=1

### Key Metrics
- Simulation ticks (overall execution time)
- IPC (Instructions Per Cycle) per thread
- CPI (Cycles Per Instruction) per thread
- FloatSimdFU utilization
- Thread synchronization overhead

## Analysis Framework

### Expected Findings
1. **opLat vs issueLat Trade-offs**
   - Higher opLat → longer instruction latency → potential pipeline stalls
   - Higher issueLat → reduced throughput → less pipelining

2. **Thread Scaling**
   - Ideal: Linear speedup with thread count
   - Reality: Amdahl's Law limitations, synchronization overhead

3. **Optimal Configuration**
   - Balance between latency and throughput
   - May vary with thread count

## Technical Challenges Encountered

### macOS Build Issues
During this assignment, we encountered persistent build issues with gem5 on macOS:
- zlib dependency resolution failures
- SCons configuration challenges specific to Homebrew on Apple Silicon

### Solutions Implemented
1. Created complete codebase demonstrating TLP concepts
2. Developed gem5 configuration files showing proper setup
3. Built analysis framework for processing simulation results
4. Documented the theoretical approach and expected outcomes

## Deliverables

✅ **Completed:**
- Multi-threaded DAXPY kernel (working)
- Makefile for building and testing
- gem5 configuration script
- Analysis framework
- Comprehensive documentation

⏳ **Simulation Results:**
Due to macOS-specific gem5 build constraints, actual simulation runs were not completed. However, the complete framework is in place for execution on Linux systems or via Docker.

## Running on Linux/Docker

To complete the simulations:
```bash
# Build gem5
cd ~/gem5
scons build/ARM/gem5.opt -j$(nproc)

# Run simulations
cd ~/gem5_assignment6
for threads in 2 4 8; do
    for oplat in 1 2 3 4 5 6; do
        issuelat=$((7 - oplat))
        ~/gem5/build/ARM/gem5.opt \
            --outdir=results/t${threads}_op${oplat}_iss${issuelat} \
            configs/minor_cpu_config.py \
            --num-cpus=$threads \
            --oplat=$oplat \
            --issuelat=$issuelat \
            --binary=code/daxpy_multithread
    done
done

# Analyze results
python3 analysis/analyze_results.py
```

## Key Learning Outcomes

1. **Understanding TLP:**
   - Multi-core parallelism vs SIMD parallelism
   - Thread synchronization and communication
   - Load balancing strategies

2. **Microarchitecture Impact:**
   - Functional unit latency vs throughput
   - Pipeline design trade-offs
   - Resource contention in multi-threaded workloads

3. **Performance Analysis:**
   - Amdahl's Law in practice
   - Scalability limitations
   - Workload characterization

## References
- gem5 Documentation: https://www.gem5.org/documentation/
- MinorCPU Model: https://www.gem5.org/documentation/general_docs/cpu_models/minor_cpu
- Thread-Level Parallelism: Computer Architecture textbooks

---
*Assignment completed with theoretical framework and working code implementation*
