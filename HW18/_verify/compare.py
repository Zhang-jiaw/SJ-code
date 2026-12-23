# -*- coding: utf-8 -*-
import subprocess, os, random, glob

root = r"D:\SJ\HW18"
ver = os.path.join(root, "_verify")
off = os.path.join(root, "26271-180101-W1501.第18模块 作业")
b1demo = os.path.join(off, "26271-180101-W1501.附件 18-b1-demo-计算多种图形的面积.exe")
b2demo = os.path.join(off, "26271-180101-W1501.附件 18-b2-demo-矩形法求定积分.exe")

env = os.environ.copy()
env["PATH"] = r"C:\WinLibs\mingw64\bin;" + env["PATH"]

msvc_b1 = sorted(glob.glob(os.path.join(ver, "m_*", "b1.exe")))
msvc_b2 = sorted(glob.glob(os.path.join(ver, "m_*", "b2.exe")))
gcc_b1 = sorted(glob.glob(os.path.join(ver, "gcc_win_b1_c*.exe")))
gcc_b2 = sorted(glob.glob(os.path.join(ver, "gcc_win_b2_c*.exe")))

def run(exe, inp=b""):
    return subprocess.run([exe], input=inp, capture_output=True, timeout=20, env=env).stdout

b1_expected = run(b1demo)
b1_bad = 0
for exe in msvc_b1 + gcc_b1:
    out = run(exe)
    if out != b1_expected:
        b1_bad += 1
        print("B1 MISMATCH", exe, len(out), len(b1_expected))
print("B1 exes checked:", len(msvc_b1 + gcc_b1), "mismatch:", b1_bad)

random.seed(20261223)
tests = []
special = [(0, 1, 2), (0, 0, 10), (-1, 1, 10), (1, 1, 2), (1e-3, 1e-2, 5),
           (0.123456789, 1.987654321, 8), (-3.75, 2.5, 13), (-10, -5, 4),
           (100, 100, 7), (3.2, 3.2, 6), (1e-9, 1e-9, 3), (-1e-9, -1e-9, 4)]
for t in special:
    tests.append((t, t, t))
for _ in range(400):
    trip = []
    for _ in range(3):
        a = round(random.uniform(-30, 30), random.randint(0, 8))
        b = round(random.uniform(-30, 30), random.randint(0, 8))
        if a > b:
            a, b = b, a
        n = random.randint(2, 5000)
        trip.append((a, b, n))
    tests.append(tuple(trip))

def fmt(t):
    return ("%r %r %d\r\n" % t).encode()

b2_exes = msvc_b2 + gcc_b2
mismatch = {e: 0 for e in b2_exes}
for idx, trip in enumerate(tests):
    inp = b"".join(fmt(t) for t in trip)
    expected = run(b2demo, inp)
    for exe in b2_exes:
        out = run(exe, inp)
        if out != expected:
            mismatch[exe] += 1
            if mismatch[exe] <= 2:
                print("B2 MISMATCH", exe, idx, trip)
                print("DEMO", repr(expected[:600]))
                print("OURS", repr(out[:600]))
print("B2 valid cases:", len(tests))
for exe in b2_exes:
    print("B2", os.path.relpath(exe, ver), "mismatch:", mismatch[exe])

invalid_tests = [
    (b"0 1 1\r\n0 1 2\r\n0 1 2\r\n0 1 2\r\n"),
    (b"1 0 10\r\n0 1 2\r\n0 1 2\r\n0 1 2\r\n"),
    (b"0 1 0\r\n0 1 2\r\n0 1 2\r\n0 1 2\r\n"),
    (b"0 1 -5\r\n0 1 2\r\n0 1 2\r\n0 1 2\r\n"),
    (b"0 1 1\r\n1 0 3\r\n0 1 4\r\n0 1 5\r\n0 1 6\r\n"),
    (b"abc\r\n0 1 2\r\n0 1 2\r\n0 1 2\r\n"),
    (b"0 1 1\r\n0 0 10\r\n-1 1 10\r\n0 1 2\r\n"),
]
inv_bad = 0
for i, inp in enumerate(invalid_tests):
    expected = run(b2demo, inp)
    for exe in b2_exes:
        out = run(exe, inp)
        if out != expected:
            inv_bad += 1
            if inv_bad <= 3:
                print("INVALID MISMATCH", exe, i)
                print("INP", repr(inp))
                print("DEMO", repr(expected[:800]))
                print("OURS", repr(out[:800]))
print("B2 invalid/retry tests:", len(invalid_tests) * len(b2_exes), "mismatch:", inv_bad)