import sys

filename = sys.argv[1]
error = sys.argv[2]
step = int(sys.argv[3])

with open(filename) as f:
    lines = f.readlines()

start = 0

for i, line in enumerate(lines):
    if int(line.split()[3], 16) == 0x80000000:
        start = i
        break
else:
    sys.exit("Start address not found")

index = start + step - 1

if step < 1 or index >= len(lines) - 1:
    sys.exit("Invalid instruction number")

fields = lines[index].split()

if error == "value":
    fields[6] = hex(int(fields[6], 16) ^ 1)

elif error == "rd":
    rd = int(fields[5][1:])
    fields[5] = "x" + str(rd + 1)

elif error == "pc":
    fields[3] = hex(int(fields[3], 16) + 4)

elif error == "insn":
    word = int(fields[4][1:-1], 16)
    fields[4] = f"(0x{word ^ (1 << 20):08x})"

elif error == "delete":
    del lines[index]

else:
    sys.exit("Unknown error type")

if error != "delete":
    lines[index] = " ".join(fields) + "\n"

with open("build/spike-bad.log", "w") as f:
    f.writelines(lines)