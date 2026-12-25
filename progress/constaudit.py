"""constaudit.py -- constants and initial data: near functions of retail and ours.

    PYTHONPATH=out/pylib python3 progress/constaudit.py object|cshell

First list: the constants (0x40 and more, no addresses) that only one of the
two functions has. Many are harmless (an inlined function, a different use of
a register); a different flag or a different float is a mistake.
Second list: the globals whose initial dword is different. The pairs of the
globals come from the code, thus a row with text can be a wrong pair.
"""
import bisect,collections,difflib,sys
import capstone
import emudiff as E
if len(sys.argv)<2: sys.exit(__doc__)
K,A,B,sym,names,m,rn,F=E.load(sys.argv[1]); mn=0x40
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
bs=sorted(names)
def sets(im,a,n):
    c=collections.Counter()
    for i in md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a):
        if i.mnemonic[0]=='j' or i.mnemonic=='call': continue
        for o in i.operands:
            if o.type==capstone.x86.X86_OP_IMM and not(i.mnemonic in('add','sub','lea') and i.op_str.startswith('esp')):
                v=o.imm&0xffffffff
                if not im.has(v) and v>=mn and v<0xffffff00: c[v]+=1
    return c
for a,b,n,st,s in F:
    if st!='near': continue
    e=bs[bisect.bisect(bs,b)] if bisect.bisect(bs,b)<len(bs) else b+n
    x=sets(A,a,n); y=sets(B,b,e-b)
    r=[v for v in x if v not in y]; o=[v for v in y if v not in x]
    if r or o: print('%x %s | retail %s | ours %s'%(a,s.split(':')[-1][:60],' '.join('%x'%v for v in r),' '.join('%x'%v for v in o)))
print()
X=capstone.x86; bn=sorted(names); V=collections.defaultdict(collections.Counter)
K,A,B,sym,names,m,rn,F=E.load(sys.argv[1]); n=0
def seq(im,a,n):
    o=[]
    for i in md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a):
        r=[]
        for p in i.operands:
            v=(p.imm if p.type==X.X86_OP_IMM else p.mem.disp if p.type==X.X86_OP_MEM else 0)&0xffffffff
            if im.data[0]<=v<im.data[1]: r.append(v)
        o.append((i.mnemonic,len(r),p.size if i.operands else 0,r))
    return o
for a,b,n,st,sy in F:
    if st!='near': continue
    j=bisect.bisect(bn,b); x=seq(A,a,n); y=seq(B,b,(bn[j] if j<len(bn) else b+n)-b)
    for t in difflib.SequenceMatcher(None,[q[:3] for q in x],[q[:3] for q in y],False).get_matching_blocks():
        for k in range(t.size):
            for u,v in zip(x[t.a+k][3],y[t.b+k][3]): V[v][u]+=1
for v,c in V.items():
    if v not in m: m[v]=c.most_common(1)[0][0]
gs=sorted((b,a) for b,a in m.items() if B.data[0]<=b<B.data[1] and A.data[0]<=a<A.data[1])
for i,(b,a) in enumerate(gs):
    nm=names.get(b,'')
    if nm.startswith('??_C') or '$S' in nm: continue
    x,y=A.d(a),B.d(b)
    if x!=y and not(A.has(x) and B.has(y)): print('%x %s retail %x ours %x'%(a,nm[:70],x,y))

