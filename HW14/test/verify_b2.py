# -*- coding: utf-8 -*-
import os
import re
import subprocess

test = r"D:\SJ\HW14\test"
exes = {
    "demo": r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b2-demo-斗地主发牌.exe",
    "msvc": os.path.join(test, "msvc", "14-b2.exe"),
    "mingw": os.path.join(test, "msvc", "14-b2.exe"),
}
exes["mingw"] = os.path.join(test, "mingw", "14-b2.exe")

cardToken = re.compile(r"^[cdhs](?:[2-9]|10|[AJQK])$|^[RB]J$")

def run(exe, landlord):
    feed = ("\r\n%d\r\n" % landlord).encode("gbk")
    p = subprocess.run([exe], input=feed,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return p.stdout

def parseCards(line):
    # 去掉 "X的牌：" 前缀和可能的 (地主)
    body = line.split("：", 1)[1]
    body = body.replace("(地主)", "").strip()
    if not body:
        return []
    return body.split(" ")

def skeleton(lines):
    out = []
    for ln in lines:
        if "的牌：" in ln:
            pre = ln.split("：", 1)[0] + "："
            tokens = parseCards(ln)
            # 每个合法牌 token 替换为 #
            norm = [("#" if cardToken.match(t) else "?") for t in tokens]
            landlordMark = "(地主)" if "(地主)" in ln else ""
            out.append(pre + " ".join(norm) + landlordMark)
        else:
            out.append(ln)
    return out

results = {}
for key, exe in exes.items():
    allOk = True
    msgs = []
    skeletons = []
    for trial in range(5):
        data = run(exe, 2)
        lines = data.decode("gbk").split("\r\n")
        results.setdefault(key, lines)
        # 校验轮次
        roundHeaders = [i for i, ln in enumerate(lines)
                        if re.match(r"^按回车键开始发牌第1轮结束：$", ln)
                        or re.match(r"^第\d+轮结束：$", ln)]
        if len(roundHeaders) != 17:
            allOk = False
            msgs.append("trial%d round headers=%d" % (trial, len(roundHeaders)))
        # 每轮三个玩家行
        playerLines = [ln for ln in lines if "的牌：" in ln]
        # 17轮*3 + 最终3 = 54
        if len(playerLines) != 54:
            allOk = False
            msgs.append("player lines=%d" % len(playerLines))
        # 最终三行（最后三个玩家行）
        final = playerLines[-3:]
        allCards = []
        counts = []
        for fl in final:
            cs = parseCards(fl)
            counts.append(len(cs))
            allCards.extend(cs)
        # 地主是 index2（第三个），应20张，其余17
        if counts != [17, 17, 20]:
            allOk = False
            msgs.append("counts=%s" % counts)
        if len(allCards) != 54 or len(set(allCards)) != 54:
            allOk = False
            msgs.append("unique cards=%d total=%d"
                        % (len(set(allCards)), len(allCards)))
        # 校验每行牌都按显示顺序（点数优先）：用 token 顺序检查
        order = {}
        for k in range(52):
            card = (k % 4) * 13 + (k // 4 + 1) % 13
            suit = "cdhs"[card // 13]
            r = card % 13
            if r == 0:
                t = suit + "A"
            elif r == 10:
                t = suit + "J"
            elif r == 11:
                t = suit + "Q"
            elif r == 12:
                t = suit + "K"
            elif r == 9:
                t = suit + "10"
            else:
                t = suit + str(r + 1)
            order[t] = k
        order["RJ"] = 52
        order["BJ"] = 53
        for pl in playerLines:
            cs = parseCards(pl)
            idx = [order.get(c, -1) for c in cs]
            if idx != sorted(idx) or -1 in idx:
                allOk = False
                msgs.append("not sorted/invalid: %s" % cs)
                break
        skeletons.append(skeleton(lines))
    # 骨架在多次运行间应一致（与具体牌面无关）
    skConsistent = all(s == skeletons[0] for s in skeletons)
    if not skConsistent:
        allOk = False
        msgs.append("skeleton not consistent across runs")
    results[key] = (allOk, msgs, skeletons[0])
    print("%s: %s %s" % (key, "OK" if allOk else "FAIL",
                         "" if allOk else msgs))

# 比较 msvc/mingw 骨架是否与 demo 完全相同
demoSk = results["demo"][2]
for key in ("msvc", "mingw"):
    if results[key][2] == demoSk:
        print("skeleton demo vs %s: IDENTICAL" % key)
    else:
        print("skeleton demo vs %s: DIFFER" % key)
        for i, (a, b) in enumerate(zip(demoSk, results[key][2])):
            if a != b:
                print("  line %d demo=%r | %s=%r" % (i, a, key, b))
