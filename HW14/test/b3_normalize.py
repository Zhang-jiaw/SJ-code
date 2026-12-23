# -*- coding: utf-8 -*-
import os
import shutil
import subprocess

test = r"D:\SJ\HW14\test"
demo = r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b3-demo-作业检查参数分析.exe"
srcs = {
    "demo": demo,
    "msvc": os.path.join(test, "msvc", "14-b3.exe"),
    "mingw": os.path.join(test, "mingw", "14-b3.exe"),
}
args = "2559999 2559998 13-b1.cpp 80".split()
outputs = {}
for key, exe in srcs.items():
    d = os.path.join(test, "b3norm", key)
    os.makedirs(d, exist_ok=True)
    target = os.path.join(d, "run.exe")
    shutil.copyfile(exe, target)
    # 在该目录内用相对名 run.exe 调用，argv[0] 相同
    p = subprocess.run(["run.exe"] + args, cwd=d,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       shell=True)
    outputs[key] = p.stdout
    print("%s: %d bytes" % (key, len(p.stdout)))

base = outputs["demo"]
for key in ("msvc", "mingw"):
    print("demo vs %s: %s"
          % (key, "IDENTICAL" if outputs[key] == base else "DIFFER"))
