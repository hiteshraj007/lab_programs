import matplotlib.pyplot as plt

# Fibonacci approaches' complexities
n_values = list(range(1, 21))  # Small n for demonstration

# Estimated function calls / time units
recursive_calls = [1, 1, 3, 5, 9, 15, 25, 41, 67, 109, 177, 287, 465, 753, 1219, 1973, 3193, 5167, 8361, 13529]
iterative_calls = [n for n in n_values]  # linear, 1 operation per iteration
topdown_calls = [n * 2 for n in n_values]  # roughly linear (slightly more due to memo checks)
bottomup_calls = [n for n in n_values]  # linear like iterative

# Plot Time Complexity
plt.figure(figsize=(10,5))
plt.plot(n_values, recursive_calls, 'r-o', label='Recursive')
plt.plot(n_values, iterative_calls, 'g-s', label='Iterative')
plt.plot(n_values, topdown_calls, 'b-^', label='Top-Down DP')
plt.plot(n_values, bottomup_calls, 'm-d', label='Bottom-Up DP')
plt.title('Fibonacci Time Complexity (Function Calls)')
plt.xlabel('n')
plt.ylabel('Function Calls / Operations')
plt.legend()
plt.grid(True)
plt.show()


# Space Complexity estimation
recursive_space = [n for n in n_values]       # O(n) stack
iterative_space = [1 for n in n_values]       # O(1)
topdown_space = [n for n in n_values]        # O(n) memo + recursion stack
bottomup_space = [n for n in n_values]       # O(n) table array

# Plot Space Complexity
plt.figure(figsize=(10,5))
plt.plot(n_values, recursive_space, 'r-o', label='Recursive')
plt.plot(n_values, iterative_space, 'g-s', label='Iterative')
plt.plot(n_values, topdown_space, 'b-^', label='Top-Down DP')
plt.plot(n_values, bottomup_space, 'm-d', label='Bottom-Up DP')
plt.title('Fibonacci Space Complexity')
plt.xlabel('n')
plt.ylabel('Memory Units')
plt.legend()
plt.grid(True)
plt.show()