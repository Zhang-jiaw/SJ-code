import re, os, subprocess

src_dir = r'D:\SJ\HW12'
test_dir = r'D:\SJ\HW12\test\b9'

pairs = [
    ('12-b9-1.cpp', 'b9-1-test.cpp'),
    ('12-b9-2.c',   'b9-2-test.c'),
]
block = re.compile(r'#if defined\(_WIN32\)\s*\r?\n#include <conio\.h>\s*\r?\n#define READ_KEY\(\) _getch\(\)\s*\r?\n#else\s*\r?\n#define READ_KEY\(\) getchar\(\)\s*\r?\n#endif', re.M)

for orig, test in pairs:
    text = open(os.path.join(src_dir, orig), encoding='gbk').read()
    text2 = block.sub('#define READ_KEY() getchar()', text)
    open(os.path.join(test_dir, test), 'wb').write(text2.encode('gbk'))
    print('test variant:', test, 'replaced=', text2 != text)
