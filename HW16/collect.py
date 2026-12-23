import subprocess, pathlib, re

vardir = pathlib.Path(r"D:\SJ\HW16\test\var")
rows = []
for cpp in sorted(vardir.glob("16-b1-*.cpp")):
    stem = cpp.stem
    for compiler, exe_suffix in (("msvc", ".exe"), ("gcc", "_gcc.exe")):
        log = vardir / f"{stem}_{compiler}.log"
        exe = vardir / f"{stem}{exe_suffix}"
        logtxt = log.read_text(encoding="utf-8", errors="replace") if log.exists() else ""
        errs = [ln for ln in logtxt.splitlines() if re.search(r"error|错误", ln)]
        status = "OK" if exe.exists() else "FAIL"
        out = ""
        if exe.exists():
            r = subprocess.run([str(exe)], capture_output=True, text=True, timeout=10)
            out = (r.stdout + r.stderr).strip()
        rows.append((stem, compiler, status, " | ".join(errs[:2]), out))

for r in rows:
    print(" || ".join(r))
