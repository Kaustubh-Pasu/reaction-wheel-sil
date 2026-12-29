"""Draws the README graphs and GIF into docs/images/.

Needs matplotlib and numpy. Run from the repo root, after making the data:
    ./build/rwsil_experiments log > build/log.csv
    ./build/rwsil_experiments log 0.02 > build/log_before.csv
    ./build/rwsil_experiments seeds 1000 > build/seeds.csv
"""

import io
from concurrent.futures import ProcessPoolExecutor

import matplotlib

matplotlib.use("Agg")  # draw to files, no window

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.patches import Circle, Polygon
from PIL import Image

OUT = "docs/images"
TARGET = 1.0  # rad
DASHES = (0, (5, 3.5))

THEMES = {
    "light": dict(background="#ffffff", text="#191919", muted="#666666", grid="#e7e7e7",
                  blue="#257de0", orange="#f47230", green="#00b894"),
    "dark": dict(background="#0d1117", text="#efefef", muted="#9c9c9c", grid="#262c36",
                 blue="#338ced", orange="#e76624", green="#00a888"),
}


def load(name):
    return np.genfromtxt(f"build/{name}.csv", delimiter=",", names=True)


def rms(errors):
    return np.sqrt(np.mean(errors**2))


def settle_time(run, band=0.02):
    """First time after which the angle stays within band of the target."""
    outside = np.where(abs(run["truth"] - TARGET) > band)[0]
    return run["time"][outside[-1] + 1]


def use_theme(c):
    plt.rcParams.update({
        "font.family": ["Helvetica Neue", "Arial", "DejaVu Sans"], "font.size": 11,
        "figure.facecolor": c["background"], "axes.facecolor": c["background"],
        "savefig.facecolor": c["background"], "text.color": c["text"],
        "axes.labelcolor": c["muted"], "xtick.color": c["muted"], "ytick.color": c["muted"],
        "axes.edgecolor": c["grid"], "axes.grid": True, "axes.axisbelow": True,
        "grid.color": c["grid"], "grid.linewidth": 0.8,
        "axes.spines.top": False, "axes.spines.right": False, "axes.spines.left": False,
        "xtick.major.size": 0, "ytick.major.size": 0,
        "legend.frameon": False, "legend.labelcolor": c["muted"],
    })


def add_title(ax, title, subtitle, c):
    ax.annotate(title, (0, 1), (0, 26), xycoords="axes fraction", textcoords="offset points",
                fontsize=14, fontweight="bold", color=c["text"])
    ax.annotate(subtitle, (0, 1), (0, 10), xycoords="axes fraction", textcoords="offset points",
                fontsize=10.5, color=c["muted"])


def add_reference(ax, y, label, c, offset=4):
    """Dashed line with its name at the right end, offset points above or below."""
    ax.axhline(y, color=c["muted"], lw=1.3, ls=DASHES, zorder=2)
    ax.annotate(label, (30, y), (0, offset), textcoords="offset points", ha="right",
                va="bottom" if offset > 0 else "top", fontsize=10, color=c["muted"])


def save(fig, name, mode):
    fig.savefig(f"{OUT}/{name}_{mode}.png", dpi=180)
    plt.close(fig)


def draw_response(run, c, mode):
    fig, (top, bottom) = plt.subplots(
        2, 1, sharex=True, figsize=(10, 7),
        gridspec_kw=dict(height_ratios=[1.45, 1], hspace=0.42,
                         left=0.08, right=0.97, top=0.89, bottom=0.08))
    dots = dict(ms=4, mew=0, alpha=0.75, color=c["orange"])
    sensor_error = run["sensor"] - run["truth"]
    read = ~np.isnan(run["sensor"])  # rows where the angle sensor reported
    guess_error = (run["guess"] - run["truth"])[read]
    sensor_rms, guess_rms = rms(sensor_error[read]), rms(guess_error)

    top.plot(run["time"], run["sensor"], "o", label="Angle sensor", **dots)
    top.plot(run["time"], run["truth"], color=c["green"], lw=5, alpha=0.55, label="True angle")
    top.plot(run["time"], run["guess"], color=c["blue"], lw=2, label="Kalman estimate")
    add_reference(top, TARGET, "target 1.0 rad", c, offset=-16)
    top.set(ylabel="Angle (rad)", ylim=(-0.08, 1.14))
    top.legend(loc="lower right", ncol=3)
    add_title(top, f"A 1 rad turn, settled in about {settle_time(run):.0f} seconds",
              "Simulated satellite angle over one 30 s closed-loop run", c)

    bottom.plot(run["time"], sensor_error, "o", label="Sensor error", **dots)
    bottom.plot(run["time"][read], guess_error, color=c["blue"], lw=2, label="Estimate error")
    bottom.set(xlabel="Time (s)", ylabel="Error (rad)", xlim=(0, 30), ylim=(-0.065, 0.065))
    bottom.legend(loc="lower right", bbox_to_anchor=(1, 1), ncol=2)
    add_title(bottom,
              f"The estimate is about {sensor_rms / guess_rms:.0f}× closer than the raw sensor",
              f"RMS error: {guess_rms:.4f} rad against {sensor_rms:.4f} rad", c)
    save(fig, "response", mode)


