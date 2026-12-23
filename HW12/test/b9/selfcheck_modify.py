import subprocess, os, shutil, hashlib, struct

base = r'D:\SJ\HW12\test\b9'
src_dat = os.path.join(base, 'game.dat')
orig = open(src_dat, 'rb').read()

os.environ['PATH'] = r'C:\WinLibs\mingw64\bin;' + os.environ['PATH']

def run(exe, seq, work):
    shutil.copy(src_dat, os.path.join(work, 'game.dat'))
    p = subprocess.run([os.path.join(base, exe), '--modify'],
                       cwd=work, input=seq.encode('gbk'),
                       capture_output=True)
    return p

def sha(work):
    return hashlib.sha256(open(os.path.join(work, 'game.dat'), 'rb').read()).hexdigest()

orig_hash = hashlib.sha256(orig).hexdigest()

exes = ['b9-1-test.exe', 'b9-2-test.exe']

# 场景A: 选 b(生命)=5000 存盘退出
work = os.path.join(base, 'mtestA')
os.makedirs(work, exist_ok=True)
for exe in exes:
    run(exe, 'b\r\n5000\r\n1\r\n', work)
    data = open(os.path.join(work, 'game.dat'), 'rb').read()
    hp = struct.unpack('<H', data[16:18])[0]
    print(exe, 'A saved hp=', hp, 'hp==5000=', hp == 5000)
    # 还原
    shutil.copy(src_dat, os.path.join(work, 'game.dat'))

# 场景B: 金钱超范围 -> 拒绝, 放弃退出不写盘
work = os.path.join(base, 'mtestB')
os.makedirs(work, exist_ok=True)
for exe in exes:
    run(exe, 'f\r\n999999999\r\n0\r\n', work)
    print(exe, 'B rejected unchanged=', sha(work) == orig_hash)
    shutil.copy(src_dat, os.path.join(work, 'game.dat'))

# 场景C: 直接放弃退出
work = os.path.join(base, 'mtestC')
os.makedirs(work, exist_ok=True)
for exe in exes:
    run(exe, '0\r\n', work)
    print(exe, 'C abort unchanged=', sha(work) == orig_hash)
    shutil.copy(src_dat, os.path.join(work, 'game.dat'))
