"""gamevt.py -- the virtual functions of the classes of object.lto.

    python3 progress/gamevt.py CLASS...    the vtable, compared with the parent
    python3 progress/gamevt.py             the tree of the classes, with the
                                           number of functions that each adds

`=` is the function of the parent, `*` replaces it, `+` is a new slot. The
last column gives the number of arguments (`ret n`), and what we call it.
"""
import bisect,csv,os,re,subprocess,sys
T={}; A={}
for r in csv.DictReader(open('out/reference/object-vtables.csv')):
    T.setdefault(int(r['table'],16),{})[int(r['slot'])]=int(r['target'],16); A[int(r['target'],16)]=(r['args'],r['kind'])
F=[(int(r[0],16),int(r[1])) for r in list(csv.reader(open('out/reference/object-functions.csv')))[1:]]; F.sort(); Z=dict(F)
N={}
if os.path.exists('out/progress/pairs.csv'):
    for r in csv.DictReader(open('out/progress/pairs.csv')):
        if r['target']=='object.lto' and ':' in r['symbol']:
            n=r['symbol'].split(':',1)[1]; q=n.lstrip('?').split('@'); N[int(r['shipped'],16)]=(q[1]+'::'+q[0] if n[0]=='?' and len(q)>1 else n)+('' if r['status']=='identical' else '~')
C={}; t=subprocess.run([sys.executable,os.path.join(os.path.dirname(os.path.abspath(__file__)),'gameclasses.py')],capture_output=True,text=True,check=True).stdout
a=None
for l in t.splitlines():
    m=re.match(r'// 0x\w+  size 0x(\w+)  constructor 0x(\w+)',l)
    if m: a=(int(m[1],16),int(m[2],16))
    m=re.match(r'END_CLASS\w*\((\w+), (\w+)',l)
    if m: C[m[1]]=(m[2],)+a
D=open('out/reference/object.lto','rb').read()
o=int.from_bytes(D[60:64],'little'); n=int.from_bytes(D[o+6:o+8],'little'); h=o+24+int.from_bytes(D[o+20:o+22],'little')
S=[[int.from_bytes(D[h+40*i+k:h+40*i+k+4],'little') for k in(8,12,16,20)] for i in range(n)]
def rd(v,k):
    for vs,va,rs,ro in S:
        if va<=v-0x10000000<va+rs: return D[ro+v-0x10000000-va:][:k]
    return b''
def vt(f,d=0):                       # the last vtable that the constructor puts in the object
    b=rd(f,Z.get(f,0)); r=[]
    for m in re.finditer(rb'\xc7(?:[\x00-\x03\x06\x07]|\x45\x00)(....)',b,re.S):
        v=int.from_bytes(m[1],'little')
        if v in T: r.append(v)
    if r: return r[-1]
    if d<3:
        for m in re.finditer(rb'[\xe8\xe9](....)',b,re.S):
            g=(f+m.end()+int.from_bytes(m[1],'little',signed=True))&0xffffffff
            if g in Z:
                v=vt(g,d+1)
                if v: return v
V={c:vt(C[c][2]) for c in C}
def pv(c):
    p=C[c][0]
    while p in C and not V[p]: p=C[p][0]
    return T.get(V.get(p),{})
if len(sys.argv)<2:
    K={}
    for c in C: K.setdefault(C[c][0],[]).append(c)
    def show(c,d):
        if c in C:
            t=T.get(V[c],{}); p=pv(c); print('%s%s  size 0x%x  vtable 0x%x  %d slots, %d new, %d replaced'%('  '*d,c,C[c][1],V[c] or 0,len(t),max(0,len(t)-len(p)),sum(1 for s in t if s in p and p[s]!=t[s])))
        for k in K.get(c,[]): show(k,d+1)
    for r in sorted({C[c][0] for c in C if C[c][0] not in C}): print(r); show(r,0)
for c in sys.argv[1:]:
    t=T.get(V[c],{}); p=pv(c); print('%s : %s  size 0x%x (parent 0x%x)  vtable 0x%x'%(c,C[c][0],C[c][1],C[C[c][0]][1] if C[c][0] in C else 0,V[c] or 0))
    for s in sorted(t):
        print('  %s %2d +0x%02x 0x%x (%d) %s %s'%('+' if s not in p else '=' if p[s]==t[s] else '*',s,4*s,t[s],Z.get(t[s],0),A[t[s]][0],N.get(t[s],'')))
