# -*- coding: utf-8 -*-
import subprocess

exe = r"D:\SJ\HW14\test\msvc\14-b2.exe"
feed = b"\r\n2\r\n"
p = subprocess.run([exe], input=feed, stdout=subprocess.PIPE,
                   stderr=subprocess.STDOUT)
lines = p.stdout.decode("gbk").split("\r\n")
for i, ln in enumerate(lines):
    print("[%2d] %s" % (i, ln))
