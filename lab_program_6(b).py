import matplotlib.pyplot as plt

# Data from your output
input_sizes = [1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000]
total_times = [0.071000, 0.151000, 0.250000, 0.334000, 0.412000, 
               0.524000, 0.639000, 0.731000, 0.817000, 0.901000]

# Plot graph
plt.figure(figsize=(8,5))
plt.plot(input_sizes, total_times, marker='o', color='green', linestyle='--', linewidth=2, markersize=6)

# Labels and Title
plt.title("Fractional Knapsack - Input Size vs Total Execution Time", fontsize=14)
plt.xlabel("Input Size (n)", fontsize=12)
plt.ylabel("Total Time (seconds)", fontsize=12)
plt.grid(True)

# Show graph
plt.show()
