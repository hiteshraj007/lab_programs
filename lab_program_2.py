import matplotlib.pyplot as plt

# Data from your C program output
n_values = [5000, 10000, 15000, 20000, 25000, 30000, 35000, 40000, 45000, 50000]
time_taken = [0.009, 0.013, 0.015, 0.028, 0.045, 0.037, 0.062, 0.077, 0.108, 0.107]

# Plotting the graph
plt.figure(figsize=(8, 6))
plt.plot(n_values, time_taken, marker='o', linestyle='-', color='b', label='Merge Sort Time')

# Adding titles and labels
plt.title('Merge Sort Time Complexity Analysis')
plt.xlabel('Number of Elements (n)')
plt.ylabel('Time Taken (seconds)')
plt.grid(True)
plt.legend()

# Show the graph
plt.show()
