import subprocess

result = subprocess.run(["./pi", "1000000", "42"], capture_output=True, text=True)
print(result.stdout)