def draw_tuning(before, after, c, mode):
    fig, ax = plt.subplots(
        figsize=(10, 4.6), gridspec_kw=dict(left=0.08, right=0.97, top=0.83, bottom=0.12))
    ax.plot(before["time"], before["truth"], color=c["orange"], lw=2, label="Before: kd = 0.02")
    ax.plot(after["time"], after["truth"], color=c["blue"], lw=2, label="After: kd = 0.05")
    add_reference(ax, TARGET, "target 1.0 rad", c, offset=-14)

    i = before["truth"].argmax()
    peak = before["time"][i], before["truth"][i]
    ax.plot(*peak, "o", ms=8, color=c["orange"], mec=c["background"], mew=2)
    ax.annotate(f"peaks at {peak[1]:.2f} rad", peak, (10, 4), textcoords="offset points",
                fontsize=10.5)
    i = after["truth"].argmax()
    ax.annotate(f"peaks at {after['truth'][i]:.3f} rad", (after["time"][i], after["truth"][i]),
                (9.2, 0.72), fontsize=10.5, arrowprops=dict(arrowstyle="-", color=c["muted"], lw=0.8))

    ax.set(xlabel="Time (s)", ylabel="True angle (rad)", xlim=(0, 30), ylim=(-0.05, 1.5))
    ax.legend(loc="lower right")
    add_title(ax, "More braking removes the overshoot",
              "Same run with kp = 0.02 and two values of kd", c)
    save(fig, "tuning", mode)


def draw_internals(run, c, mode):
    fig, (torque, wheel, bias) = plt.subplots(
        3, 1, sharex=True, figsize=(10, 8),
        gridspec_kw=dict(hspace=0.62, left=0.09, right=0.97, top=0.91, bottom=0.07))

    torque.plot(run["time"], run["torque"] * 1000, color=c["blue"], lw=1)
    add_reference(torque, 5, "motor limit +5", c)
    add_reference(torque, -5, "motor limit −5", c, offset=-4)
    torque.set(ylabel="mN·m", ylim=(-6.5, 6.5))
    add_title(torque, "Motor torque on the wheel",
              "Hits the limit at the start, brakes, then only makes small corrections", c)

    peak = abs(run["wheel_speed"]).max()
    wheel.plot(run["time"], run["wheel_speed"], color=c["blue"], lw=2)
    wheel.set(ylabel="rad/s")
    add_title(wheel, "Wheel speed",
              f"Peaks at {peak:.1f} rad/s, about {peak / 300:.0%} of the 300 rad/s limit", c)

    bias.plot(run["time"], run["bias"], color=c["blue"], lw=2)
    add_reference(bias, 0.02, "gyro bias at start 0.02", c)
    bias.set(xlabel="Time (s)", ylabel="rad/s", xlim=(0, 30), ylim=(-0.012, 0.028))
    add_title(bias, "Estimated gyro bias",
              "The filter starts at zero and learns the bias while the satellite is turning", c)
    save(fig, "internals", mode)


def draw_seeds(seeds, c, mode):
    fig, ax = plt.subplots(
        figsize=(10, 4.2), gridspec_kw=dict(left=0.08, right=0.97, top=0.81, bottom=0.14))
    bins = np.arange(0, 0.0245, 0.0005)
    ax.hist(seeds["estimate_rms"], bins, color=c["blue"], rwidth=0.82, label="Kalman estimate")
    ax.hist(seeds["sensor_rms"], bins, color=c["orange"], rwidth=0.82, label="Angle sensor")
    ax.set(xlabel="RMS angle error over the run (rad)", ylabel="Runs", xlim=(0, 0.024),
           xticks=[0.005, 0.01, 0.015, 0.02])
    ax.legend(loc="upper center")
    wins = np.sum(seeds["estimate_rms"] < seeds["sensor_rms"])
    add_title(ax, f"{len(seeds):,} runs, each with different noise",
              f"The estimate beat the sensor in {wins:,} of {len(seeds):,} runs", c)
    save(fig, "seeds", mode)


def rotate(points, angle):
    cos, sin = np.cos(angle), np.sin(angle)
    return np.array(points) @ np.array([[cos, sin], [-sin, cos]])


