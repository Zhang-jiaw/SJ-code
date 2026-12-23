import pathlib, subprocess

base = pathlib.Path(r"D:\SJ\HW16")
vardir = base / "test" / "var"
src = (base / "16-b1-8.cpp").read_text(encoding="utf-8", errors="replace")
head = src[: src.index("int main()")]
main = "int main()\n{\n\tComplex c1(3,4), c3;\n\n\tc3 = 2.5 + c1;\n\tc3.display();\n\n\treturn 0;\n}\n"
(vardir / "16-b1-8_e3.cpp").write_text(head + main, encoding="utf-8")
print("written")
