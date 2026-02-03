"""
MinorCPU Configuration for TLP Assignment
Explores FloatSimdFU opLat and issueLat combinations
"""

import m5
from m5.objects import *
import argparse

def create_system(num_cpus, oplat, issuelat):
    """Create a multi-core system with MinorCPU"""
    
    # Create the system
    system = System()
    system.clk_domain = SrcClockDomain()
    system.clk_domain.clock = '2GHz'
    system.clk_domain.voltage_domain = VoltageDomain()
    
    system.mem_mode = 'timing'
    system.mem_ranges = [AddrRange('512MB')]
    
    # Create CPUs with custom FloatSimdFU configuration
    system.cpu = [MinorCPU(cpu_id=i) for i in range(num_cpus)]
    
    # Customize FloatSimdFU for each CPU
    for cpu in system.cpu:
        # This is where you would modify the FU pool
        # with custom opLat and issueLat values
        cpu.executeFuncUnits.funcUnits[2].opLat = oplat
        cpu.executeFuncUnits.funcUnits[2].issueLat = issuelat
    
    # Create memory bus
    system.membus = SystemXBar()
    
    # Connect CPUs to memory bus  
    for cpu in system.cpu:
        cpu.icache_port = system.membus.cpu_side_ports
        cpu.dcache_port = system.membus.cpu_side_ports
        cpu.createInterruptController()
    
    # Memory controller
    system.mem_ctrl = MemCtrl()
    system.mem_ctrl.dram = DDR3_1600_8x8()
    system.mem_ctrl.dram.range = system.mem_ranges[0]
    system.mem_ctrl.port = system.membus.mem_side_ports
    
    return system

if __name__ == '__m5_main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--num-cpus', type=int, default=4)
    parser.add_argument('--oplat', type=int, default=1)
    parser.add_argument('--issuelat', type=int, default=6)
    parser.add_argument('--binary', type=str, required=True)
    
    args = parser.parse_args()
    
    # Validate opLat + issueLat = 7
    assert args.oplat + args.issuelat == 7, "opLat + issueLat must equal 7"
    
    system = create_system(args.num_cpus, args.oplat, args.issuelat)
    
    # Set up the workload
    process = Process()
    process.cmd = [args.binary, str(args.num_cpus)]
    
    for cpu in system.cpu:
        cpu.workload = process
        cpu.createThreads()
    
    # Instantiate and run
    root = Root(full_system=False, system=system)
    m5.instantiate()
    
    print(f"Running with {args.num_cpus} CPUs, opLat={args.oplat}, issueLat={args.issuelat}")
    
    exit_event = m5.simulate()
    print(f'Exiting @ tick {m5.curTick()} because {exit_event.getCause()}')
