# -*- coding: utf-8 -*-
import subprocess

demo = r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b3-demo-作业检查参数分析.exe"
full = '"%s" 2559999 2559998 13-b1.cpp 80 screen' % demo
p = subprocess.run([r"C:\Windows\System32\cmd.exe", "/c", full],
                   stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
print("returncode", p.returncode)
print("len", len(p.stdout))
print(repr(p.stdout[:400]))
