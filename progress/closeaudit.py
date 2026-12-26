"""closeaudit.py -- compare the near functions together with the functions that they call.

    PYTHONPATH=out/pylib:progress python3 progress/closeaudit.py object|cshell|client|server|d3d|ima|dedicated [REGEX] [-d DEPTH] [-c]

The compiler can expand a function in one of the two binaries and call it in
the other. Then constaudit.py and nearaudit.py show differences that are not
errors. This tool collects what each function uses: the constants, the texts,
the engine calls (the offset in the vtable), and the globals with a pair. An item that
only one of the two has is shown only if the other does not have it in the
functions that it calls either (DEPTH, default 2).
`-` is only in retail, `+` is only in ours. -c shows the instructions near each item.
Reads out/progress/pairs-KIND.csv (gametry.py KIND).
"""
import csv,glob,os,re,sys,bisect,struct,collections
import capstone
from emudiff import Image
X=capstone.x86
FILES={'client':'client.exe','server':'server.dll','cshell':'cshell.dll','object':'object.lto','d3d':'d3d.ren','ima':'ima.dll','dedicated':'dedicated.exe'}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def main():
    a=sys.argv[1:]; depth=2; ctx='-c' in a; a=[x for x in a if x!='-c']
    if '-d' in a: i=a.index('-d'); depth=int(a[i+1]); del a[i:i+2]
    if not a or a[0] not in FILES: sys.exit(__doc__)
    K=a[0]; T=FILES[K]; pat=re.compile(a[1] if len(a)>1 else '')
    built=(glob.glob('src/*/Release/'+T)+glob.glob('src/*/*/Release/'+T))[0]
    A=Image('out/reference/'+T); B=Image(built)
    sym={}; name={}
    for l in open(os.path.splitext(built)[0]+'.map',errors='replace'):
        m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
        if m:
            v=int(m[2],16); sym[(m[3].split()[-1],m[1])]=v; sym.setdefault(m[1],v)
            if B.text[0]<=v<B.text[1]: name.setdefault(v,m[1])
    size={int(r['addr'],16):int(r['size']) for r in csv.DictReader(open('out/reference/%s-functions.csv'%K))}
    # The function list cuts some functions in parts: the exclude list names the parts.
    fs=sorted(size); parts=set()
    for e in glob.glob('progress/%s-screen-exclude.csv'%K):
        for l in open(e):
            m=re.match(r'0x([0-9a-f]+),.*interior block of',l)
            if m: parts.add(int(m[1],16))
    for i,f in enumerate(fs):
        j=i+1
        while f not in parts and j<len(fs) and fs[j] in parts: size[f]=fs[j]+size[fs[j]]-f; j+=1
    bs=sorted(name)
    for i,b in enumerate(bs): 
        name[b]=(name[b],min((bs[i+1] if i+1<len(bs) else b+64)-b,0x8000))
    def text(im,v):
        o=v-im.base; e=im.mem.find(b'\0',o,o+200)
        if e-o<3: return None
        s=bytes(im.mem[o:e])
        return s.decode() if all(32<=c<127 or c in(9,10,13) for c in s) else None
    cache={}
    def feat(im,f):
        k=(im is A,f)
        if k in cache: return cache[k]
        n=size.get(f,0) if im is A else name[f][1] if f in name else 0
        F=collections.Counter(); C=[]; L=set(); cache[k]=(F,C,L)     # (L: a call can go through a register)
        for i in md.disasm(bytes(im.mem[f-im.base:f-im.base+n]),f):
            m=i.mnemonic
            if m in('nop','int3'): continue
            for p in i.operands:
                if p.type==X.X86_OP_IMM:
                    v=p.imm&0xffffffff
                    if im.text[0]<=v<im.text[1]:
                        if not f<=v<f+n: C.append(v)
                    elif im.has(v) and v>im.base+0x1000:
                        s=text(im,v)
                        if s: F['"%s"'%s[:60]]+=1
                    elif m not in('add','sub','lea') or v>=0x1000 or m=='add' and p.size==4 and v>=0x40:
                        if v>=0x20 and i.operands[0].type!=X.X86_OP_REG or v>=0x20:
                            if not(i.operands[0].type==X.X86_OP_REG and i.reg_name(i.operands[0].reg) in('esp',)): 
                                x=struct.unpack('<f',struct.pack('<I',v))[0]
                                F['%.6g'%x if 0x38000000<=v<0x4f000000 or 0xb8000000<=v<0xcf000000 else hex(v)]+=1
                elif p.type==X.X86_OP_MEM:
                    d=p.mem.disp&0xffffffff
                    if m=='call' and p.mem.base and p.mem.disp>=0x10: F['call[%x]'%p.mem.disp]+=1
                    elif m in('mov','lea') and p.mem.base and p.mem.disp>=0x10 and i.operands[0].type==X.X86_OP_REG: L.add('call[%x]'%p.mem.disp)
                    elif not p.mem.base and not p.mem.index and im.has(d) and m[0]=='f' and any(r[0]<=d<r[1] for r in [im.sec['.rdata']]):
                        x=struct.unpack_from('<f' if p.size==4 else '<d',im.mem,d-im.base)[0]
                        F['%.6g'%x]+=1
        return cache[k]
    def show(im,i):
        t='%s %s'%(i.mnemonic,i.op_str.replace('dword ptr ','').replace('ptr ',''))
        def r(m):
            v=int(m[0],16)
            if v in name and im is B: return '<%s>'%name[v][0][:40]
            if im.has(v) and im.sec['.rdata'][0]<=v<im.sec['.rdata'][1]:
                q='qword' in t; return '{%.6g}'%struct.unpack_from('<d' if q else '<f',im.mem,v-im.base)[0]
            return m[0]
        return re.sub(r'0x[0-9a-f]{7,8}',r,t)
    def context(im,f,items,sign):
        n=size.get(f,0) if im is A else name[f][1]
        I=[i for i in md.disasm(bytes(im.mem[f-im.base:f-im.base+n]),f)]
        for x in items[:6]:
            for k,i in enumerate(I):
                if x in one(im,i): print('   %s %s: %s'%(sign,x,'; '.join(show(im,j) for j in I[max(0,k-5):k+4]))); break
    def one(im,i):
        o=set()
        for p in i.operands:
            if p.type==X.X86_OP_IMM:
                v=p.imm&0xffffffff; o|={hex(v),'%.6g'%struct.unpack('<f',struct.pack('<I',v))[0]}
                s=text(im,v) if im.has(v) else None
                if s: o.add('"%s"'%s[:60])
            elif p.type==X.X86_OP_MEM:
                d=p.mem.disp&0xffffffff; o.add('call[%x]'%d if i.mnemonic=='call' else '')
                if im.has(d) and d+8<im.base+len(im.mem): o|={'%.6g'%struct.unpack_from('<f' if p.size==4 else '<d',im.mem,d-im.base)[0]}
        return o
    def closure(im,f):
        S=set(); seen={f}; q=[f]
        for _ in range(depth+1):
            nq=[]
            for g in q:
                F,C,L=feat(im,g); S|=set(F)|L
                for c in C:
                    if c not in seen: seen.add(c); nq.append(c)
            q=nq
        return S
    def norm(s): return s.lstrip('-') if re.match(r'-?[\d.]',s) else s
    def expand(S):
        """a number has some forms: -x, 1/x, 180-degree and power-of-2 changes are not followed"""
        o=set(S)
        for s in S:
            if s.startswith('0x'):
                v=int(s,16); o|={hex((v+d)&0xffffffff) for d in(-1,1)}; o.add(hex((-v)&0xffffffff))
        return {norm(x) for x in o}
    n=shown=0
    for r in csv.DictReader(open('out/progress/pairs-%s.csv'%K)):
        if r['target']!=T or r['status']!='near' or ':' not in r['symbol'] or not pat.search(r['symbol']): continue
        ob,s=r['symbol'].split(':',1); b=sym.get((ob,s),sym.get(s)); f=int(r['shipped'],16)
        if b is None or b not in name: continue
        n+=1
        Fa,Fb=feat(A,f)[0],feat(B,b)[0]
        ca,cb=expand(closure(A,f)),expand(closure(B,b))
        m=[x for x in Fa if norm(x) not in cb]; p=[x for x in Fb if norm(x) not in ca]
        if m or p:
            shown+=1
            if ctx: context(A,f,m,'-'); context(B,b,p,'+')
            print('%x %s %s | - %s | + %s'%(f,ob,s[:75],' '.join(m)[:300],' '.join(p)[:300]))
    print('%s: %d near functions compared, %d with an item that the other does not have'%(T,n,shown))
main()
