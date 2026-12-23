# -*- coding: utf-8 -*-
import os
import subprocess

test = r"D:\SJ\HW14\test"
out = os.path.join(test, "out", "b2")
os.makedirs(out, exist_ok=True)

exes = {
    "demo": r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b2-demo-斗地主发牌.exe",
    "msvc": os.path.join(test, "msvc", "14-b2.exe"),
    "mingw": os.path.join(test, "mingw", "14-b2.exe"),
}

# 先回车（getchar 读到换行），再输入地主编号 2
feed = b"\r\n2\r\n"

for key, exe in exes.items():
    p = subprocess.run([exe], input=feed,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    with open(os.path.join(out, key + ".txt"), "wb") as f:
        f.write(p.stdout)
    print("==== %s (return %d, %d bytes) ====" % (key, p.returncode, len(p.stdout)))
    print(p.stdout.decode("gbk", errors="replace"))
    print()
