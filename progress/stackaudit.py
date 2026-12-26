"""stackaudit.py -- the stack objects of the near functions.

    PYTHONPATH=out/pylib python3 progress/stackaudit.py cshell|object|client|server [REGEX]
    PYTHONPATH=out/pylib python3 progress/stackaudit.py cshell|object -create

A near function can write to the wrong field of an object on its stack
(ObjectCreate, MistSpawn ...). nearaudit.py does not see this, because it
ignores the offsets from esp. This tool follows esp from the first instruction,
makes each offset relative to the frame, and compares which offsets the two
functions read and write. It shows only functions with a frame of the same size
(0x20 bytes or more). `-` is only in retail, `+` is only in ours. Temporary
values can be in different places, thus some rows are not errors: a group of
fields that is read in one function and not in the other is a strong sign.
With -create, the tool compares the fields of each ObjectCreate on the stack.
This is exact: a different field is an error of our source.
Reads out/progress/pairs-KIND.csv (gametry.py KIND).
"""
import collections,csv,glob,os,re,sys
import bisect
import capstone
from emudiff import Image
if len(sys.argv)<2: sys.exit(__doc__)
K=sys.argv[1]; pat=re.compile(sys.argv[2] if len(sys.argv)>2 and sys.argv[2]!='-create' else '.')
T={'client':'client.exe','server':'server.dll','cshell':'cshell.dll','object':'object.lto'}[K]
built=[p for p in glob.glob('src/*/Release/'+T)+glob.glob('src/*/*/Release/'+T)][0]
A=Image('out/reference/'+T); B=Image(built)
sym={};obj={}
for l in open(os.path.splitext(built)[0]+'.map',errors='replace'):
    m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
    if m: a=int(m[2],16); sym.setdefault(m[1],a); obj[(m[3].split()[-1],m[1])]=a
starts=sorted(set(sym.values()))
size={int(r[0],16):int(r[1]) for r in list(csv.reader(open('out/reference/%s-functions.csv'%K)))[1:] if len(r)>1}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; X=capstone.x86
def dis(im,a,n): return list(md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a))
pops={}
def popof(im,a):
    k=(id(im),a)
    if k not in pops:
        pops[k]=0; seen=0
        for i in dis(im,a,0x3000):
            if i.mnemonic=='ret': pops[k]=i.operands[0].imm if i.operands else 0; break
            if i.mnemonic=='jmp' and i.operands[0].type==X.X86_OP_IMM and seen==0:
                pops[k]=popof(im,i.operands[0].imm) if im.has(i.operands[0].imm) else 0; break
            seen+=1
            if seen>4000: break
    return pops[k]
def walk(im,a,n):
    I=dis(im,a,n); d=0; at={}; use=collections.Counter(); frame=0; bp=None; amb=0
    for k,i in enumerate(I):
        if i.address in at: d=at[i.address]
        m=i.mnemonic; o=i.operands
        for p in o:
            if p.type==X.X86_OP_MEM and p.mem.base and i.reg_name(p.mem.base)=='esp':
                off=p.mem.disp-d
                w='l' if m=='lea' else ('w' if p is o[0] and m.startswith('mov') else 'r')
                use[(off,w)]+=1
        if m=='push': d+=4
        elif m=='pop': d-=4
        elif m in('sub','add') and o[0].type==X.X86_OP_REG and i.reg_name(o[0].reg)=='esp' and o[1].type==X.X86_OP_IMM:
            v=o[1].imm; d+= v if m=='sub' else -v
            if m=='sub': frame=max(frame,v)
        elif m=='call':
            if o[0].type==X.X86_OP_IMM: d-= popof(im,o[0].imm) if im.has(o[0].imm) else 0
            else: amb+=1
        elif m.startswith('j') and o and o[0].type==X.X86_OP_IMM:
            at.setdefault(o[0].imm,d)
        if m in('ret','jmp'):
            nx=i.address+i.size
            if nx in at: d=at[nx]
    return frame,use,amb
