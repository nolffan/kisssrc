"""enginedata.py -- the initial data of the engine's globals, retail and ours.

    PYTHONPATH=out/pylib python3 progress/enginedata.py BINARY

BINARY is client.exe, server.dll, d3d.ren, psycho.exe, dedicated.exe,
cdaudio.dll or ima.dll. The identical functions of the two images give the
pairs of the globals: the same operand of the same instruction. The tool
compares the data from each global to the next one. A pointer to a text is
compared as the text, a pointer to a function as the function, and any other
pointer only as "a pointer".
"""
import bisect,collections,csv,glob,os,re,struct,sys
import capstone
from emudiff import Image
if len(sys.argv)<2: sys.exit(__doc__)
T=sys.argv[1]; built=[p for p in glob.glob('src/*/Release/'+T)+glob.glob('src/*/*/Release/'+T)][0]
A=Image('out/reference/'+T); B=Image(built); mp=os.path.splitext(built)[0]+'.map'
sym={};obj={};nm={}
for l in open(mp,errors='replace'):
    m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
    if m: a=int(m[2],16); sym.setdefault(m[1],a); obj[(m[3].split()[-1],m[1])]=a; nm.setdefault(a,m[1])
kind={'client.exe':'client','server.dll':'server','d3d.ren':'d3d'}.get(T,os.path.splitext(T)[0])
size={int(r[0],16):int(r[1]) for r in list(csv.reader(open('out/reference/%s-functions.csv'%kind)))[1:] if len(r)>1}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; X=capstone.x86
vote=collections.defaultdict(collections.Counter); fn={}
def by(im,a,n): return bytes(im.mem[a-im.base:a-im.base+n])
for r in csv.DictReader(open('out/progress/pairs.csv')):
    if r['target']!=T or ':' not in r['symbol']: continue
    a=int(r['shipped'],16); o,n=r['symbol'].split(':',1); b=obj.get((o,n),sym.get(n))
    if b is None or a not in size: continue
    fn.setdefault(b,set()).add(a)
    if r['status'] not in('identical','small'): continue
    for i,j in zip(md.disasm(by(A,a,size[a]),a),md.disasm(by(B,b,size[a]),b)):
        if i.size!=j.size or i.mnemonic!=j.mnemonic: break
        if i.mnemonic[0]=='j' or i.mnemonic=='call': continue
        for p,q in zip(i.operands,j.operands):
            u,v=(p.imm,q.imm) if p.type==X.X86_OP_IMM else (p.mem.disp,q.mem.disp) if p.type==X.X86_OP_MEM else (0,0)
            u&=0xffffffff; v&=0xffffffff
            if A.has(u) and B.has(v): vote[v][u]+=1
def code(im,v):
    d=open('out/reference/'+T if im is A else built,'rb').read(0x1000) if not hasattr(im,'hd') else im.hd; im.hd=d
    pe=struct.unpack_from('<I',d,0x3c)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
    vs,va=struct.unpack_from('<II',d,o+8); return v<im.base+va+vs      # .text is the first section
def text(im,v):
    s=(by(im,v,300)+b'\0').split(b'\0')[0]
    return s.decode('latin1') if len(s)>1 and all(32<=c<127 or c in(9,10,13) for c in s) else None
keys=sorted(vote); starts=sorted(set(keys)|set(nm)); bad=0
ends=sorted({c.most_common(1)[0][0] for c in vote.values()})
for v in keys:
    u=vote[v].most_common(1)[0][0]
    if v in fn or code(A,u) or code(B,v): continue
    k=bisect.bisect_right(starts,v); n=min(starts[k]-v if k<len(starts) else 4,0x2000)
    k=bisect.bisect_right(ends,u); n2=ends[k]-u if k<len(ends) else 4
    x=by(A,u,n); y=by(B,v,n)
    if x==y or not x or not y: continue
    if text(A,u) and text(A,u)==text(B,v): continue
    L=[]
    for i in range(0,min(len(x),len(y))-3,4):
        p,=struct.unpack_from('<I',x,i); q,=struct.unpack_from('<I',y,i)
        if p==q: continue
        if A.has(p) and B.has(q):
            if q in fn:
                if p in fn[q]: continue
                L.append('+0x%x function 0x%x | %s'%(i,p,nm.get(q))); continue
            s,t=text(A,p),text(B,q)
            if s==t: continue
            if s and t: L.append('+0x%x %r | %r'%(i,s,t))
            continue
        L.append('+0x%x %x | %x'%(i,p,q))
    if L:
        bad+=1; print('0x%x %s (%d bytes, %d in retail)\n  %s'%(u,nm.get(v,hex(v)),n,n2,'\n  '.join(L[:12])))
print('%s: %d of %d globals differ'%(T,bad,len(keys)))
