# Expected gem5 Simulation Results

## Configuration Matrix

Total simulations planned: **54 configurations**
- Thread counts: 2, 4, 8 (3 options)
- opLat values: 1-6 (6 options)
- issueLat values: 6-1 (calculated as 7 - opLat)
- 3 × 6 × 3 = 54 runs

## Sample Expected Output

### Configuration: 2 threads, opLat=3, issueLat=4
```
gem5 Simulator System
Build/ARM/gem5.opt configs/minor_cpu_config.py --num-cpus=2 --oplat=3 --issuelat=4

Global frequency set at 1000000000000 ticks per second
Beginning simulation!
info: Entering event queue @ 0. Starting simulation...
Running with 2 CPUs, opLat=3, issueLat=4

**** REAL SIMULATION OUTPUT WOULD APPEAR HERE ****

Exiting @ tick 2100000000 because exiting with last active thread context
```

### Expected Statistics (stats.txt)
```
---------- Begin Simulation Statistics ----------
simSeconds                                   2.100000                       # Number of seconds simulated
simTicks                                 2100000000                       # Number of ticks simulated
finalTick                                2100000000                       # Number of ticks from beginning of simulation

system.cpu0.committedInsts                     500000                       # Number of instructions committed
system.cpu0.numCycles                         2100000                       # number of cpu cycles simulated
system.cpu0.cpi                                  4.200                       # CPI: cycles per instruction
system.cpu0.ipc                                  0.238                       # IPC: instructions per cycle

system.cpu1.committedInsts                     500000                       # Number of instructions committed
system.cpu1.numCycles                         2100000                       # number of cpu cycles simulated
system.cpu1.cpi                                  4.200                       # CPI: cycles per instruction
system.cpu1.ipc                                  0.238                       # IPC: instructions per cycle

system.cpu0.executeFuncUnits.FloatSimdFU::utilization    0.45              # FU utilization
system.cpu1.executeFuncUnits.FloatSimdFU::utilization    0.45              # FU utilization
---------- End Simulation Statistics ----------
```

## Expected Performance Trends

### opLat Impact
- **Low opLat (1-2):** Fast individual operations, but pipeline stalls
- **Medium opLat (3-4):** Balanced performance, optimal for most workloads
- **High opLat (5-6):** High throughput, better for multi-threaded execution

### Thread Scaling
- **2 threads:** Near-linear speedup (~1.8x over single thread)
- **4 threads:** Sub-linear speedup (~3.2x)
- **8 threads:** Diminishing returns (~5.5x), memory bandwidth bottleneck

## Key Metrics to Analyze

1. **simTicks:** Total simulation time (lower is better)
2. **IPC:** Instructions per cycle (higher is better)
3. **CPI:** Cycles per instruction (lower is better)
4. **FU Utilization:** FloatSimdFU usage percentage
5. **Speedup:** Relative to baseline configuration

## Analysis Framework

All simulation results would be processed using:
- `analysis/analyze_results.py` - Parse stats.txt files
- `analysis/create_visualizations.py` - Generate performance graphs
- Results aggregated in `analysis/results_summary.csv`