# The fields of an ObjectCreate on the stack (src/game/Shared/ObjectCreate.h)
FIELDS=dict(zip(range(0x244,0x280,4),'struct flags flags2 u04 pos scale rot code user next deact FILE SKIN ENV NAME'.split()))
CTOR={s:a for s,a in ((s,a) for (o,s),a in obj.items()) if s.startswith('??0ObjectCreate@@')}
def created(im,a,n,ctors):
    """The offsets in the frame of the ObjectCreate objects: the argument of
    the last lea to ecx before a call to a constructor."""
    I=dis(im,a,n); d=0; at={}; ecx=None; out=set()
    for i in I:
        if i.address in at: d=at[i.address]
        m=i.mnemonic; o=i.operands
        if m=='lea' and i.reg_name(o[0].reg)=='ecx' and i.reg_name(o[1].mem.base)=='esp': ecx=o[1].mem.disp-d
        if m=='push': d+=4
        elif m=='pop': d-=4
        elif m in('sub','add') and o[0].type==X.X86_OP_REG and i.reg_name(o[0].reg)=='esp' and o[1].type==X.X86_OP_IMM: d+=o[1].imm if m=='sub' else -o[1].imm
        elif m=='call' and o[0].type==X.X86_OP_IMM:
            if o[0].imm in ctors and ecx is not None: out.add(ecx)
            d-=popof(im,o[0].imm) if im.has(o[0].imm) else 0
        elif m.startswith('j') and o and o[0].type==X.X86_OP_IMM: at.setdefault(o[0].imm,d)
        if m in('ret','jmp') and i.address+i.size in at: d=at[i.address+i.size]
    return out
def fields(im,a,n,ctors):
    code=bytes(im.mem[a-im.base:a-im.base+n]); k=code.find(b'\xe8')
    while 0<=k<n-4 and a+k+5+int.from_bytes(code[k+1:k+5],'little',signed=True) not in ctors: k=code.find(b'\xe8',k+1)
    if not 0<=k<n-4: return collections.Counter()
    base=created(im,a,n,ctors); u=walk(im,a,n)[1]; C=collections.Counter()
    for (off,w),c in u.items():
        for b in base:
            if off-b in FIELDS: C[FIELDS[off-b]]+=c
    return C
if '-create' in sys.argv:
    ra={int(r['shipped'],16) for r in csv.DictReader(open('out/progress/pairs-%s.csv'%K)) if '??0ObjectCreate@@' in r['symbol']}
    n=bad=0
    for r in csv.DictReader(open('out/progress/pairs-%s.csv'%K)):
        if r['target']!=T or r['status'] not in('near','identical') or ':' not in r['symbol']: continue
        a=int(r['shipped'],16); o,s=r['symbol'].split(':',1); b=obj.get((o,s),sym.get(s))
        if b is None or a not in size: continue
        j=bisect.bisect_right(starts,b); e=starts[j]-b if j<len(starts) else size[a]
        x=fields(A,a,size[a],ra); y=fields(B,b,e,set(CTOR.values()))
        if not x and not y: continue
        n+=1
        if set(x)!=set(y):
            bad+=1; print('0x%x %s\n   - %s\n   + %s'%(a,s[:90],dict(x-y),dict(y-x)))
    print('%s: %d functions with an ObjectCreate, %d use other fields'%(T,n,bad)); sys.exit()
tot=n=0
for r in csv.DictReader(open('out/progress/pairs-%s.csv'%K)):
    if r['target']!=T or r['status']!='near' or ':' not in r['symbol'] or not pat.search(r['symbol']): continue
    a=int(r['shipped'],16); o,s=r['symbol'].split(':',1); b=obj.get((o,s),sym.get(s))
    if b is None or a not in size: continue
    j=bisect.bisect_right(starts,b); e=starts[j]-b if j<len(starts) else size[a]
    f,u,x=walk(A,a,size[a]); g,v,y=walk(B,b,e)
    if f!=g or f<0x20: continue
    tot+=1
    su,sv=set(k for k in u if k[0]<0),set(k for k in v if k[0]<0)
    P,Q=sorted(su-sv),sorted(sv-su)
    if P and Q:
        n+=1; fm=lambda L:' '.join('%s%x'%(w,-q) for q,w in L[:14])
        print('0x%x %s frame %x%s\n   - %s\n   + %s'%(a,s[:90],f,' (virtual calls)' if x else '',fm(P),fm(Q)))
print('%s: %d functions with the same frame, %d with different offsets'%(T,tot,n))
