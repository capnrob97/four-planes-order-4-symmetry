"""check.py — checker for tables whose non-zero colours form projective planes.

Usage:  python3 check.py FILE

FILE has n lines with n numbers each: 0 on the main diagonal, colours 1..k
elsewhere.  For every colour c > 0 the program prints

    colour c: PLANE          if every row and column contains c exactly k
                             times, n = k*k - k + 1, and any two different
                             lines share c in exactly one column
    colour c: NOT A PLANE    otherwise, plus the first reason found

It also reports the number of zeros in each row (if the count is the same
in all rows) and whether the zeros are exactly the main diagonal.  The last
line is "ALL OK" (every colour a plane and zeros exactly the diagonal) or
"NOT OK".  A line with the wrong length or a non-number stops the program
with a clear message and exit status 1.

Plain Python; only the standard library (sys, for argv).
"""

import sys


def fail(msg):
    print("ERROR: " + msg)
    raise SystemExit(1)


def read_table(path):
    try:
        with open(path) as f:
            lines = [ln.strip() for ln in f if ln.strip()]
    except OSError as e:
        fail("cannot read %s: %s" % (path, e))
    if not lines:
        fail("%s is empty: expected n lines with n numbers each" % path)
    n = len(lines)
    table = []
    for i, ln in enumerate(lines, 1):
        toks = ln.split()
        if len(toks) != n:
            fail("line %d has %d numbers, expected %d" % (i, len(toks), n))
        row = []
        for j, t in enumerate(toks, 1):
            if not t.isdigit():
                fail("line %d, number %d: '%s' is not a number" % (i, j, t))
            row.append(int(t))
        table.append(row)
    return n, table


def check_colour(c, n, table):
    """Return (is_plane, first_reason_or_None) for colour c."""
    # every row contains c the same number of times (that number is k)
    k = sum(1 for x in table[0] if x == c)
    for i in range(1, n):
        m = sum(1 for x in table[i] if x == c)
        if m != k:
            return False, "line %d has colour %d %d times, expected %d" % (i + 1, c, m, k)
    # every column contains c exactly k times
    for j in range(n):
        m = sum(1 for i in range(n) if table[i][j] == c)
        if m != k:
            return False, "column %d has colour %d %d times, expected %d" % (j + 1, c, m, k)
    # n must be k*k - k + 1
    if n != k * k - k + 1:
        return False, "n = %d is not k*k - k + 1 for k = %d" % (n, k)
    # any two different lines share c in exactly one column
    for i in range(n):
        for j in range(i + 1, n):
            shared = sum(1 for col in range(n)
                         if table[i][col] == c and table[j][col] == c)
            if shared != 1:
                return False, ("lines %d and %d share colour %d in %d columns, "
                               "expected 1" % (i + 1, j + 1, c, shared))
    return True, None


def main():
    if len(sys.argv) != 2:
        fail("usage: python3 check.py FILE")
    n, table = read_table(sys.argv[1])
    colours = sorted({x for row in table for x in row if x > 0})
    print("n = %d, colours = %s"
          % (n, ", ".join(str(c) for c in colours) if colours else "(none)"))
    all_ok = True
    for c in colours:
        ok, reason = check_colour(c, n, table)
        if ok:
            print("colour %d: PLANE" % c)
        else:
            all_ok = False
            print("colour %d: NOT A PLANE" % c)
            print("    first reason: " + reason)
    zrows = [row.count(0) for row in table]
    if all(z == zrows[0] for z in zrows):
        print("zeros per row: %d" % zrows[0])
    else:
        print("zeros per row: not the same for all rows (per line: %s)"
              % ", ".join(map(str, zrows)))
    diag = all(table[i][i] == 0 for i in range(n)) and \
           all(table[i][j] != 0 for i in range(n) for j in range(n) if i != j)
    if diag:
        print("zeros are exactly the main diagonal")
    else:
        all_ok = False
        print("zeros are NOT exactly the main diagonal")
    print("ALL OK" if all_ok else "NOT OK")


if __name__ == "__main__":
    main()
