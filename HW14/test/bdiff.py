import sys

def load(p):
    with open(p, 'rb') as f:
        return f.read()

def show(a, b, na, nb):
    print("=== %s (%d bytes) vs %s (%d bytes) ===" % (na, len(a), nb, len(b)))
    n = min(len(a), len(b))
    diffs = []
    for i in range(n):
        if a[i] != b[i]:
            diffs.append(i)
    i = 0
    while i < len(diffs):
        pos = diffs[i]
        s = max(0, pos - 8)
        ea = min(len(a), pos + 12)
        eb = min(len(b), pos + 12)
        print("at byte %d:" % pos)
        print("  %s: %s" % (na, ' '.join('%02X' % x for x in a[s:ea])))
        print("  %s: %s" % (nb, ' '.join('%02X' % x for x in b[s:eb])))
        # skip contiguous diff block
        while i < len(diffs) and diffs[i] <= pos + 12:
            i += 1
    if len(a) != len(b):
        longer = a if len(a) > len(b) else b
        nm = na if len(a) > len(b) else nb
        print("trailing bytes in %s after %d: %s" % (nm, n,
              ' '.join('%02X' % x for x in longer[n:n+30])))
    if not diffs and len(a) == len(b):
        print("IDENTICAL")

if __name__ == '__main__':
    a = load(sys.argv[1])
    b = load(sys.argv[2])
    show(a, b, sys.argv[1], sys.argv[2])
