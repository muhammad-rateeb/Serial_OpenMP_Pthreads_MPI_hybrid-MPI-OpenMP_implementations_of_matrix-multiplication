# Plot Instructions

Use results.csv to plot speedup and time.

## Excel or LibreOffice
1. Open results.csv.
2. Create a line chart with Mode/Workers on the x-axis and Time (s) on the y-axis.
3. Create a second chart with Mode/Workers on the x-axis and Speedup on the y-axis.

## WSL Python (optional)
If you have Python with matplotlib:

```bash
python3 - <<'PY'
import csv
modes, workers, time_s, speedup = [], [], [], []
with open('results.csv', newline='') as f:
    for row in csv.DictReader(f):
        modes.append(f"{row['mode']}:{row['workers']}")
        time_s.append(float(row['time_s']))
        speedup.append(float(row['speedup']))

try:
    import matplotlib.pyplot as plt
except ImportError:
    print('Install matplotlib: pip install matplotlib')
    raise

plt.figure(figsize=(8,4))
plt.plot(modes, time_s, marker='o')
plt.title('Execution Time')
plt.ylabel('Time (s)')
plt.xticks(rotation=30, ha='right')
plt.tight_layout()
plt.savefig('time_plot.png', dpi=150)

plt.figure(figsize=(8,4))
plt.plot(modes, speedup, marker='o')
plt.title('Speedup')
plt.ylabel('Speedup')
plt.xticks(rotation=30, ha='right')
plt.tight_layout()
plt.savefig('speedup_plot.png', dpi=150)
PY
```
