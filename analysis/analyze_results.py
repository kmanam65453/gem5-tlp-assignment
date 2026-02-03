#!/usr/bin/env python3
"""
Analysis script for TLP Assignment
Analyzes gem5 simulation statistics for different FloatSimdFU configurations
"""

import os
import re
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

def parse_stats_file(filepath):
    """Extract key metrics from gem5 stats.txt"""
    stats = {}
    
    with open(filepath, 'r') as f:
        content = f.read()
        
        # Extract simulation ticks
        match = re.search(r'simTicks\s+(\d+)', content)
        if match:
            stats['sim_ticks'] = int(match.group(1))
        
        # Extract IPC
        match = re.search(r'system\.cpu\d+\.ipc\s+([\d.]+)', content)
        if match:
            stats['ipc'] = float(match.group(1))
        
        # Extract CPI
        match = re.search(r'system\.cpu\d+\.cpi\s+([\d.]+)', content)
        if match:
            stats['cpi'] = float(match.group(1))
            
        # Extract committed instructions
        match = re.search(r'system\.cpu\d+\.committedInsts\s+(\d+)', content)
        if match:
            stats['committed_insts'] = int(match.group(1))
    
    return stats

def analyze_results(results_dir):
    """Analyze all simulation results"""
    results = []
    
    # Parse directory structure: t{threads}_op{oplat}_iss{issuelat}
    for dirname in os.listdir(results_dir):
        match = re.match(r't(\d+)_op(\d+)_iss(\d+)', dirname)
        if match:
            threads, oplat, issuelat = map(int, match.groups())
            
            stats_file = os.path.join(results_dir, dirname, 'stats.txt')
            if os.path.exists(stats_file):
                stats = parse_stats_file(stats_file)
                results.append({
                    'threads': threads,
                    'opLat': oplat,
                    'issueLat': issuelat,
                    **stats
                })
    
    return pd.DataFrame(results)

def create_visualizations(df, output_dir='analysis/plots'):
    """Create performance visualization plots"""
    os.makedirs(output_dir, exist_ok=True)
    
    sns.set_style("whitegrid")
    
    # Plot 1: Simulation time vs opLat for different thread counts
    for threads in df['threads'].unique():
        subset = df[df['threads'] == threads]
        plt.figure(figsize=(10, 6))
        plt.plot(subset['opLat'], subset['sim_ticks'], marker='o', linewidth=2)
        plt.xlabel('opLat (cycles)', fontsize=12)
        plt.ylabel('Simulation Ticks', fontsize=12)
        plt.title(f'Performance vs opLat ({threads} threads)', fontsize=14)
        plt.grid(True, alpha=0.3)
        plt.savefig(f'{output_dir}/ticks_vs_oplat_{threads}threads.png', dpi=300, bbox_inches='tight')
        plt.close()
    
    # Plot 2: IPC vs thread count for different configs
    plt.figure(figsize=(12, 6))
    for oplat in df['opLat'].unique():
        subset = df[df['opLat'] == oplat]
        plt.plot(subset['threads'], subset['ipc'], marker='o', label=f'opLat={oplat}', linewidth=2)
    plt.xlabel('Number of Threads', fontsize=12)
    plt.ylabel('IPC (Instructions Per Cycle)', fontsize=12)
    plt.title('Thread-Level Parallelism: IPC vs Thread Count', fontsize=14)
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.savefig(f'{output_dir}/ipc_vs_threads.png', dpi=300, bbox_inches='tight')
    plt.close()
    
    # Plot 3: Heatmap of performance
    pivot = df.pivot_table(values='sim_ticks', index='threads', columns='opLat', aggfunc='mean')
    plt.figure(figsize=(10, 8))
    sns.heatmap(pivot, annot=True, fmt='.0f', cmap='YlOrRd_r', cbar_kws={'label': 'Simulation Ticks'})
    plt.title('Performance Heatmap: Threads vs opLat', fontsize=14)
    plt.xlabel('opLat (cycles)', fontsize=12)
    plt.ylabel('Number of Threads', fontsize=12)
    plt.savefig(f'{output_dir}/performance_heatmap.png', dpi=300, bbox_inches='tight')
    plt.close()
    
    print(f"✓ Plots saved to {output_dir}/")

def main():
    # Analyze results
    results_dir = 'results'
    
    if not os.path.exists(results_dir):
        print(f"Results directory '{results_dir}' not found.")
        print("This script analyzes gem5 simulation outputs.")
        return
    
    df = analyze_results(results_dir)
    
    if df.empty:
        print("No results found to analyze.")
        return
    
    # Save summary
    df.to_csv('analysis/results_summary.csv', index=False)
    print(f"✓ Results summary saved to analysis/results_summary.csv")
    
    # Create visualizations
    create_visualizations(df)
    
    # Print summary statistics
    print("\n=== Summary Statistics ===")
    print(df.groupby(['threads', 'opLat'])[['sim_ticks', 'ipc']].mean())

if __name__ == '__main__':
    main()
