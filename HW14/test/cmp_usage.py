# -*- coding: utf-8 -*-
import re

gbk = 'gbk'

# 附件 usage 函数源码（GBK文件）
with open(r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b3的usage函数.cpp", 'rb') as f:
    refsrc = f.read().decode(gbk)

# 我写的 b3 源码（GBK文件）
with open(r"D:\SJ\HW14\14-b3.cpp", 'rb') as f:
    mysrc = f.read().decode(gbk)

def extract_strings(src):
    # 提取所有双引号字符串字面量
    return re.findall(r'"([^"]*)"', src)

ref = extract_strings(refsrc)
mine = extract_strings(mysrc)

print("=== reference usage strings ===")
for s in ref:
    print(repr(s))
print("=== my strings ===")
for s in mine:
    print(repr(s))

# 逐字符对比第一个 usage 行（含中文）
refline = [s for s in ref if 'Usage' in s or '学号' in s]
myline = [s for s in mine if 'Usage' in s or '学号' in s]
for a, b in zip(refline, myline):
    if a == b:
        print("SAME:", a)
    else:
        print("DIFFER:")
        print("  ref:", repr(a))
        print("  my :", repr(b))
        for i, (ca, cb) in enumerate(zip(a, b)):
            if ca != cb:
                print("  char %d: ref=%r (gbk %s) my=%r (gbk %s)" %
                      (i, ca, ca.encode(gbk).hex(), cb, cb.encode(gbk).hex()))
        if len(a) != len(b):
            print("  length: ref=%d my=%d" % (len(a), len(b)))
