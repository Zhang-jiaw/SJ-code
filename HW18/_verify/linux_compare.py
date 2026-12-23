# -*- coding: utf-8 -*-
import json, os, subprocess

ver = "/mnt/d/SJ/HW18/_verify"
data = json.load(open(os.path.join(ver, "linux_cases.json")))
b1_expected = bytes.fromhex(data["b1"]).replace(b"\r\n", b"\n")
for std in ("c11", "c14", "c17", "c20"):
    exe = os.path.join(ver, "linux", "b1_" + std)
    out = subprocess.run([exe], capture_output=True).stdout
    print("LINUX B1", std, "match", out == b1_expected, "len", len(out), len(b1_expected))

for std in ("c11", "c14", "c17", "c20"):
    exe = os.path.join(ver, "linux", "b2_" + std)
    bad = 0
    for i, case in enumerate(data["cases"]):
        inp = bytes.fromhex(case["inp"])
        exp = bytes.fromhex(case["out"]).replace(b"\r\n", b"\n")
        out = subprocess.run([exe], input=inp, capture_output=True).stdout
        if out != exp:
            bad += 1
            if bad <= 2:
                print("LINUX B2 MISMATCH", std, i)
                print("DEMO", repr(exp[:500]))
                print("OURS", repr(out[:500]))
    print("LINUX B2", std, "cases", len(data["cases"]), "mismatch", bad)