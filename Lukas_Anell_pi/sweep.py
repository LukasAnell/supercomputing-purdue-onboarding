import os
import statistics
import subprocess

import matplotlib.pyplot as plt

# Number of darts
N = 1000000000
SEED = 42

# Thread counts to test
THREADS = [1, 2, 4, 8, 16]

# How many times to run each thread
REPEATS = 3

# Median time for each thread
times = []

for t in THREADS:
    env = {**os.environ, "OMP_NUM_THREADS": str(t)}
    runs = []

    for _ in range(REPEATS):
        result = subprocess.run(
            ["./pi", str(N), str(SEED)],
            capture_output=True,
            text=True,
            env=env,
            check=True,
        )
        seconds = float(result.stdout.strip().split(",")[-1])
        runs.append(seconds)

    times.append(statistics.median(runs))
    print(f"{t} threads: runs {runs}, median {times[-1]:.3f} s", flush=True)

# Speedup and efficiency, relative to the 1-thread time
speedups = []
for t, time in zip(THREADS, times):
    speedup = times[0] / time
    speedups.append(speedup)
    print(
        f"{t} threads: {time:.2f} s, speedup {speedup:.2f}, "
        f"efficiency {100 * speedup / t:.0f}%"
    )

# Plot measured speedup against perfect speedup
plt.plot(THREADS, speedups, "o-", label="measured")
plt.plot(THREADS, THREADS, "--", label="perfect")
plt.xlabel("threads")
plt.ylabel("speedup")
plt.title(f"Strong scaling, N = {N:,}")
plt.legend()
plt.savefig("speedup.png", dpi=150)
print("Saved speedup.png")
