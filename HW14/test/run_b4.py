# -*- coding: utf-8 -*-
import os
import shutil
import subprocess

test = r"D:\SJ\HW14\test"
out = os.path.join(test, "out", "b4")
os.makedirs(out, exist_ok=True)

exes = {
    "demo": r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b4-demo-ping命令参数分析.exe",
    "msvc": os.path.join(test, "msvc", "14-b4.exe"),
    "mingw": os.path.join(test, "mingw", "14-b4.exe"),
}

# 无参数 usage 单独归一化处理
def runNoArgs():
    tmp = os.path.join(test, "b4same")
    os.makedirs(tmp, exist_ok=True)
    tgt = os.path.join(tmp, "run.exe")
    res = {}
    for key, src in exes.items():
        shutil.copyfile(src, tgt)
        p = subprocess.run([tgt], stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT)
        res[key] = p.stdout
    return res

cases = [
    ("c02", "www.sohu.com"),
    ("c03", "192.168.1.256"),
    ("c04", ".168.1.230"),
    ("c05", "192.168..230"),
    ("c06", "192.168.1"),
    ("c07", "192.168.1."),
    ("c08", "-n"),
    ("c09", "192.168.1.10"),
    ("c10", "-x 192.168.1.10"),
    ("c11", "n 192.168.1.10"),
    ("c12", "-l 192.168.1.10"),
    ("c13", "-t -l 192.168.1.10"),
    ("c14", "-l 31 192.168.1.10"),
    ("c15", "-l 1024 192.168.1.10"),
    ("c16", "-l abc 192.168.1.10"),
    ("c17", "-l 1024 -t 192.168.1.10"),
    ("c18", "-t -l 1024 192.168.1.10"),
    ("c19", "-t -n 192.168.1.10"),
    ("c20", "-t -n 2048 192.168.1.10"),
    ("c21", "-n -12 192.168.1.10"),
    ("c22", "-l 256 -n 20 -l 512 192.168.1.10"),
    ("c23", "-t -n 20 -l 256 192.168.1.10"),
    ("c24", "-t -n -l 256 192.168.1.10"),
    ("c25", "-t -n 20 -l 192.168.1.10"),
    ("c26", "-n 20 -l 256 -t -n 10 192.168.1.10"),
    ("c27", "-w 192.168.80.230"),
    ("c28", "-n 70000 -l 10 -t -l 128 192.168.80.230"),
]

def run(exe, args):
    p = subprocess.run([exe] + args.split(),
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return p.stdout

passed = 0
total = 0

# c01 无参数 usage
no = runNoArgs()
total += 1
if no["demo"] == no["msvc"] and no["demo"] == no["mingw"]:
    passed += 1
    print("c01 PASS usage (%d bytes)" % len(no["demo"]))
else:
    print("c01 FAIL usage", len(no["demo"]), len(no["msvc"]), len(no["mingw"]))

for cid, args in cases:
    d = run(exes["demo"], args)
    m = run(exes["msvc"], args)
    g = run(exes["mingw"], args)
    with open(os.path.join(out, cid + "_demo.txt"), "wb") as f:
        f.write(d)
    with open(os.path.join(out, cid + "_msvc.txt"), "wb") as f:
        f.write(m)
    with open(os.path.join(out, cid + "_mingw.txt"), "wb") as f:
        f.write(g)
    total += 1
    if d == m and d == g:
        passed += 1
        print("%s PASS (%d bytes)" % (cid, len(d)))
    else:
        print("%s FAIL sizes d=%d m=%d g=%d" % (cid, len(d), len(m), len(g)))

print("=== b4: %d/%d passed ===" % (passed, total))
