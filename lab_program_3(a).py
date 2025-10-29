import matplotlib.pyplot as plt
x = [100, 200, 300, 400, 500, 600, 700]
y = [0.011, 0.093, 0.369, 0.915, 1.518, 2.228 , 3.560]  # corrected decimals
plt.figure(figsize=(7,5))
plt.plot(x, y, marker='o', color='royalblue', linewidth=2, label="Iterative Approach")
plt.grid(True, linestyle='--', alpha=0.6)
plt.xlabel("Matrix Size (n x n)", fontsize=12)
plt.ylabel("Time taken (in ms)", fontsize=12)
plt.title("Matrix Multiplication using Iterative Approach", fontsize=14, fontweight="bold")
plt.legend()
plt.show()
plt.show()

