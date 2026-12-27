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
}

runs = 10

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

    end = time.perf_counter()

    return end - start


with open("build/benchmarks/results.csv", "w", newline="") as file:
    writer = csv.writer(file)
    writer.writerow(["instruction", "run", "tcg", "helper"])

    for test in tests:
        print(f"\n{test}")

        tcg_times = []
        helper_times = []

        run_test("tcg", test)
        run_test("helper", test)

        for i in range(runs):
            if i % 2 == 0:
                tcg = run_test("tcg", test)
                helper = run_test("helper", test)
            else:
                helper = run_test("helper", test)
                tcg = run_test("tcg", test)

            tcg_times.append(tcg)
            helper_times.append(helper)

            writer.writerow([test, i + 1, tcg, helper])

            print(f"{i + 1}: TCG = {tcg:.4f}, Helper = {helper:.4f}")

        tcg_median = statistics.median(tcg_times)
        helper_median = statistics.median(helper_times)

        speedup = helper_median / tcg_median

        print(f"TCG median:    {tcg_median:.4f} s")
        print(f"Helper median: {helper_median:.4f} s")
        print(f"TCG speedup:   {speedup:.2f}x")