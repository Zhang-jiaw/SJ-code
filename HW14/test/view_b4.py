# -*- coding: utf-8 -*-
import os
import shutil
import subprocess

test = r"D:\SJ\HW14\test"
exes = {
    "demo": r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b4-demo-ping命令参数分析.exe",
    "msvc": os.path.join(test, "msvc", "14-b4.exe"),
}

# c11
print("===== c11: n 192.168.1.10 =====")
for key, exe in exes.items():
    p = subprocess.run([exe, "n", "192.168.1.10"],
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    print("--- %s (%d) ---" % (key, len(p.stdout)))
    print(p.stdout.decode("gbk", errors="replace"))

# c01 usage (归一化)
print("===== c01 usage (normalized) =====")
tmp = os.path.join(test, "b4same")
tgt = os.path.join(tmp, "run.exe")
for key, src in exes.items():
    shutil.copyfile(src, tgt)
    p = subprocess.run([tgt], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    print("--- %s (%d) ---" % (key, len(p.stdout)))
    print(p.stdout.decode("gbk", errors="replace"))
