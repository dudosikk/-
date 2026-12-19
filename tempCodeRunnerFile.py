import numpy as np
import matplotlib.pyplot as plt
from matplotlib.ticker import ScalarFormatter


#ИСХОДНЫЕ ДАННЫЕ (GRACE-1)
mu = 398600.0               # Гравитационный параметр Земли, км^3/с^2
RZ = 6371.0                 # Радиус Земли, км
r_a = 520.7 + RZ            # Расстояние до апогея, км (6891.7)
r_p = 496.7 + RZ            # Расстояние до перигея, км (6867.7)

e = (r_a - r_p) / (r_a + r_p)        # Эксцентриситет
a = (r_a + r_p) / 2                  # Большая полуось, км
T = 2 * np.pi * np.sqrt(a**3 / mu)   # Период обращения, с
t = np.linspace(0, T, 500)           # Время от 0 до T
n = 2 * np.pi / T                    # Среднее движение, рад/с
M = n * t                            # Средняя аномалия, рад

#РЕШЕНИЕ УРАВНЕНИЯ КЕПЛЕРА МЕТОД НЬЮТОНА(самым быстрым и точным)
def kepler_equation_solver(M, e, epsilon=1e-6, max_iterations=100):
    E = M
    for i in range(max_iterations):
        f = E - e * np.sin(E) - M
        f_prime = 1 - e * np.cos(E)
        if abs(f_prime) < 1e-10:
            raise ValueError("Производная близка к нулю. Метод Ньютона не сходится.")
        E_new = E - f / f_prime
        if abs(E - E_new) < epsilon:
            return E_new, i + 1
        E = E_new
    return E, max_iterations

def true_anomaly(E, e):
    return 2 * np.arctan2(np.sqrt(1 + e) * np.sin(E / 2), np.sqrt(1 - e) * np.cos(E / 2))

E_values = np.array([kepler_equation_solver(m, e)[0] for m in M])
theta_values = true_anomaly(E_values, e)

p = a * (1 - e**2)                                       # Фокальный параметр, км
r = p / (1 + e * np.cos(theta_values))                   # Радиус-вектор, км
V_r = np.sqrt(mu / p) * e * np.sin(theta_values)         # Радиальная скорость, км/с
V_p = np.sqrt(mu / p) * (1 + e * np.cos(theta_values))   # Трансверсальная скорость, км/с
V = np.sqrt(V_r**2 + V_p**2)                             # Полная скорость, км/с


print(f"Фокальный параметр p = {p:.2f} км")
print(f"r_min (перигей) = {np.min(r):.2f} км | r_max (апогей) = {np.max(r):.2f} км")
print(f"V_r min = {np.min(V_r):.5f} км/с | V_r max = {np.max(V_r):.5f} км/с")
print(f"V_p min (апогей) = {np.min(V_p):.4f} км/с | V_p max (перигей) = {np.max(V_p):.4f} км/с")
print(f"V min (апогей)   = {np.min(V):.4f} км/с | V max (перигей)   = {np.max(V):.4f} км/с\n")

indices = np.linspace(0, 499, 9, dtype=int)
print("Время (с) |   r (км)  | V_r (км/с) | V_p (км/с) |  V (км/с)")
print("-" * 62)
for idx in indices:
    print(f"{t[idx]:9.1f} | {r[idx]:9.2f} | {V_r[idx]:10.5f} | {V_p[idx]:10.4f} | {V[idx]:10.4f}")


fig, axes = plt.subplots(nrows=2, ncols=2, figsize=(12, 8))
color = "#d60dc2" 

def style_plot(ax, title, xlabel, ylabel, ydata):
    ax.plot(t, ydata, color=color, linewidth=2.2)
    ax.set_xlabel(xlabel)
    ax.set_ylabel(ylabel)
    ax.set_title(title)
    ax.grid(True, linestyle='--', alpha=0.6)
    formatter = ScalarFormatter(useOffset=False)
    ax.yaxis.set_major_formatter(formatter)

style_plot(axes[0, 0], "Радиус-вектор от времени", "t, с", "r, км", r)
style_plot(axes[0, 1], "Радиальная скорость от времени", "t, с", "V_r, км/с", V_r)
style_plot(axes[1, 0], "Трансверсальная скорость от времени", "t, с", "V_p, км/с", V_p)
style_plot(axes[1, 1], "Полная скорость от времени", "t, с", "V, км/с", V)

fig.suptitle("Характеристики орбитального движения КА GRACE-1", fontsize=14, fontweight='bold')
plt.tight_layout(rect=[0, 0.02, 1, 0.95])
plt.show()
