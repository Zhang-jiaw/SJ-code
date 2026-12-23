import re, pathlib

d = pathlib.Path(r"D:\SJ\HW16\pptx_extract\src\ppt\slides")
for i in range(4, 12):
    f = d / f"slide{i}.xml"
    t = f.read_text(encoding="utf-8")
    runs = re.findall(r"<a:t>(_+)</a:t>", t)
    print(f"slide{i}: {len(runs)} placeholders")
    for j, r in enumerate(runs):
        print(f"   [{j}] len={len(r)}")
