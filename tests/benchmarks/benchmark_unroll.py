import csv
import os
import statistics
import subprocess
import time


tests = [
    "check",
    "sbg64tau1",
    "kuzn64esx",
    "sbg64lin1",
]

qemu = {
    "tcg": "./build/check-qemu/qemu-system-riscv64",
    "helper": "./build/helper-qemu/qemu-system-riscv64",
    "unroll": "./build/unroll-qemu/qemu-system-riscv64",
}

runs = 12

env = os.environ.copy()
env.pop("SPIKE_TRACE", None)
env.pop("SPIKE_VERBOSE", None)


def run_test(version, test):
    command = [
        qemu[version],
        "-M", "virt",
        "-cpu", "rv64,xcheck=on,xkgost=on",
        "-m", "64M",
        "-nographic",
        "-bios", "none",
        "-kernel", f"build/benchmarks/{test}.elf",
    ]

    start = time.perf_counter()

    subprocess.run(command, check=True, env=env)

    return time.perf_counter() - start


with open("build/benchmarks/unroll.csv", "w", newline="") as file:
    writer = csv.writer(file)
    writer.writerow(["instruction", "run", "tcg", "helper", "unroll"])

    for test in tests:
        print(f"\n{test}")

        times = {
            "tcg": [],
            "helper": [],
            "unroll": [],
        }

        versions = ["tcg", "helper", "unroll"]

        print("Warm-up")

        for version in versions:
            run_test(version, test)

        for i in range(runs):
            result = {}

            for version in versions:
                elapsed = run_test(version, test)

                times[version].append(elapsed)
                result[version] = elapsed

            writer.writerow([
                test,
                i + 1,
                result["tcg"],
                result["helper"],
                result["unroll"],
            ])

            file.flush()

            print(
                f"{i + 1}: "
                f"TCG = {result['tcg']:.4f}, "
                f"Helper = {result['helper']:.4f}, "
                f"Unroll = {result['unroll']:.4f}"
            )

            versions = versions[1:] + versions[:1]

        tcg = statistics.median(times["tcg"])
        helper = statistics.median(times["helper"])
        unroll = statistics.median(times["unroll"])

        print()
        print(f"TCG median:    {tcg:.4f} s")
        print(f"Helper median: {helper:.4f} s")
        print(f"Unroll median: {unroll:.4f} s")

        print()
        print(f"TCG vs Helper:    {helper / tcg:.2f}x")
        print(f"Unroll vs Helper: {helper / unroll:.2f}x")
        print(f"TCG vs Unroll:    {unroll / tcg:.2f}x")