import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

try:
    df = pd.read_csv('results.csv')
except FileNotFoundError:
    print("Файл results.csv не найден. Строим графики на тестовых данных.")
    sizes = [1000, 2000, 3000, 4000, 5000]
    data = []
    algorithms = ['Insertion', 'Shaker', 'Heap']
    array_types = ['Random', 'Sorted', 'Reverse']
    
    for algo in algorithms:
        for arr_type in array_types:
            for s in sizes:
                comp = s * s if algo != 'Heap' else s * np.log2(s)
                copies = s * 3 if arr_type == 'Random' else (0 if arr_type == 'Sorted' else s*3)
                data.append([algo, arr_type, s, comp, copies])
    df = pd.DataFrame(data, columns=['Algorithm', 'ArrayType', 'Size', 'Comparisons', 'Copies'])

fig, axes = plt.subplots(nrows=3, ncols=3, figsize=(18, 12))
fig.suptitle('Анализ алгоритмов сортировки: Сравнения и Копирования', fontsize=16)

algorithms = ['Insertion', 'Shaker', 'Heap']
array_types = ['Random', 'Sorted', 'Reverse']
colors = {'Random': 'blue', 'Sorted': 'green', 'Reverse': 'red'}

for i, algo in enumerate(algorithms):
    for j, arr_type in enumerate(array_types):
        ax = axes[i, j]
        
        subset = df[(df['Algorithm'] == algo) & (df['ArrayType'] == arr_type)]
        
        if not subset.empty:
            sizes = subset['Size']
            comps = subset['Comparisons']
            copies = subset['Copies']

            ax.plot(sizes, comps, marker='o', color=colors[arr_type], label='Сравнения (Comparisons)')
            ax.plot(sizes, copies, marker='s', linestyle='--', color='orange', label='Копирования (Copies)')
            
            ax.set_title(f'{algo} Sort - {arr_type} Array')
            ax.set_xlabel('Размер массива (Size)')
            ax.set_ylabel('Количество операций')
            ax.grid(True, linestyle=':', alpha=0.7)
            ax.legend()

plt.tight_layout()
plt.subplots_adjust(top=0.93) 
plt.savefig('sorting_analysis.png', dpi=300)
plt.show() 