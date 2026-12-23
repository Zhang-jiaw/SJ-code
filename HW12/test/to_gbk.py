pairs = [
    (r'D:\SJ\HW12\test\b9-1-new.cpp', r'D:\SJ\HW12\12-b9-1.cpp'),
    (r'D:\SJ\HW12\test\b9-2-new.c',   r'D:\SJ\HW12\12-b9-2.c'),
]
for src, dst in pairs:
    text = open(src, encoding='utf-8').read()
    text = text.replace('\r\n', '\n').replace('\n', '\r\n')
    open(dst, 'wb').write(text.encode('gbk'))
    print('gbk+crlf written:', dst)
