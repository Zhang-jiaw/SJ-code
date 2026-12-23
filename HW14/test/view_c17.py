# -*- coding: utf-8 -*-
import os

out = r"D:\SJ\HW14\test\out\b3"
for tag in ("demo", "msvc", "mingw"):
    p = os.path.join(out, "c17_%s.txt" % tag)
    data = open(p, "rb").read()
    print("===== %s (%d bytes) =====" % (tag, len(data)))
    print(data.decode("gbk"))
    print()
