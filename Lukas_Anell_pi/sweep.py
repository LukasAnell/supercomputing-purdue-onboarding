import os
import statistics
import subprocess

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
