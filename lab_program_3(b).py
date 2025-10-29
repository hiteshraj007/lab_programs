import matplotlib.pyplot as plt 
x = [16, 32, 64, 128, 256] 
y = [0.000, 0.002, 0.017, 0.119,1.236]  # corrected decimals 
plt.figure(figsize=(7,5)) 
# Plot with style 
plt.plot(x, y, marker='o', color='royalblue', linewidth=2, label="Divide & Conquer Approach") 
plt.grid(True, linestyle='--', alpha=0.6) 
plt.xlabel("Matrix Size (n x n)", fontsize=12) 
plt.ylabel("Time taken (in ms)", fontsize=12) 
plt.title("Matrix Multiplication using Divide & Conquer Approach", fontsize=14, fontweight="bold") 
plt.legend() 
plt.show()
