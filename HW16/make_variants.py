import re, os, subprocess, pathlib

base = pathlib.Path(r"D:\SJ\HW16")
vardir = base / "test" / "var"
vardir.mkdir(parents=True, exist_ok=True)

E1 = "\tc3 = c1 + Complex(2.5);\n\tc3.display();\n"
E2 = "\tc3 = c1 + 2.5;\n\tc3.display();\n"
E3 = "\tc3 = 2.5 + c1;\n\tc3.display();\n"

variants = {"v1": E1, "v12": E1 + E2, "v123": E1 + E2 + E3}

for src in sorted(base.glob("16-b1-[1-8].cpp")):
    text = src.read_text(encoding="utf-8", errors="replace")
    head = text[: text.index("int main()")]
    for vname, body in variants.items():
        main = "int main()\n{\n\tComplex c1(3,4), c3;\n\n" + body + "\n\treturn 0;\n}\n"
        out = vardir / f"{src.stem}_{vname}.cpp"
        out.write_text(head + main, encoding="utf-8")
print("done")
