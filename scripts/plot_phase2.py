import pandas as pd
import matplotlib.pyplot as plt
import os

df = pd.read_csv('../results/phase2_eppinger.csv')

plt.figure(figsize=(10, 6))

plt.plot(df['Iterations'], df['RBST_IPL'], label='Randomized BST', color='blue', linewidth=1.5)
plt.plot(df['Iterations'], df['BST_IPL'], label='Standard BST', color='red', linewidth=1.5)

plt.xlabel('Insertion / Deletion Pairs')
plt.ylabel('Internal Path Length (IPL)')
plt.title('Structural Evolution During Alternating Insertions and Deletions')
plt.legend()
plt.grid(True, linestyle=':', alpha=0.7)

if not os.path.exists('../figures'):
    os.makedirs('../figures')

plt.savefig('../figures/phase2_eppinger_ipl.pdf', format='pdf', bbox_inches='tight')