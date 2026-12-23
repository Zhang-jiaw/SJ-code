import subprocess, os, shutil, hashlib

base = r'D:\SJ\HW12\test\b9'
src_dat = os.path.join(base, 'game.dat')
orig = open(src_dat, 'rb').read()
os.environ['PATH'] = r'C:\WinLibs\mingw64\bin;' + os.environ['PATH']

def run(exe, seq, work):
    shutil.copy(src_dat, os.path.join(work, 'game.dat'))
    return subprocess.run([os.path.join(base, exe), '--modify'],
                          cwd=work, input=seq.encode('gbk'), capture_output=True)

exes = ['b9-1-test.exe', 'b9-2-test.exe']

# 场景D: 改昵称 -> 存盘
work = os.path.join(base, 'mtestD')
os.makedirs(work, exist_ok=True)
for exe in exes:
    run(exe, 'a\r\nHero7\r\n1\r\n', work)
    data = open(os.path.join(work, 'game.dat'), 'rb').read()
    name = data[0:16].split(b'\x00')[0].decode('gbk')
    print(exe, 'D name=', repr(name), '==Hero7=', name == 'Hero7')
    shutil.copy(src_dat, os.path.join(work, 'game.dat'))

# 场景E: 非法键 z 被拒绝, 之后合法存盘退出 (选 s 魔法值=123)
work = os.path.join(base, 'mtestE')
os.makedirs(work, exist_ok=True)
for exe in exes:
    p = run(exe, 'z\r\ns\r\n123\r\n1\r\n', work)
    data = open(os.path.join(work, 'game.dat'), 'rb').read()
    mana = int.from_bytes(data[56:58], 'little')
    print(exe, 'E exitcode=', p.returncode, 'mana=', mana)
    shutil.copy(src_dat, os.path.join(work, 'game.dat'))
