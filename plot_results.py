import csv

modes = []
time_s = []
speedup = []

with open("results.csv", newline="") as f:
    for row in csv.DictReader(f):
        modes.append(f"{row['mode']}:{row['workers']}")
        time_s.append(float(row["time_s"]))
        speedup.append(float(row["speedup"]))

try:
    import matplotlib.pyplot as plt
except Exception as exc:
    print("ERROR: matplotlib not available:", exc)
    raise SystemExit(2)

plt.figure(figsize=(8, 4))
plt.plot(modes, time_s, marker="o")
plt.title("Execution Time")
plt.ylabel("Time (s)")
plt.xticks(rotation=30, ha="right")
plt.tight_layout()
plt.savefig("time_plot.png", dpi=150)

plt.figure(figsize=(8, 4))
plt.plot(modes, speedup, marker="o")
plt.title("Speedup")
plt.ylabel("Speedup")
plt.xticks(rotation=30, ha="right")
plt.tight_layout()
plt.savefig("speedup_plot.png", dpi=150)

print("Saved time_plot.png and speedup_plot.png")
