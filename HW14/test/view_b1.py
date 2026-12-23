# -*- coding: utf-8 -*-
import os

out = r"D:\SJ\HW14\test\out\b1"
for key in ("demo", "msvc"):
    with open(os.path.join(out, key + ".txt"), "rb") as f:
        data = f.read()
    print("================ %s ================" % key)
    # 用 \r\n 分行显示，保留行尾空格
    text = data.decode("gbk", errors="replace")
    lines = text.split("\r\n")
    for idx, ln in enumerate(lines):
        print("[%2d] %s" % (idx, repr(ln)))
    print()
