"""gamecsvt.py -- the classes of cshell.dll, from its vtables.

    python3 progress/gamecsvt.py              a line for each vtable
    python3 progress/gamecsvt.py TABLE...     the slots of these vtables

cshell.dll has no class definers. This program finds the functions that put
each vtable in an object (constructors, destructors, and functions that have
one of the two inline), and the size that a caller of the constructor gives to
operator new. `parent` is the vtable that the constructor puts in before.
Needs out/reference/cshell-vtables.csv, cshell-functions.csv and objdump.
"""
import bisect,csv,os,re,subprocess,sys
NEW=0x200e547a
T={}; N={}
for r in csv.DictReader(open('out/reference/cshell-vtables.csv')):
    T.setdefault(int(r['table'],16),{})[int(r['slot'])]=(int(r['target'],16),r['args'],r['kind'])
F=sorted((int(r[0],16),int(r[1])) for r in list(csv.reader(open('out/reference/cshell-functions.csv')))[1:]); K=[f for f,_ in F]
if os.path.exists('out/progress/pairs.csv'):
    for r in csv.DictReader(open('out/progress/pairs.csv')):
        if r['target']=='cshell.dll' and ':' in r['symbol']:
            n=r['symbol'].split(':',1)[1]; q=n.lstrip('?').split('@')
            N[int(r['shipped'],16)]=(q[1]+'::'+q[0] if n[0]=='?' and len(q)>1 else n)+('' if r['status']=='identical' else '~')
lst='out/dis_cshell.txt'
if not os.path.exists(lst):
    open(lst,'w').write(subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn','out/reference/cshell.dll'],capture_output=True,text=True,check=True).stdout)
def fn(a):
    i=bisect.bisect_right(K,a)-1
    return K[i] if i>=0 else 0
sets={}; news={}; last=None
for l in open(lst):
    m=re.match(r'\s*([0-9a-f]{8}):\s+(.*)',l)
    if not m: continue
    a=int(m[1],16); t=m[2]
    x=re.search(r'mov\s+DWORD PTR \[(\w+)(?:\+0x0)?\],0x(20[0-9a-f]{6})\b',t)
    if x and int(x[2],16) in T: sets.setdefault(fn(a),[]).append((a,int(x[2],16)))
    x=re.match(r'push\s+0x([0-9a-f]+)$',t)
    if x: size=(a,int(x[1],16))
    x=re.match(r'call\s+0x([0-9a-f]+)',t)
    if x:
        c=int(x[1],16)
        if c==NEW: last=(a,size[1]) if a-size[0]<24 else None
        elif last and a-last[0]<64: news.setdefault(c,set()).add(last[1]); last=None
    x=re.search(r'mov\s+DWORD PTR \[\w+\],0x(20[0-9a-f]{6})\b',t)
    if x and last and int(x[1],16) in T and a-last[0]<200: news.setdefault(int(x[1],16),set()).add(last[1])
who={}; par={}
for f,L in sets.items():
    for i,(a,v) in enumerate(L):
        who.setdefault(v,[]).append(f)
        if i and L[i-1][1]!=v and f in news: par.setdefault(v,L[i-1][1])
want=[int(a,16) for a in sys.argv[1:]]
for v in sorted(T):
    if want and v not in want: continue
    s=set(news.get(v,()))
    for f in who.get(v,[]): s|=news.get(f,set())
    print('vtable %x  %2d slots  size %s  parent %s  in %s'%(v,len(T[v]),'/'.join('0x%x'%x for x in sorted(s)) or '?','%x'%par[v] if v in par else '-',' '.join(sorted({'%x'%f for f in who.get(v,[])}))))
    if want:
        for i in sorted(T[v]): t,a,k=T[v][i]; print('   [%2d] %x  args %s  %s  %s'%(i,t,a,k,N.get(t,'')))
