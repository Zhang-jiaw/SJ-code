import subprocess, os, hashlib

os.environ['PATH'] = r'C:\WinLibs\mingw64\bin;' + os.environ['PATH']

base_dir = r'D:\SJ\HW12\test\b9'
ref = open(os.path.join(base_dir, 'demo_read_gbk.txt'), 'rb').read()

exes = [
    '12-b9-1.exe', '12-b9-1_gcc.exe',
    '12-b9-2.exe', '12-b9-2_gcc.exe',
]
for e in exes:
    p = subprocess.run([os.path.join(base_dir, e), '--read'],
                       cwd=base_dir, capture_output=True)
    out = p.stdout
    match = out == ref
    print(e, 'match=', match, 'len=', len(out), 'ref=', len(ref))
    if not match:
        for i, (a, b) in enumerate(zip(out, ref)):
            if a != b:
                print('  first diff at', i, hex(a), hex(b))
                break
