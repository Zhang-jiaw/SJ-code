# -*- coding: utf-8 -*-
import os
import re
import subprocess

test = r"D:\SJ\HW14\test"
exes = {
    "demo": r"C:\Users\HP\Desktop\26271-140101-W0701.第14模块 作业\26271-140101-W0701.第14模块 作业\26271-140101-W0701.附件 14-b2-demo-斗地主发牌.exe",
    "msvc": os.path.join(test, "msvc", "14-b2.exe"),
    "mingw": os.path.join(test, "mingw", "14-b2.exe"),
}

# 合法牌 token：花色(c/d/h/s) + 点数(2-9/T/J/Q/K/A)，或 RJ/BJ
tokenRe = re.compile(r"^[cdhs](?:[2-9TJAQK])$|^[RB]J$")

def run(exe, landlord):
    feed = ("\r\n%d\r\n" % landlord).encode("gbk")
    p = subprocess.run([exe], input=feed,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       timeout=15)
    return p.stdout.decode("gbk").split("\r\n")

def splitPlayer(line):
    # 形如 "甲的牌：c2 s2 ..." 或末尾带 (地主)
    isLandlord = line.endswith("(地主)")
    head, _, body = line.partition("：")
    body = body.replace("(地主)", "").strip()
    cards = body.split(" ") if body else []
    return head, cards, isLandlord

# 显示顺序表（点数优先 3..K，再 A，再 2，花色 c,d,h,s），最后 RJ,BJ
displayOrder = []
def pointText(r):
    if r == 0: return "A"
    if r == 1: return "2"
    if r == 9: return "T"
    if r == 10: return "J"
    if r == 11: return "Q"
    if r == 12: return "K"
    return str(r + 1)
# 点数 r 顺序：2..12（点数3..K），再 0（A），再 1（2）
rOrder = list(range(2, 13)) + [0, 1]
for r in rOrder:
    for s in range(4):
        displayOrder.append("cdhs"[s] + pointText(r))
displayOrder.extend(["RJ", "BJ"])
rank = {t: i for i, t in enumerate(displayOrder)}

allSkeletons = {}
for key, exe in exes.items():
    problems = []
    skels = []
    for trial in range(3):
        lines = run(exe, 2)
        roundHeads = [ln for ln in lines if ln == "按回车键开始发牌第1轮结束："
                      or re.match(r"^第(?:[1-9]|1[0-7])轮结束：$", ln)]
        if len(roundHeads) != 17:
            problems.append("round headers=%d" % len(roundHeads))
        playerLines = [ln for ln in lines if "的牌：" in ln]
        if len(playerLines) != 54:   # 17轮*3 + 最终3
            problems.append("player lines=%d" % len(playerLines))
        # 全部 token 合法且按显示顺序
        for pl in playerLines:
            head, cards, lz = splitPlayer(pl)
            for c in cards:
                if not tokenRe.match(c):
                    problems.append("bad token %r in %r" % (c, pl))
            idx = [rank[c] for c in cards if c in rank]
            if idx != sorted(idx):
                problems.append("not sorted: %r" % cards)
        # 最终三行：张数与54张完整性
        final = playerLines[-3:]
        parsed = [splitPlayer(pl) for pl in final]
        counts = [len(p[1]) for p in parsed]
        if counts != [17, 17, 20]:
            problems.append("final counts=%s" % counts)
        landlordFlags = [p[2] for p in parsed]
        if landlordFlags != [False, False, True]:
            problems.append("landlord flags=%s" % landlordFlags)
        allCards = [c for p in parsed for c in p[1]]
        if len(allCards) != 54 or len(set(allCards)) != 54:
            problems.append("unique=%d total=%d"
                            % (len(set(allCards)), len(allCards)))
        # 逐轮累计性：第r轮的牌应包含上一轮
        for r in range(1, 17):
            for pidx in range(3):
                prev = splitPlayer(playerLines[(r - 1) * 3 + pidx])[1]
                cur = splitPlayer(playerLines[r * 3 + pidx])[1]
                if not set(prev).issubset(set(cur)) or len(cur) != r + 1:
                    problems.append("round accumulation broken r=%d p=%d"
                                    % (r, pidx))
                    break
        # 骨架：牌 token 替换为 #
        sk = []
        for ln in lines:
            if "的牌：" in ln:
                head, cards, lz = splitPlayer(ln)
                sk.append(head + "：" + " ".join("#" for _ in cards)
                          + ("(地主)" if lz else ""))
            else:
                sk.append(ln)
        skels.append(sk)
    consistent = all(s == skels[0] for s in skels)
    if not consistent:
        problems.append("skeleton not stable across runs")
    allSkeletons[key] = skels[0]
    print("%s: %s %s" % (key, "OK" if not problems else "FAIL",
                         problems[:6]))

for key in ("msvc", "mingw"):
    if allSkeletons[key] == allSkeletons["demo"]:
        print("skeleton demo vs %s: IDENTICAL" % key)
    else:
        print("skeleton demo vs %s: DIFFER" % key)
        for i, (a, b) in enumerate(zip(allSkeletons["demo"],
                                       allSkeletons[key])):
            if a != b:
                print("  L%d demo=%r | %s=%r" % (i, a, key, b))
