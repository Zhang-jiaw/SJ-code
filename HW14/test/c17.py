# -*- coding: utf-8 -*-
import os
import shutil
import subprocess

tmp = r"D:\SJ\HW14\test\same2"
os.makedirs(tmp, exist_ok=True)
target = os.path.join(tmp, "run.exe")

exes = {
    "demo": r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b3-demo-作业检查参数分析.exe",
    "msvc": r"D:\SJ\HW14\test\msvc\14-b3.exe",
    "mingw": r"D:\SJ\HW14\test\mingw\14-b3.exe",
}

# 少参数触发 usage
args = ["2559999", "2559998", "13-b1.cpp", "80"]
outs = {}
for key, src in exes.items():
    shutil.copyfile(src, target)
    p = subprocess.run([target] + args,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    outs[key] = p.stdout
    print(key, len(p.stdout))

d = outs["demo"]
for key in ("msvc", "mingw"):
    if d == outs[key]:
        print("demo vs %s: IDENTICAL" % key)
    else:
        print("demo vs %s: DIFFER" % key)
        n = min(len(d), len(outs[key]))
        shown = 0
        for i in range(n):
            if d[i] != outs[key][i]:
                print("  byte %d: demo=%02X %s=%02X"
                      % (i, d[i], key, outs[key][i]))
                shown += 1
                if shown >= 8:
                    break
