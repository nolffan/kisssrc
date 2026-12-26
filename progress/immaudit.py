"""immaudit.py -- the numbers in the tests and the masks of the near functions.

    python3 progress/immaudit.py object|cshell|client|server|d3d|ima|dedicated [REGEX] [-1]

A wrong flag or a wrong limit is one small number in a test. The other tools
skip small numbers, because a compiler makes many of them. This tool collects
the numbers of `test`, `and`, `or` and `cmp` only, and shows a function if each
side has a number that the other does not have. With -1 it also shows a
function where only one of the two has more: the compiler can expand or join
code, thus most of these rows are not errors.
Reads the pairs of gametry.py or `make progress` (it runs gamediff.py).
"""
import collections,os,re,subprocess,sys
def norm(s):
    m=re.match(r'(test|and|or|cmp) (.*),(0x[0-9a-f]+)$',s.strip())
    if not m: return None
    op,dst,i=m[1],m[2],int(m[3],16)
    if 'BYTE' in dst or re.match(r'[abcd][lh]$',dst): i&=0xff
    if re.match(r'[abcd]h$',dst): i<<=8
    return op,i
def show(c): return ' '.join('%s:%x%s'%(k+(('x%d'%v) if v>1 else '',)) for k,v in sorted(c.items()))
def main():
    a=[x for x in sys.argv[1:] if x!='-1']; one='-1' in sys.argv
    if not a: sys.exit(__doc__)
    r=subprocess.run([sys.executable,'progress/gamediff.py',a[0],a[1] if len(a)>1 else '.','-a'],capture_output=True,text=True)
    if r.returncode: sys.exit(r.stderr)
    n=bad=0
    for b in re.split(r'(?m)^=== ',r.stdout)[1:]:
        h,_,t=b.partition('\n'); A=collections.Counter(); B=collections.Counter(); n+=1
        for l in t.splitlines():
            if '|' not in l: continue
            for C,s in zip((A,B),l[1:].split('|',1)):
                v=norm(re.sub(r'\s+',' ',s))
                if v: C[v]+=1
        p,q=A-B,B-A
        if p and q or one and (p or q): bad+=1; print('%s\n    retail %s\n    ours   %s'%(h[:140],show(p),show(q)))
    print('%s: %d near functions, %d to examine'%(a[0],n,bad))
main()
