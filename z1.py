import numpy as np
import matplotlib.pyplot as plt
from matplotlib.ticker import MultipleLocator, FuncFormatter

# Исходные данные (GRACE-1)
mu = 398600.0               # Гравитационный параметр Земли, км^3/с^2
RZ = 6371.0                 # Радиус Земли, км
r_a = 520.7 + RZ            # Расстояние до апогея, км
r_p = 496.7 + RZ            # Расстояние до перигея, км

e = (r_a - r_p) / (r_a + r_p)        # Эксцентриситет
a = (r_a + r_p) / 2                  # Большая полуось, км
T = 2 * np.pi * np.sqrt(a**3 / mu)   # Период обращения, с
t = np.linspace(0, T, 500)           # Время от 0 до T
n = 2 * np.pi / T                    # Среднее движение, рад/с
M = n * t                            # Средняя аномалия, рад

def kepler_equation_solver_bisection(M, e, epsilon=1e-4):
    a_bound = 0.0
    b_bound = 2 * np.pi
    k = 0
    def f(E):
        return E - e * np.sin(E) - M
    if abs(f(0)) < epsilon:
        return 0.0, 1
    while abs(b_bound - a_bound) > epsilon:
        x = (a_bound + b_bound) / 2
        if f(x) == 0:
            return x, k
        elif f(x) * f(a_bound) < 0:
            b_bound = x
        else:
            a_bound = x
        k += 1
    return (a_bound + b_bound) / 2, k

def true_anomaly(E, e):
    return 2 * np.arctan2(np.sqrt(1 + e) * np.sin(E / 2), np.sqrt(1 - e) * np.cos(E / 2))

E_values = []
k_values = []
for m in M:
    E, k = kepler_equation_solver_bisection(m, e)
    E_values.append(E)
    k_values.append(k)

E_values = np.array(E_values)
theta_values = true_anomaly(E_values, e)
print(f"Метод половинного деления - среднее количество итераций: {np.mean(k_values):.2f}")

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(8, 7), gridspec_kw={'height_ratios': [2, 1]})

ax1.plot(t, M, label='$M(t)$', color='#1b263b', linewidth=5)
ax1.plot(t, E_values, label='$E(t)$', color='#4cc9f0', linewidth=2.5)
ax1.plot(t, theta_values, label=r'$\theta(t)$', color='#ff007f', linestyle=':', linewidth=2)

ax1.yaxis.set_major_locator(MultipleLocator(np.pi / 2))
ax1.yaxis.set_minor_locator(MultipleLocator(np.pi / 8))
ax1.yaxis.set_major_formatter(FuncFormatter(lambda val, pos: f"{int(val / np.pi)}π" if val % np.pi == 0 else f"{val / np.pi:.1f}π"))
ax1.set_ylabel("Угол, рад")
ax1.set_title("Метод половинного деления (GRACE-1)")
ax1.legend()
ax1.grid(which="both", linestyle="--", linewidth=0.5)

# Нижний график: отклонение от M(t) ДЛЯ НАГЛЯДНОГО СРАВНЕНИЯ
ax2.plot(t, E_values - M, label='$E(t) - M(t)$', color="#0095c7", linewidth=2)
ax2.plot(t, theta_values - M, label=r'$\theta(t) - M(t)$', color="#ff0080", linestyle='--', linewidth=2)
ax2.set_xlabel("Время (t), с")
ax2.set_ylabel("Отклонение, рад")
ax2.set_title("Разность аномалий относительно M(t)")
ax2.legend()
ax2.grid(True, linestyle="--", linewidth=0.5)

plt.tight_layout()
plt.show()

indices = np.linspace(0, 499, 10, dtype=int)
print("\nВремя (с) | M (рад) | E (рад) |   θ (рад)   | Итераций")
print("-" * 55)
for idx in indices:
    print(f"{t[idx]:9.1f} | {M[idx]:7.4f} | {E_values[idx]:7.4f} | {theta_values[idx]:11.4f} | {k_values[idx]:8d}")
