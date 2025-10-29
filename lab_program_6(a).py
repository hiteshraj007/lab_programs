import matplotlib.pyplot as plt

# Data from your output
input_sizes = [10, 20, 30, 40, 50, 60, 70, 80, 90, 100]
total_times = [1.392000, 2.887000, 4.645000, 5.969000, 7.654000, 
               9.229000, 11.073000, 12.326000, 14.141000, 16.152000]

# Plot graph
plt.figure(figsize=(8,5))
plt.plot(input_sizes, total_times, marker='o', color='blue', linestyle='--', linewidth=2, markersize=6)

# Labels and Title
plt.title("0/1 Knapsack Problem - Input Size vs Total Time", fontsize=14)
plt.xlabel("Input Size (n)", fontsize=12)
plt.ylabel("Total Time (seconds)", fontsize=12)
plt.grid(True)

# Show graph
plt.show()
