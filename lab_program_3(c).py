import matplotlib.pyplot as plt 
x = [16, 32, 64, 128, 256] 
y = [0.000, 0.001, 0.004, 0.036, 0.226]  # corrected decimals 
plt.figure(figsize=(7,5)) 
plt.plot(x, y, marker='o', color='royalblue', linewidth=2, label="Strassen's Approach") 
plt.grid(True, linestyle='--', alpha=0.6) 
plt.xlabel("Matrix Size (n x n)", fontsize=12) 
plt.ylabel("Time taken (in ms)", fontsize=12) 
plt.title("Matrix Multiplication using Strassen's Approach", fontsize=14, fontweight="bold") 
plt.legend() 
plt.show()