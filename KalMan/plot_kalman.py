import numpy as np
import matplotlib.pyplot as plt

# Загрузка данных (укажите ваши точные имена файлов)
est = np.loadtxt("est.csv")    # 6 столбцов: x, y, z, vx, vy, vz
meas = np.loadtxt("meas.csv")  # 3 столбца: zx, zy, zz
true = np.loadtxt("true.csv")  # 3 столбца: x, y, z

t = np.arange(len(true))

fig = plt.figure(figsize=(14, 8))


# 2. Графики по каждой координате от времени (X, Y, Z)
axes_names = ["X", "Y", "Z"]
for i in range(3):
    ax = fig.add_subplot(2, 2, i + 2)

    ax.plot(t, meas[:, i], "r--x", alpha=0.6, label="Датчик (z)")
    ax.plot(t, est[:, i], "b-o", markersize=4, label="WRSKAKF")
    ax.plot(t, true[:, i], "g-", linewidth=2, label="Истина")
    ax.set_title(f"Координата {axes_names[i]}(t)")
    ax.set_xlabel("Шаг t")
    ax.set_ylabel(axes_names[i])
    ax.grid(True)
    ax.legend()

plt.tight_layout()
plt.show()