def draw_satellite(ax, angle, wheel_angle, c):
    ax.set_aspect("equal")
    ax.set(xlim=(-2.3, 2.3), ylim=(-2.25, 2.1))
    ax.axis("off")

    x, y = np.cos(TARGET), np.sin(TARGET)
    ax.plot([0, 2.15 * x], [0, 2.15 * y], color=c["muted"], lw=1.3, ls=DASHES)
    ax.text(2.2 * x + 0.06, 2.2 * y - 0.02, "target", color=c["muted"])

    for side in (1, -1):  # solar panels
        panel = [(-0.42, side * 0.72), (0.42, side * 0.72),
                 (0.42, side * 1.45), (-0.42, side * 1.45)]
        ax.add_patch(Polygon(rotate(panel, angle), fc="#17406e", ec=c["blue"], lw=1.2))
        for line in (0.96, 1.21):
            ends = rotate([(-0.42, side * line), (0.42, side * line)], angle)
            ax.plot(ends[:, 0], ends[:, 1], color=c["blue"], lw=0.8)

    body = [(-0.72, -0.72), (0.72, -0.72), (0.72, 0.72), (-0.72, 0.72)]
    ax.add_patch(Polygon(rotate(body, angle), fc=c["grid"], ec=c["text"], lw=1.6, zorder=3))
    start, tip = rotate([(0.72, 0), (1.75, 0)], angle)
    ax.annotate("", tip, start, arrowprops=dict(arrowstyle="-|>", color=c["text"], lw=2), zorder=5)

    ax.add_patch(Circle((0, 0), 0.52, fc=c["background"], ec=c["orange"], lw=3.5, zorder=4))
    for spoke in range(3):
        a = angle + wheel_angle + spoke * np.pi / 3
        ax.plot([-0.5 * np.cos(a), 0.5 * np.cos(a)], [-0.5 * np.sin(a), 0.5 * np.sin(a)],
                color=c["orange"], lw=2, zorder=5)


def draw_frames(times):
    """Draws the GIF frames for these times and returns them as PNG bytes."""
    run, c = load("log"), THEMES["dark"]
    use_theme(c)
    # Real wheel speed would look like a blur, so draw it 12x slower
    wheel_angle = np.cumsum(np.diff(run["time"], prepend=0) * run["wheel_speed"]) / 12

    fig = plt.figure(figsize=(9, 4.2))
    satellite = fig.add_axes([0.01, 0.1, 0.42, 0.82])
    graph = fig.add_axes([0.52, 0.17, 0.45, 0.62])
    fig.text(0.22, 0.03, "wheel rotation drawn at 1/12 speed", ha="center",
             color=c["muted"], fontsize=9)

    frames = []
    for now in times:
        k = np.searchsorted(run["time"], now)
        past = run[: k + 1]
        satellite.clear()
        draw_satellite(satellite, run["truth"][k], wheel_angle[k], c)
        wheel = round(run["wheel_speed"][k], 1) + 0.0  # + 0.0 turns -0.0 into 0.0
        body = round(run["rate"][k], 2) + 0.0
        satellite.text(0, -2.1, f"wheel {wheel:+6.1f} rad/s    body {body:+5.2f} rad/s", ha="center")

        graph.clear()
        graph.plot(past["time"], past["sensor"], "o", ms=4, mew=0, alpha=0.8,
                   color=c["orange"], label="sensor")
        graph.plot(past["time"], past["guess"], color=c["blue"], lw=2.2, label="Kalman estimate")
        graph.plot(past["time"][-1], past["guess"][-1], "o", ms=9, color=c["blue"],
                   mec=c["background"], mew=2)
        graph.axhline(TARGET, color=c["muted"], lw=1.3, ls=DASHES)
        graph.set(xlim=(0, 12.3), ylim=(-0.08, 1.2), xlabel="Time (s)", ylabel="Angle (rad)")
        graph.legend(loc="lower right")
        graph.set_title(f"Simulated 1 rad turn     t = {now:4.1f} s", loc="left",
                        fontsize=13, fontweight="bold", pad=12)

        png = io.BytesIO()
        fig.savefig(png, format="png", dpi=100)
        frames.append(png.getvalue())
    plt.close(fig)
    return frames


def draw_gif():
    times = np.arange(0, 12.01, 0.1)  # s
    with ProcessPoolExecutor(4) as pool:
        parts = pool.map(draw_frames, np.array_split(times, 4))
    frames = [Image.open(io.BytesIO(png)).convert("RGB") for part in parts for png in part]

    palette = frames[-1].quantize(96)  # one palette for all, so colors don't flicker
    frames = [f.quantize(palette=palette, dither=Image.Dither.NONE) for f in frames]
    durations = [50] * (len(frames) - 1) + [2000]  # ms, pause at the end
    frames[0].save(f"{OUT}/demo.gif", save_all=True, append_images=frames[1:],
                   duration=durations, loop=0, optimize=False)


def main():
    run, before, seeds = load("log"), load("log_before"), load("seeds")
    for mode, colors in THEMES.items():
        use_theme(colors)
        draw_response(run, colors, mode)
        draw_tuning(before, run, colors, mode)
        draw_internals(run, colors, mode)
        draw_seeds(seeds, colors, mode)
    draw_gif()


if __name__ == "__main__":
    main()
