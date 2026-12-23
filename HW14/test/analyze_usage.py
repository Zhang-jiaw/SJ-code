# -*- coding: utf-8 -*-
import os
import shutil
import subprocess

test = r"D:\SJ\HW14\test"
demo = r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b4-demo-ping命令参数分析.exe"
tmp = os.path.join(test, "b4same")
tgt = os.path.join(tmp, "run.exe")
shutil.copyfile(demo, tgt)
p = subprocess.run([tgt], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
gbk = "gbk"
text = p.stdout.decode(gbk)
lines = text.split("\r\n")
for ln in lines:
    # 显示每个字符的位置（中文按2宽度计）
    width = 0
    positions = []
    for ch in ln:
        if ord(ch) > 127:
            w = 2
        else:
            w = 1
        positions.append((width, ch))
        width += w
    print("LINE: %r" % ln)
    print("  visual width=%d" % width)
    # 打印非空格字符的起始列
    tokens = []
    cur = ""
    start = None
    width = 0
    for ch in ln:
        w = 2 if ord(ch) > 127 else 1
        if ch == ' ':
            if cur:
                tokens.append((start, cur))
                cur = ""
            start = None
        else:
            if start is None:
                start = width
            cur += ch
        width += w
    if cur:
        tokens.append((start, cur))
    print("  tokens(col,text): %s" % tokens)
    print()
