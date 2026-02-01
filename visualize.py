#!/usr/bin/env python3
"""
Visualization script for algorithm benchmark results.
Generates graphs from CSV results using matplotlib.
"""

import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import sys
import os

def load_results(csv_file):
    """Load benchmark results from CSV file."""
    try:
        df = pd.read_csv(csv_file)
        return df
    except FileNotFoundError:
        print(f"Error: File '{csv_file}' not found.")
        sys.exit(1)
    except Exception as e:
        print(f"Error reading CSV: {e}")
        sys.exit(1)

def plot_sorting_performance(df):
    """Plot sorting algorithm performance comparison."""
    sorting_data = df[df['Type'] == 'sorting'].copy()
    
    if sorting_data.empty:
        print("No sorting data found.")
        return
    
    # Create figure with subplots
    fig, axes = plt.subplots(2, 2, figsize=(14, 10))
    fig.suptitle('Sorting Algorithms Performance Comparison', fontsize=16, fontweight='bold')
    
    distributions = sorting_data['Distribution'].unique()
    
    plot_idx = 0
    for dist in sorted(distributions):
        ax = axes[plot_idx // 2, plot_idx % 2]
        dist_data = sorting_data[sorting_data['Distribution'] == dist]
        
        # Group by algorithm and data size
        pivot_data = dist_data.pivot_table(
            values='ExecutionTime(ms)',
            index='DataSize',
            columns='Algorithm',
            aggfunc='mean'
        )
        
        # Plot
        for col in pivot_data.columns:
            ax.plot(pivot_data.index, pivot_data[col], marker='o', label=col, linewidth=2)
        
        ax.set_xlabel('Data Size', fontsize=10)
        ax.set_ylabel('Execution Time (ms)', fontsize=10)
        ax.set_title(f'Distribution: {dist}', fontsize=11, fontweight='bold')
        ax.legend()
        ax.grid(True, alpha=0.3)
        ax.set_xscale('log')
        ax.set_yscale('log')
        
        plot_idx += 1
    
    # Hide unused subplot
    if plot_idx < 4:
        axes[1, 1].axis('off')
    
    plt.tight_layout()
    plt.savefig('data/sorting_performance.png', dpi=300, bbox_inches='tight')
    print("Saved: data/sorting_performance.png")
    plt.close()

def plot_search_performance(df):
    """Plot search algorithm performance comparison."""
    search_data = df[df['Type'] == 'searching'].copy()
    
    if search_data.empty:
        print("No searching data found.")
        return
    
    fig, ax = plt.subplots(figsize=(12, 6))
    
    # Group by algorithm and data size
    pivot_data = search_data.pivot_table(
        values='ExecutionTime(ms)',
        index='DataSize',
        columns='Algorithm',
        aggfunc='mean'
    )
    
    # Plot
    for col in pivot_data.columns:
        ax.plot(pivot_data.index, pivot_data[col], marker='s', label=col, linewidth=2, markersize=8)
    
    ax.set_xlabel('Data Size', fontsize=12, fontweight='bold')
    ax.set_ylabel('Execution Time (ms)', fontsize=12, fontweight='bold')
    ax.set_title('Search Algorithms Performance Comparison', fontsize=14, fontweight='bold')
    ax.legend(fontsize=11)
    ax.grid(True, alpha=0.3)
    ax.set_xscale('log')
    ax.set_yscale('log')
    
    plt.tight_layout()
    plt.savefig('data/search_performance.png', dpi=300, bbox_inches='tight')
    print("Saved: data/search_performance.png")
    plt.close()

def plot_memory_usage(df):
    """Plot memory usage comparison."""
    fig, axes = plt.subplots(1, 2, figsize=(14, 5))
    fig.suptitle('Memory Usage Comparison', fontsize=16, fontweight='bold')
    
    # Sorting memory
    sorting_data = df[df['Type'] == 'sorting'].copy()
    if not sorting_data.empty:
        pivot_sort = sorting_data.pivot_table(
            values='MemoryUsage(KB)',
            index='DataSize',
            columns='Algorithm',
            aggfunc='mean'
        )
        
        pivot_sort.plot(ax=axes[0], marker='o', linewidth=2, markersize=8)
        axes[0].set_xlabel('Data Size', fontsize=11, fontweight='bold')
        axes[0].set_ylabel('Memory (KB)', fontsize=11, fontweight='bold')
        axes[0].set_title('Sorting Algorithms', fontsize=12, fontweight='bold')
        axes[0].legend(title='Algorithm')
        axes[0].grid(True, alpha=0.3)
        axes[0].set_xscale('log')
    
    # Search memory
    search_data = df[df['Type'] == 'searching'].copy()
    if not search_data.empty:
        pivot_search = search_data.pivot_table(
            values='MemoryUsage(KB)',
            index='DataSize',
            columns='Algorithm',
            aggfunc='mean'
        )
        
        pivot_search.plot(ax=axes[1], marker='s', linewidth=2, markersize=8)
        axes[1].set_xlabel('Data Size', fontsize=11, fontweight='bold')
        axes[1].set_ylabel('Memory (KB)', fontsize=11, fontweight='bold')
        axes[1].set_title('Search Algorithms', fontsize=12, fontweight='bold')
        axes[1].legend(title='Algorithm')
        axes[1].grid(True, alpha=0.3)
        axes[1].set_xscale('log')
    
    plt.tight_layout()
    plt.savefig('data/memory_usage.png', dpi=300, bbox_inches='tight')
    print("Saved: data/memory_usage.png")
    plt.close()

def generate_summary_stats(df):
    """Generate and print summary statistics."""
    print("\n" + "=" * 80)
    print("BENCHMARK SUMMARY STATISTICS")
    print("=" * 80)
    
    # Sorting stats
    sorting_data = df[df['Type'] == 'sorting']
    if not sorting_data.empty:
        print("\nSORTING ALGORITHMS:")
        print("-" * 80)
        for algo in sorted(sorting_data['Algorithm'].unique()):
            algo_data = sorting_data[sorting_data['Algorithm'] == algo]
            print(f"\n  {algo}:")
            print(f"    Avg Time:    {algo_data['ExecutionTime(ms)'].mean():.6f} ms")
            print(f"    Min Time:    {algo_data['ExecutionTime(ms)'].min():.6f} ms")
            print(f"    Max Time:    {algo_data['ExecutionTime(ms)'].max():.6f} ms")
            print(f"    Avg Memory:  {algo_data['MemoryUsage(KB)'].mean():.2f} KB")
    
    # Search stats
    search_data = df[df['Type'] == 'searching']
    if not search_data.empty:
        print("\nSEARCH ALGORITHMS:")
        print("-" * 80)
        for algo in sorted(search_data['Algorithm'].unique()):
            algo_data = search_data[search_data['Algorithm'] == algo]
            print(f"\n  {algo}:")
            print(f"    Avg Time:    {algo_data['ExecutionTime(ms)'].mean():.6f} ms")
            print(f"    Min Time:    {algo_data['ExecutionTime(ms)'].min():.6f} ms")
            print(f"    Max Time:    {algo_data['ExecutionTime(ms)'].max():.6f} ms")
            print(f"    Avg Memory:  {algo_data['MemoryUsage(KB)'].mean():.2f} KB")
    
    print("\n" + "=" * 80)

def main():
    """Main function."""
    csv_file = 'data/benchmark_results.csv'
    
    # Check if data directory exists
    if not os.path.exists('data'):
        print("Error: 'data' directory not found. Please run the benchmark first.")
        sys.exit(1)
    
    # Check if CSV file exists
    if not os.path.exists(csv_file):
        print(f"Error: '{csv_file}' not found. Please run the benchmark first.")
        sys.exit(1)
    
    print("Loading benchmark results...")
    df = load_results(csv_file)
    
    print(f"Loaded {len(df)} results\n")
    
    # Set style
    sns.set_style("whitegrid")
    plt.rcParams['figure.dpi'] = 100
    
    # Generate plots
    print("Generating visualizations...")
    plot_sorting_performance(df)
    plot_search_performance(df)
    plot_memory_usage(df)
    
    # Print statistics
    generate_summary_stats(df)
    
    print("\nVisualization complete!")

if __name__ == "__main__":
    main()
