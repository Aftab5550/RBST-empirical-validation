import pandas as pd
import matplotlib.pyplot as plt
import os

df = pd.read_csv('../results/phase3_eppinger_long.csv')

plt.figure(figsize=(10, 6))

plt.plot(df['Iterations'], df['RBST_IPL'], label='Randomized BST', color='blue', linewidth=1.2, alpha=0.8)
plt.plot(df['Iterations'], df['BST_IPL'], label='Standard BST', color='red', linewidth=1.2, alpha=0.8)

plt.xlabel('Insertion / Deletion Pairs')
plt.ylabel('Internal Path Length (IPL)')
plt.title('Long-Term Asymptotic Degradation (N=200)')
plt.legend()
plt.grid(True, linestyle=':', alpha=0.7)

if not os.path.exists('../figures'):
    os.makedirs('../figures')

plt.savefig('../figures/phase3_eppinger_long.pdf', format='pdf', bbox_inches='tight')