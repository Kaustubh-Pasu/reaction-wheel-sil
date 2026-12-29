import csv

import matplotlib.pyplot as plt

with open("build/run.csv") as f:
    rows = list(csv.DictReader(f))

time = [float(r["time"]) for r in rows]
truth = [float(r["truth"]) for r in rows]
sensor = [float(r["sensor"]) for r in rows]
guess = [float(r["guess"]) for r in rows]

fig, (top, bottom) = plt.subplots(2, 1, sharex=True, figsize=(10, 7))

top.plot(time, sensor, ".", markersize=3, label="sensor")
top.plot(time, truth, label="truth")
top.plot(time, guess, label="guess")
top.set_ylabel("angle (rad)")
top.legend()

bottom.plot(time, [s - t for s, t in zip(sensor, truth)], ".", markersize=3, label="sensor error")
bottom.plot(time, [g - t for g, t in zip(guess, truth)], label="guess error")
bottom.axhline(0, color="black", linewidth=0.8)
bottom.set_ylabel("error (rad)")
bottom.set_xlabel("time (s)")
bottom.legend()

plt.savefig("build/angle.png", dpi=150)
plt.show()