# -*- coding: utf-8 -*-
import subprocess

demo = r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b2-demo-斗地主发牌.exe"
feed = b"\r\n2\r\n"
p = subprocess.run([demo], input=feed, stdout=subprocess.PIPE,
                   stderr=subprocess.STDOUT)
lines = p.stdout.decode("gbk").split("\r\n")
for i, ln in enumerate(lines):
    print("[%2d] %s" % (i, ln))
