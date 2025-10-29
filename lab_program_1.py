import matplotlib.pyplot as plt

# Data from your observation
n = [1000, 2000, 5000, 10000, 20000, 50000]
time_taken = [0.000001, 0.000002, 0.000004, 0.000008, 0.000021, 0.000047]

# Plot the graph
plt.figure(figsize=(8, 5))
plt.plot(n, time_taken, marker='o', linestyle='-', color='b', label='Time Taken')

# Add labels and title
plt.xlabel('Number of Elements (n)')
plt.ylabel('Time Taken (seconds)')
plt.title('Linear Search Time Complexity')
plt.grid(True)
plt.legend()

# Show the graph
plt.show()
