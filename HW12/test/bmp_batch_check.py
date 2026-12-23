import subprocess, os, struct, glob

img_dir = r'D:\SJ\HW12\test\bmp_imgs\26271-120107-W1101.附件 12-b10-测试用图片文件'
exe = r'D:\SJ\HW12\test\bmp_selfcheck.exe'
os.environ['PATH'] = r'C:\WinLibs\mingw64\bin;' + os.environ['PATH']

bad = 0
for f in sorted(glob.glob(os.path.join(img_dir, '*.bmp'))):
    raw = open(f, 'rb').read()
    w, h = struct.unpack('<ii', raw[18:26])
    bpp = struct.unpack('<H', raw[28:30])[0]
    nh = abs(h)
    p = subprocess.run([exe, f], capture_output=True)
    out = p.stdout.decode('gbk', errors='ignore')
    import re
    pts = None
    m = re.search(r'points=(\d+)', out)
    if m:
        pts = int(m.group(1))
    expect = w * nh
    ok = pts == expect
    if not ok:
        bad += 1
    print(os.path.basename(f), 'bpp=', bpp, 'w=', w, 'h=', nh, 'points=', pts, 'expect=', expect, 'OK' if ok else 'BAD')

print('BAD=', bad)
