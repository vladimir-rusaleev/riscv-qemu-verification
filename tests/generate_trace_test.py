import random
import sys

n = int(sys.argv[1])

if n < 7:
    sys.exit("At least 7 instructions are required")

random.seed(42)

def reg():
    return "x" + str(random.randint(5, 11))


ops = """
add sub sll slt sltu xor srl sra or and
addw subw sllw srlw sraw
mul mulh mulhsu mulhu div divu rem remu
mulw divw divuw remw remuw
addi slti sltiu xori ori andi addiw
slli srli srai slliw srliw sraiw
lui auipc
""".split()


print(".text")
print(".globl _start")
print("_start:")

for i in range(5, 12):
    print(f"    addi x{i}, x0, {random.randint(1, 100)}")


for i in range(n - 7):
    if i % len(ops) == 0:
        random.shuffle(ops)

    op = ops[i % len(ops)]

    if op in ("lui", "auipc"):
        print(f"    {op} {reg()}, {random.randrange(1 << 20)}")
        continue

    elif op in ("slli", "srli", "srai"):
        arg = random.randrange(64)

    elif op in ("slliw", "srliw", "sraiw"):
        arg = random.randrange(32)

    elif op in ("addi", "slti", "sltiu", "xori", "ori", "andi", "addiw"):
        arg = random.randint(-2048, 2047)

    else:
        arg = reg()

    print(f"    {op} {reg()}, {reg()}, {arg}")


print("done:")
print("    j done")