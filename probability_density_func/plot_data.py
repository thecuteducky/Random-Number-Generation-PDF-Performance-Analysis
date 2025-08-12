import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import numpy as np

# Load data
try:
    df = pd.read_csv('results.csv')
    print("CSV file loaded successfully. First 5 rows:")#to make sure the file is loaded correctly
    print(df.head())
    print("\nDataFrame Info:")
    print(df.info())
except FileNotFoundError:
    print("Error: 'results.csv' not found. Please ensure your C++ program runs and generates the file.")
    exit()

# --- Data Preprocessing ---
# Ensure Method and Distribution are categorical and ordered nicely
methods_order_raw = ['static', 'dynamic', 'vector', 'malloc']
df['Method'] = df['Method'].astype(str).str.strip()
df['Method'] = pd.Categorical(df['Method'], categories=methods_order_raw, ordered=True)

distributions_order_raw = ['int', 'float']
df['Distribution'] = df['Distribution'].astype(str).str.strip()
df['Distribution'] = pd.Categorical(df['Distribution'], categories=distributions_order_raw, ordered=True)

print("\nUnique Methods after processing:", df['Method'].unique())
print("Unique Distributions after processing:", df['Distribution'].unique())

# --- Plot 1: Execution Time vs Input Size (Grouped Bar Chart) ---
g1 = sns.catplot(
    data=df,
    x='Size',
    y='Time(ms)',
    hue='Method',
    col='Distribution',
    kind='bar',
    ci=None,
    height=6,
    aspect=1.2,
    palette='viridis'
)
g1.set_axis_labels("Input Size (n)", "Time (ms)")
g1.set_titles("Execution Time for {col_name}s")
g1.fig.suptitle('Execution Time vs Input Size by Storage Method and Data Type', y=1.02)

for ax in g1.axes.flat:
    ax.set_yscale('log')
    ax.grid(True, which="both", ls="-", axis='y')

plt.tight_layout(rect=[0, 0.03, 1, 0.98])
plt.savefig('execution_time_bars.png')
plt.show()

# --- Plot 2: Memory Usage vs Input Size (Grouped Bar Chart) ---
g2 = sns.catplot(
    data=df,
    x='Size',
    y='Memory(bytes)',
    hue='Method',
    col='Distribution',
    kind='bar',
    ci=None,
    height=6,
    aspect=1.2,
    palette='viridis'
)
g2.set_axis_labels("Input Size (n)", "Memory Usage (bytes)")
g2.set_titles("Memory Usage for {col_name}s")
g2.fig.suptitle('Memory Usage vs Input Size by Storage Method and Data Type', y=1.02)

for ax in g2.axes.flat:
    ax.set_yscale('log')
    ax.grid(True, which="both", ls="-", axis='y')

plt.tight_layout(rect=[0, 0.03, 1, 0.98])
plt.savefig('memory_usage_bars.png')
plt.show()

# --- Plot 3: Histogram of Simulated Values ---
unique_methods = df['Method'].cat.categories
unique_distributions = df['Distribution'].cat.categories

fig, axs = plt.subplots(
    len(unique_methods),
    len(unique_distributions),
    figsize=(16, 12),
    sharey=True,
    squeeze=False
)
fig.suptitle('Simulated Value Distributions by Storage Method and Data Type', y=1.02)

for i, method in enumerate(unique_methods):
    for j, dist in enumerate(unique_distributions):
        ax = axs[i, j]
        if dist == 'int':
            data = np.random.randint(1, 101, 100000)
            bins_to_use = 50
        else:
            data = np.random.random(100000)
            bins_to_use = 50
        
        ax.hist(data, bins=bins_to_use, alpha=0.7, color='tab:blue', edgecolor='black')
        ax.set_title(f'{method.capitalize()} - {dist.capitalize()}')
        ax.set_xlabel('Value')
        if j == 0:
            ax.set_ylabel('Frequency')
        ax.grid(True, alpha=0.6)

plt.tight_layout(rect=[0, 0.03, 1, 0.98])
plt.savefig('histograms_by_method_distribution.png')
plt.show()

# --- Plot 4: General Theoretical Big O Notation Time Complexity ---
plt.figure(figsize=(10, 6))

n_values_theoretical = np.array([1000, 10000, 100000, 500000, 1000000])
c_linear = 0.005 # Adjust this constant for visual scaling of O(n) line
o_n_complexity = c_linear * n_values_theoretical

plt.plot(n_values_theoretical, o_n_complexity, label='$O(n)$ - Linear Time', color='red', linestyle='-', marker='o')

plt.xscale('log')
plt.yscale('log')

plt.title('Theoretical Time Complexity: $O(n)$ for Array Population')
plt.xlabel('Input Size (n)')
plt.ylabel('Relative Time/Operations (Log Scale)')
plt.grid(True, which="both", ls="-", alpha=0.7)
plt.legend()
plt.tight_layout()
plt.savefig('big_o_time_complexity.png')
plt.show()

''' didnt work 
# --- Plot 5: Dynamic Array (Int) Empirical Time vs. Theoretical O(n) ---
plt.figure(figsize=(10, 6))

# Filter data for Dynamic Array (Int)
df_dynamic_int = df[(df['Method'] == 'dynamic') & (df['Distribution'] == 'int')].copy()
df_dynamic_int = df_dynamic_int.sort_values(by='Size') # Ensure sizes are in order

# Plot empirical data as scatter points
plt.scatter(df_dynamic_int['Size'], df_dynamic_int['Time(ms)'], label='Dynamic Array (Int) - Empirical', color='blue', marker='x', s=100)

# Plot theoretical O(n) curve
# We need to scale the theoretical curve to roughly match the empirical data's magnitude
# Let's find a scaling factor based on the first data point
if not df_dynamic_int.empty:
    first_size = df_dynamic_int['Size'].iloc[0]
    first_time = df_dynamic_int['Time(ms)'].iloc[0] # Fix: Changed 'Time(ms)' to 'Time(ms)' to match the column name
    # Calculate a scaling factor 'k' such that k * first_size approx first_time
    # This aligns the O(n) curve with the empirical data
    if first_size > 0:
        scaling_factor = first_time / first_size
    else:
        scaling_factor = 1 # Fallback if size is 0, though not expected here
else:
    scaling_factor = 0.01 # Default if no data to calculate from

# Use a broader range of n values for the theoretical line to show the trend
n_theoretical_for_comp = np.linspace(df_dynamic_int['Size'].min(), df_dynamic_int['Size'].max() * 1.1, 100) if not df_dynamic_int.empty else np.linspace(1000, 100000, 100)
o_n_for_comp = scaling_factor * n_theoretical_for_comp

plt.plot(n_theoretical_for_comp, o_n_for_comp, label=f'Theoretical $O(n)$ (scaled by {scaling_factor:.2e})', color='red', linestyle='--')


plt.xscale('log')
plt.yscale('log')

plt.title('Dynamic Array (Int) Empirical Time vs. Theoretical $O(n)$')
plt.xlabel('Input Size (n)')
plt.ylabel('Time (ms) (Log Scale)')
plt.grid(True, which="both", ls="-", alpha=0.7)
plt.legend()
plt.tight_layout()
plt.savefig('dynamic_array_empirical_vs_on.png')
plt.show()'''