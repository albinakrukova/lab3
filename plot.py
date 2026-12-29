import matplotlib.pyplot as plt

sizes = [100, 250, 500, 1000, 2000, 4000, 8000]
insertion = [0.000000, 0.400000, 1.800000, 7.500000, 22.800000, 76.200000, 329.200000]
merge = [0.000000, 0.100000, 0.100000, 0.500000, 0.400000, 1.200000, 2.000000]

plt.figure(figsize=(10, 6))

plt.plot(sizes, insertion, 'o-', label='Сортировка вставками', color='blue')
plt.plot(sizes, merge, 'o-', label='Сортировка слиянием', color='orange')

plt.yscale('log')

plt.xlabel('Размер стека')
plt.ylabel('Время, с (логарифмическая шкала)')
plt.title('Сравнение сортировок')

plt.legend()
plt.grid(True, which='both', linestyle='--', linewidth=0.5)

plt.savefig('graph.png', dpi=300, bbox_inches='tight')
plt.show()