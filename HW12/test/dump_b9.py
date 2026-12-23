for f in [r'D:\SJ\HW12\12-b9-1.cpp', r'D:\SJ\HW12\12-b9-2.c']:
    print('=' * 30, f)
    lines = open(f, encoding='gbk').read().splitlines()
    for i, ln in enumerate(lines, 1):
        if any(k in ln for k in ['#if', '#else', '#endif', 'conio', 'READ_KEY', '请选择', '放弃', '存盘', '游戏存档', '非法', '无法打开']):
            print(i, ln)
