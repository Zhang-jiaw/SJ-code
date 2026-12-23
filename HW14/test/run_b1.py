# -*- coding: utf-8 -*-
import os
import subprocess

test = r"D:\SJ\HW14\test"
out = os.path.join(test, "out", "b1")
os.makedirs(out, exist_ok=True)

exes = {
    "demo": r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b1-demo-位运算表示10个独立开关.exe",
    "msvc": os.path.join(test, "msvc", "14-b1.exe"),
    "mingw": os.path.join(test, "mingw", "14-b1.exe"),
}

# 覆盖：合法ON/OFF、大小写、空格变体、错误开关、错误on/off、Q退出
feed = "\r\n".join([
    "D on",
    "G ON",
    "j On",
    "g off",
    "b OK",
    "x off",
    "A   on",
    "Q on",
    "",
])
feed = feed.encode("gbk")

outs = {}
for key, exe in exes.items():
    p = subprocess.run([exe], input=feed,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    outs[key] = p.stdout
    with open(os.path.join(out, key + ".txt"), "wb") as f:
        f.write(p.stdout)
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
                if shown >= 10:
                    break
        if len(d) != len(outs[key]):
            print("  length demo=%d %s=%d" % (len(d), key, len(outs[key])))
