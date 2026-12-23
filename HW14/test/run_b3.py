# -*- coding: utf-8 -*-
import os
import subprocess

test = r"D:\SJ\HW14\test"
out = os.path.join(test, "out", "b3")
os.makedirs(out, exist_ok=True)

demo = r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b3-demo-作业检查参数分析.exe"
msvc = os.path.join(test, "msvc", "14-b3.exe")
mingw = os.path.join(test, "mingw", "14-b3.exe")

longSrc = "13-b1-012345678901234567890123456789.cpp"
longOut = "result-012345678901234567890123456789.txt"

cases = [
    ("c01", "2559999 2559998 13-b1.cpp 80 screen"),
    ("c02", "2559999 2559998 all 75 all.dat"),
    ("c03", "2559999 all 13-b1.cpp 80 screen"),
    ("c04", "2559999 all all 70 all.txt"),
    ("c05", "all all all 85 final.dat"),
    ("c06", "2559999 2559998 13-b1.cpp 50 screen"),
    ("c07", "all 2559998 all 85 final.dat"),
    ("c08", "255abcd 2559998 13-b1.cpp 80 screen"),
    ("c09", "2559999 25599998 13-b1.cpp 80 screen"),
    ("c10", "255abcd 25599998 13-b1.cpp 80 screen"),
    ("c11", "2559999 25500000 13-b1.cpp 75 result.txt"),
    ("c12", "25599999 25500000 13-b1.cpp 75 result.txt"),
    ("c13", "255999A 25500000 13-b1.cpp 75 result.txt"),
    ("c14", "all 25500000 13-b1.cpp 75 " + longOut),
    ("c15", "2559999 2559998 " + longSrc + " 80 screen"),
    ("c16", "2559999 2559998 13-b1.cpp 75 " + longOut),
    ("c17", "2559999 2559998 13-b1.cpp 80"),
]

def run(exe, args):
    # 直接调用 exe，参数拆成列表由 Python 处理引号，避免 cmd 重复转义
    p = subprocess.run([exe] + args.split(),
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return p.stdout

total = 0
passed = 0
for cid, args in cases:
    d = run(demo, args)
    m = run(msvc, args)
    g = run(mingw, args)
    with open(os.path.join(out, cid + "_demo.txt"), "wb") as f:
        f.write(d)
    with open(os.path.join(out, cid + "_msvc.txt"), "wb") as f:
        f.write(m)
    with open(os.path.join(out, cid + "_mingw.txt"), "wb") as f:
        f.write(g)
    total += 1
    okm = (d == m)
    okg = (d == g)
    if okm and okg:
        passed += 1
        print("%s PASS (%d bytes)" % (cid, len(d)))
    else:
        print("%s FAIL msvc=%s mingw=%s sizes d=%d m=%d g=%d"
              % (cid, okm, okg, len(d), len(m), len(g)))

print("=== b3: %d/%d passed ===" % (passed, total))
