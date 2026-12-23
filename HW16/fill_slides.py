# -*- coding: utf-8 -*-
import re, pathlib

SRC = pathlib.Path(r"D:\SJ\HW16\pptx_extract\src\ppt\slides")

BLUE = "0000FF"

def esc(s):
    return s.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")

def answer_run(text):
    return ('<a:r><a:rPr lang="zh-CN" altLang="en-US" sz="1200" b="1" dirty="0">'
            f'<a:solidFill><a:srgbClr val="{BLUE}"/></a:solidFill>'
            '<a:latin typeface="+mn-ea"/></a:rPr>'
            f'<a:t>{esc(text)}</a:t></a:r>')

# 每页三句，每句五元组: (结果, 原因, VS错误, Linux错误, 错误分析)
SLIDES = {
    4: [  # 1. 无构造 无转换 友元
        ("/", "/",
         "error C2440：“<function-style-cast>”：无法从“double”转换为“Complex”（Complex 无单参构造函数可将 double 转为 Complex）",
         "error: no matching function for call to 'Complex::Complex(double)'（候选仅 Complex(double,double)、Complex()、拷贝构造）",
         "类中只提供默认构造 Complex() 和双参构造 Complex(double,double)，没有 double→Complex 的转换构造函数，因此 Complex(2.5) 这个函数式转换无法构造出 Complex 临时对象，重载解析找不到可匹配的构造函数。"),
        ("/", "/",
         "error C2679：二元“+”：没有找到接受“double”类型右操作数的运算符（友元重载要求两个参数均为 Complex）",
         "error: no match for 'operator+' (operand types are 'Complex' and 'double')",
         "既无 double→Complex 的转换构造函数，2.5 不能隐式转为 Complex；又无 Complex→double 的类型转换函数，不能按 double+double 处理；友元 Complex+Complex 重载无法匹配 double 右操作数。"),
        ("/", "/",
         "error C2678：二元“+”：没有找到接受“double”类型左操作数的运算符",
         "error: no match for 'operator+' (operand types are 'double' and 'Complex')",
         "没有定义 double+Complex 的重载；2.5 不能经转换构造变为 Complex，c1 也不能经类型转换函数变为 double，该表达式与任何 operator+ 重载都不匹配。"),
    ],
    5: [  # 2. 无构造 无转换 成员
        ("/", "/",
         "error C2440：“<function-style-cast>”：无法从“double”转换为“Complex”",
         "error: no matching function for call to 'Complex::Complex(double)'",
         "无 double→Complex 转换构造函数，Complex(2.5) 这个函数式转换无法构造出 Complex 临时对象。"),
        ("/", "/",
         "error C2679：二元“+”：没有找到接受“double”类型右操作数的运算符；成员 Complex::operator+(const Complex&) 无法将 double 转为 const Complex&",
         "error: no match for 'operator+' (operand types are 'Complex' and 'double')",
         "成员 operator+ 的形参为 Complex，2.5 无转换构造可隐式转换；无类型转换函数，也不能按 double+double 处理。"),
        ("/", "/",
         "error C2677：二进制“+”：没有找到接受“Complex”类型的全局运算符（成员重载要求左操作数为 Complex）",
         "error: no match for 'operator+' (operand types are 'double' and 'Complex')",
         "成员函数只能由 Complex 左值调用，2.5 是 double，不能调用成员 operator+；又没有友元 double+Complex 重载，无类型转换函数可走 double+double。"),
    ],
    6: [  # 3. 无构造 有转换 友元
        ("/", "/",
         "error C2440：“<function-style-cast>”：无法从“double”转换为“Complex”",
         "error: no matching function for call to 'Complex::Complex(double)'",
         "无 double→Complex 转换构造函数，Complex(2.5) 函数式转换失败。"),
        ("/", "/",
         "error C2679：二元“=”：没有找到接受“double”类型右操作数的运算符（表达式结果为 double，无法赋值给 Complex）",
         "error: no match for 'operator=' (operand types are 'Complex' and 'double')",
         "c1 可经 operator double() 隐式转为 double，与 2.5 相加得 double；但赋值给 c3 时没有 double→Complex 的转换构造函数，编译器无法把 double 隐式构造为 Complex，故赋值失败。"),
        ("/", "/",
         "error C2679：二元“=”：没有找到接受“double”类型右操作数的运算符",
         "error: no match for 'operator=' (operand types are 'Complex' and 'double')",
         "c1 经类型转换函数转为 double，与 2.5 相加得 double；无 double→Complex 转换构造，赋值给 c3 失败。"),
    ],
    7: [  # 4. 无构造 有转换 成员
        ("/", "/",
         "error C2440：“<function-style-cast>”：无法从“double”转换为“Complex”",
         "error: no matching function for call to 'Complex::Complex(double)'",
         "无 double→Complex 转换构造函数，Complex(2.5) 函数式转换失败。"),
        ("/", "/",
         "error C2679：二元“=”：没有找到接受“double”类型右操作数的运算符（表达式结果为 double，无法赋值给 Complex）",
         "error: no match for 'operator=' (operand types are 'Complex' and 'double')",
         "c1 可经 operator double() 隐式转为 double，与 2.5 相加得 double；但赋值给 c3 时没有 double→Complex 的转换构造函数，赋值失败。"),
        ("/", "/",
         "error C2679：二元“=”：没有找到接受“double”类型右操作数的运算符",
         "error: no match for 'operator=' (operand types are 'Complex' and 'double')",
         "c1 经类型转换函数转为 double，与 2.5 相加得 double；无 double→Complex 转换构造，赋值给 c3 失败。"),
    ],
    8: [  # 5. 有构造 无转换 友元 全对
        ("5.5+4i", "友元 Complex+Complex 重载直接匹配：实部 3+2.5=5.5，虚部 4+0=4。", "/", "/", "/"),
        ("5.5+4i", "2.5 经转换构造 Complex(2.5) 隐式转为复数，再由友元 Complex+Complex 完成相加。", "/", "/", "/"),
        ("5.5+4i", "2.5 经转换构造 Complex(2.5)，再由友元 Complex+Complex 相加；友元重载两个形参都是 Complex，左、右操作数均可匹配。", "/", "/", "/"),
    ],
    9: [  # 6. 有构造 无转换 成员
        ("5.5+4i", "成员 operator+(Complex) 调用，Complex(2.5) 与形参匹配，实部 3+2.5=5.5，虚部 4+0=4。", "/", "/", "/"),
        ("5.5+4i", "2.5 经转换构造 Complex(2.5)，再调用成员 operator+ 完成相加。", "/", "/", "/"),
        ("/", "/",
         "error C2677：二进制“+”：没有找到接受“Complex”类型的全局运算符（成员重载要求左操作数为 Complex）",
         "error: no match for 'operator+' (operand types are 'double' and 'Complex')",
         "成员 operator+ 的左操作数必须是 Complex，2.5 是 double 不能调用成员函数；又无敌友元 double+Complex 重载；无类型转换函数，不能走 double+double。"),
    ],
    10: [  # 7. 有构造 有转换 友元
        ("5.5+4i", "友元 Complex+Complex 重载直接匹配，实部 3+2.5=5.5，虚部 4+0=4。", "/", "/", "/"),
        ("/", "/",
         "error C2666：“operator +”：重载函数具有类似的转换；候选：Complex operator+(const Complex&,const Complex&)、内置 operator+(double,double)",
         "error: ambiguous overload for 'operator+' (operand types are 'Complex' and 'double')",
         "编译器既可经转换构造把 2.5 转 Complex 走友元 Complex+Complex，又可经类型转换函数把 c1 转 double 走内置 double+double；两条路径都是用户定义转换序列，重载解析无法区分，报重载歧义。"),
        ("/", "/",
         "error C2666：“+”：重载函数具有类似的转换；候选：友元 Complex+Complex、内置 double+double",
         "error: ambiguous overload for 'operator+' (operand types are 'double' and 'Complex')",
         "2.5 可经转换构造转 Complex，c1 可经类型转换函数转 double，两条等价转换路径导致重载歧义。"),
    ],
    11: [  # 8. 有构造 有转换 成员
        ("5.5+4i", "成员 Complex+Complex 重载直接匹配，实部 3+2.5=5.5，虚部 4+0=4。", "/", "/", "/"),
        ("/", "/",
         "error C2666：“Complex::operator +”：重载函数具有类似的转换；候选：Complex::operator+(const Complex&)、内置 operator+(double,double)",
         "error: ambiguous overload for 'operator+' (operand types are 'Complex' and 'double')",
         "既可经转换构造把 2.5 转 Complex 调用成员 operator+，又可经类型转换函数把 c1 转 double 走内置 double+double，两条路径等价，重载歧义。"),
        ("5.5+0i", "编译器将 c1 经 operator double() 隐式转为 double（返回实部 3），2.5+3=5.5，再经转换构造 Complex(5.5) 赋值给 c3，故虚部为 0。", "/", "/", "/"),
    ],
}

PH_RE = re.compile(r'<a:r><a:rPr[^>]*>(?:<a:latin[^>]*/>)?</a:rPr><a:t>_+</a:t></a:r>')

for slide_no, blocks in SLIDES.items():
    f = SRC / f"slide{slide_no}.xml"
    text = f.read_text(encoding="utf-8")
    answers = [a for block in blocks for a in block]
    matches = list(PH_RE.finditer(text))
    assert len(matches) == len(answers), f"slide{slide_no}: {len(matches)} placeholders vs {len(answers)} answers"
    # 倒序替换，避免位移
    for m, ans in zip(reversed(matches), reversed(answers)):
        text = text[:m.start()] + answer_run(ans) + text[m.end():]
    f.write_text(text, encoding="utf-8")
    print(f"slide{slide_no} filled: {len(answers)}")
