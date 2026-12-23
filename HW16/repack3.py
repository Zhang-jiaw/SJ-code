import zipfile, pathlib, sys

orig = pathlib.Path(r"C:\Users\HP\Desktop\26271-160101-W1101.第16模块 作业 - 基础知识题 - 转换构造与类型转换.pptx")
src = pathlib.Path(r"D:\SJ\HW16\pptx_extract\src")
out = pathlib.Path(r"D:\SJ\HW16\test_partial.pptx")
only = sys.argv[1].split(",") if len(sys.argv) > 1 else []
modified = {f"ppt/slides/slide{i}.xml" for i in only}

if out.exists():
    out.unlink()
zin = zipfile.ZipFile(orig)
with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as zout:
    for item in zin.infolist():
        data = zin.read(item.filename)
        if item.filename in modified:
            local = src / "ppt" / pathlib.Path(item.filename).relative_to("ppt")
            data = local.read_bytes()
        zout.writestr(item, data)
zin.close()
print("packed only:", only)
