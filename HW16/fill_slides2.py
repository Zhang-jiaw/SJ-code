# -*- coding: utf-8 -*-
import re, pathlib

SRC = pathlib.Path(r"D:\SJ\HW16\pptx_extract\src\ppt\slides")
BLUE = "0000FF"

def esc(s):
    return s.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")

def answer_run(text, sz="1200"):
    return (f'<a:r><a:rPr lang="zh-CN" altLang="en-US" sz="{sz}" b="1" dirty="0">'
            f'<a:solidFill><a:srgbClr val="{BLUE}"/></a:solidFill>'
            '<a:latin typeface="+mn-ea"/></a:rPr>'
            f'<a:t>{esc(text)}</a:t></a:r>')

# ---- slide12: 三个空段落填答案 ----
f12 = SRC / "slide12.xml"
t = f12.read_text(encoding="utf-8")
ans12 = [
    "新增了友元重载 operator+(const double&, const Complex&)，实参 2.5(double) 与 c1(Complex) 与其形参精确匹配，不需要任何隐式类型转换，重载解析直接选中该重载，不会再在两条转换路径之间产生歧义。",
    "5.5+4i。该友元返回 Complex(d1+c2.real, c2.imag)，实部 2.5+3=5.5，虚部保持 4。",
    "第8题没有 double+Complex 重载，编译器只能在“转换构造→成员+”与“类型转换函数→double+double”两条等价路径间选择，故报歧义；即便取 double 路径也只得 5.5+0i。第9题提供了精确匹配的 double+Complex 友元重载，优先级最高，编译通过并按复数规则相加，得 5.5+4i。",
]
empty_p = '<a:p><a:pPr lvl="0" algn="l"/><a:endParaRPr lang="zh-CN" altLang="en-US" sz="1600" b="1" dirty="0"><a:latin typeface="+mn-ea"/></a:endParaRPr></a:p>'
parts = t.split(empty_p)
assert len(parts) == 4, f"parts={len(parts)}"
new = parts[0]
for ans, part in zip(ans12, parts[1:]):
    new += f'<a:p><a:pPr lvl="0" algn="l"/>{answer_run(ans, "1600")}</a:p>' + part
f12.write_text(new, encoding="utf-8")
print("slide12 filled")

# ---- slide13: 7 个下划线占位 ----
f13 = SRC / "slide13.xml"
t = f13.read_text(encoding="utf-8")
ans13 = [
    "第58行 cout << (a + b) << endl; 中 (a+b) 是 Complex 类型临时对象（右值）；友元 operator<< 的第二参数是非 const 的 Complex 左值引用，不能绑定到临时右值；于是编译器把临时 Complex 经 operator double() 隐式转为 double，匹配内置 double 输出，输出模长 √18≈4.24264，而不是复数 3+3i。",
    "33",
    "friend ostream & operator<<(ostream &out, Complex &c);",
    "friend ostream & operator<<(ostream &out, const Complex &c);",
    "36",
    "ostream &operator<<(ostream &out, Complex &c)",
    "ostream &operator<<(ostream &out, const Complex &c)",
]
PH_RE = re.compile(r'<a:r><a:rPr[^>]*>(?:<a:latin[^>]*/>)?</a:rPr><a:t>_+</a:t></a:r>')
matches = list(PH_RE.finditer(t))
assert len(matches) == len(ans13), f"slide13: {len(matches)} vs {len(ans13)}"
for m, ans in zip(reversed(matches), reversed(ans13)):
    t = t[:m.start()] + answer_run(ans) + t[m.end():]
f13.write_text(t, encoding="utf-8")
print("slide13 filled")
