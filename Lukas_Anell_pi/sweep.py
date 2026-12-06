import os
import subprocess

env = {**os.environ, "OMP_NUM_THREADS": "4"}
result = subprocess.run(
    ["./pi", "1000000", "42"], capture_output=True, text=True, env=env, check=True
)

line = result.stdout.strip()
values = line.split(",")
seconds = float(values[-1])
print(line)
print(seconds)
