import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

df = pd.read_csv('../results/phase1_ipl.csv')

def expected_ipl(n):
    H_n = np.log(n) + 0.5772156649
    return 2 * (n + 1) * H_n - 4 * n

plt.figure(figsize=(10, 6))

plt.plot(df['n'], df['RBST_Inc_Avg'] / df['n'], label='RBST Increasing', marker='o', color='blue')
plt.fill_between(df['n'], df['RBST_Inc_Avg'] / df['n'], df['RBST_Inc_Max'] / df['n'], color='blue', alpha=0.1)

plt.plot(df['n'], df['RBST_Dec_Avg'] / df['n'], label='RBST Decreasing', marker='s', color='orange')
plt.fill_between(df['n'], df['RBST_Dec_Avg'] / df['n'], df['RBST_Dec_Max'] / df['n'], color='orange', alpha=0.1)

plt.plot(df['n'], df['RBST_Rand_Avg'] / df['n'], label='RBST Random', marker='^', color='green')
plt.fill_between(df['n'], df['RBST_Rand_Avg'] / df['n'], df['RBST_Rand_Max'] / df['n'], color='green', alpha=0.1)

plt.plot(df['n'], df['BST_Rand_Avg'] / df['n'], label='BST Random', marker='d', color='red')
plt.fill_between(df['n'], df['BST_Rand_Avg'] / df['n'], df['BST_Rand_Max'] / df['n'], color='red', alpha=0.1)

theo_ipl = [expected_ipl(n) for n in df['n']]
plt.plot(df['n'], np.array(theo_ipl) / df['n'], label='Theoretical Expected', linestyle='--', color='black', linewidth=2)

plt.xlabel('Tree Size (n)')
plt.ylabel('Normalized IPL (IPL / n)')
plt.title('Normalized Average and Maximum IPL vs Tree Size')
plt.legend()
plt.grid(True, linestyle=':', alpha=0.7)

if not os.path.exists('../figures'):
    os.makedirs('../figures')

plt.savefig('../figures/phase1_normalized_ipl.pdf', format='pdf', bbox_inches='tight')