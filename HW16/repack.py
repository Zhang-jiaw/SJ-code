import zipfile, pathlib

src = pathlib.Path(r"D:\SJ\HW16\pptx_extract\src")
out = pathlib.Path(r"D:\SJ\HW16\HW16-作业作答.pptx")
if out.exists():
    out.unlink()
with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
    for f in src.rglob("*"):
        if f.is_file():
            z.write(f, f.relative_to(src).as_posix())
print("packed:", out, out.stat().st_size)
