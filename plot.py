import csv
import matplotlib.pyplot as plt

n, sel, quick = [], [], []
with open("laba3/results.csv") as f:
    for row in csv.DictReader(f):
        n.append(int(row["n"]))
        sel.append(float(row["selection"]))
        quick.append(float(row["quick"]))

plt.figure(figsize=(12, 5))

plt.subplot(1, 2, 1)
plt.plot(n, sel, "o-", label="Прямой выбор")
plt.plot(n, quick, "s-", label="Быстрая")
plt.xlabel("Количество элементов")
plt.ylabel("Время, с")
plt.title("Сравнение сортировок")
plt.legend()
plt.grid()

plt.subplot(1, 2, 2)
plt.plot(n, [t * 1000 for t in quick], "s-", color="tab:orange")
plt.xlabel("Количество элементов")
plt.ylabel("Время, мс")
plt.title("Быстрая сортировка отдельно")
plt.grid()

plt.tight_layout()
plt.savefig("graph.png")
plt.show()