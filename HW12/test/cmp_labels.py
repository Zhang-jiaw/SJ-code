import re
old = open(r'D:\SJ\HW12\12-b9-1.cpp', encoding='gbk').read()
new = open(r'D:\SJ\HW12\test\b9-1-new.cpp', encoding='utf-8').read()

def labels(src):
    out = []
    for line in src.splitlines():
        m = re.search(r'"(.*?)"', line)
        if m and ('：' in m.group(1)):
            out.append(m.group(1))
    return out

o = labels(old)
n = labels(new)
print('old', len(o), 'new', len(n))
for a, b in zip(o, n):
    print('OK  ' if a == b else 'DIFF', repr(a), repr(b))
