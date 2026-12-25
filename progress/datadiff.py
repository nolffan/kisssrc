"""datadiff.py -- the initial data of the globals that have an address in the source.

    python3 progress/datadiff.py object|cshell [REGEX]

A comment `// 0x20123f8c` after the declaration of a global gives its place in
the retail image. The tool compares the data there with the data of our image,
from the symbol to the next symbol of ours. A pointer to a text is compared as
the text, and any other pointer only as "a pointer". Data that is 0 in the two
images is equal.
"""
import bisect,glob,re,struct,sys
if len(sys.argv)<2: sys.exit(__doc__)
K=sys.argv[1]; rx=re.compile(sys.argv[2] if len(sys.argv)>2 else '.')
D,N={'cshell':('src/game/ClientShellDLL','cshell.dll'),'object':('src/game/ObjectDLL','object.lto')}[K]
class Im:
    def __init__(s,p):
        d=s.d=open(p,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]
        n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
        s.base=struct.unpack_from('<I',d,pe+52)[0]
        s.S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
        s.end=max(v+max(vs,rs) for _,vs,v,rs,_ in s.S)
    def get(s,a,n):
        a-=s.base
        for nm,vs,v,rs,r in s.S:
            if v<=a<v+max(vs,rs):
                x=s.d[r+a-v:r+min(rs,a-v+n)] if a-v<rs else b''
                return x+b'\0'*(n-len(x))
        return None
    def text(s,a):
        x=s.get(a,256)
        if x is None: return None
        x=x.split(b'\0')[0]
        return x if all(c in(9,10,13) or 32<=c<256 for c in x) else None
    def ptr(s,v): return s.base+0x1000<=v<s.base+s.end
A=Im('out/reference/'+N); B=Im(glob.glob(D+'/Release/'+N)[0])
sym={}; al=[]
for l in open(glob.glob(D+'/Release/*.map')[0],encoding='latin1'):
    m=re.match(r'\s+([0-9a-f]{4}):[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s(?!f)',l)
    if not m or m.group(1)=='0001': continue
    a=int(m.group(3),16); al.append(a)
    # the map can use the preferred address of the link
    q=re.match(r'\?(?:\?\w@\w+@)?(\w+)@',m.group(2)); nm=q.group(1) if q else m.group(2).lstrip('_')
    sym.setdefault(nm,[]).append((a,m.group(2)))
al=sorted(set(al)); seen=0
if al and not B.ptr(al[0]): print('note: other base in the map')
for f in sorted(glob.glob(D+'/*.cpp')+glob.glob('src/game/Shared/*.cpp')):
    for l in open(f,encoding='latin1'):
        m=re.search(r'\b([A-Za-z_]\w*)(?:\s*\[[^;=(]*\])?\s*(?:=.*|;.*|\(.*)?//.*?\b(0x[12]0[01][0-9a-f]{5})\b',l)
        if not m or l.startswith('extern') or m.group(1) not in sym: continue
        a=int(m.group(2),16); nm=m.group(1)
        if not rx.search(nm) or len(sym[nm])!=1 or A.get(a,4) is None: continue
        b=sym[nm][0][0]; i=bisect.bisect(al,b); n=(al[i]-b) if i<len(al) else 4
        n=min(n,0x4000)//4*4 or 4
        x,y=A.get(a,n),B.get(b,n)
        if x is None or y is None: continue
        seen+=1; bad=[]
        for o in range(0,n,4):
            v,w=struct.unpack_from('<I',x,o)[0],struct.unpack_from('<I',y,o)[0]
            if v==w: continue
            if A.ptr(v) and B.ptr(w):
                s,t=A.text(v),B.text(w)
                if s==t or not s or not t or len(s)<3: continue
                bad.append('+%x %r | %r'%(o,s[:60],t[:60])); continue
            g=lambda q:'%x{%.4g}'%(q,struct.unpack('<f',struct.pack('<I',q))[0])
            bad.append('+%x %s | %s'%(o,g(v),g(w)))
        if bad: print('%x %s %s size %x: %d different\n    %s'%(a,f.split('/')[-1],nm,n,len(bad),'\n    '.join(bad[:6])))
print('%d globals compared'%seen)
