"""switchaudit.py -- compare the jump tables of the near functions, case by case.

    PYTHONPATH=out/pylib:progress python3 progress/switchaudit.py object|cshell|client|server|d3d|ima|dedicated [REGEX]

A switch with a case that goes to the wrong block has the same instructions as
retail, thus the other tools do not show it. This tool reads each jump table
(and the byte table in front of it), and compares the first instructions of
the block of each case: the texts, the numbers, the offsets, the engine calls.
It shows the cases that have little in common. Some rows are not errors: the
compiler can put blocks in a different order, or load a value earlier.
Reads out/progress/pairs-KIND.csv (gametry.py KIND).
"""
import csv,glob,os,re,struct,sys
import capstone
from emudiff import Image
X=capstone.x86
FILES={'client':'client.exe','server':'server.dll','cshell':'cshell.dll','object':'object.lto','d3d':'d3d.ren','ima':'ima.dll','dedicated':'dedicated.exe'}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def text(im,v):
    if not im.has(v): return None
    o=v-im.base; e=im.mem.find(b'\0',o,o+200); s=bytes(im.mem[o:e])
    return s.decode() if e-o>2 and all(32<=c<127 or c in(9,10,13) for c in s) else None
def block(im,a,n=14):
    """what the first n instructions from a use; an unconditional jump is followed once or twice"""
    S=[]; seen=0
    while n>0:
        go=None
        for i in md.disasm(bytes(im.mem[a-im.base:a-im.base+160]),a):
            n-=1
            if i.mnemonic=='jmp' and i.operands[0].type==X.X86_OP_IMM: go=i.operands[0].imm&0xffffffff; break
            if i.mnemonic=='ret': S.append('ret'); return S
            if i.mnemonic=='call' and i.operands[0].type==X.X86_OP_IMM: S.append('call')
            for p in i.operands:
                if p.type==X.X86_OP_IMM and i.mnemonic!='call' and i.mnemonic[0]!='j':
                    v=p.imm&0xffffffff; t=text(im,v) if v>im.base else None
                    S.append('"%s"'%t if t else 'addr' if im.has(v) else hex(v))
                elif p.type==X.X86_OP_MEM:
                    d=p.mem.disp&0xffffffff
                    if not p.mem.base and not p.mem.index and im.has(d):
                        S.append('f%.5g'%struct.unpack_from('<f',im.mem,d-im.base)[0] if im.sec['.rdata'][0]<=d<im.sec['.rdata'][1] and p.size==4 else 'glob')
                    elif p.mem.base and i.reg_name(p.mem.base)!='esp': S.append('+%x'%d)
            if n<=0: break
        if go is None or seen==2: break
        a=go; seen+=1
    return S
def tables(im,f,n):
    """the switches of the function: the list of the targets, one for each value"""
    out=[]; I=[]
    for i in md.disasm(bytes(im.mem[f-im.base:f-im.base+n]),f):
        I.append(i)
        if i.mnemonic=='jmp' and i.operands[0].type==X.X86_OP_MEM and i.operands[0].mem.scale==4:
            T=i.operands[0].mem.disp&0xffffffff; low=0; bound=None; B=None
            for k in reversed(I[-14:-1]):
                if B is None and k.mnemonic in('mov','movzx') and k.operands[1].type==X.X86_OP_MEM and k.operands[1].size==1 and im.text[0]<=k.operands[1].mem.disp&0xffffffff<im.text[1]: B=k.operands[1].mem.disp&0xffffffff
                if k.mnemonic=='cmp' and k.operands[1].type==X.X86_OP_IMM and bound is None: bound=k.operands[1].imm&0xffffffff
                elif bound is not None and k.mnemonic in('add','sub','dec','lea'):
                    o=k.operands
                    if k.mnemonic=='dec': low=1
                    elif k.mnemonic=='lea' and o[1].mem.base and not o[1].mem.index: low=-o[1].mem.disp
                    elif len(o)>1 and o[1].type==X.X86_OP_IMM: low=o[1].imm if k.mnemonic=='sub' else -o[1].imm
                    break
            if bound is None or bound>400: continue
            R=[]
            for v in range(bound+1):
                j=im.mem[B-im.base+v] if B else v
                R.append(im.d(T+4*j))
            out.append((low,R))
    return out
def main():
    if len(sys.argv)<2 or sys.argv[1] not in FILES: sys.exit(__doc__)
    K=sys.argv[1]; T=FILES[K]; pat=re.compile(sys.argv[2] if len(sys.argv)>2 else '')
    built=(glob.glob('src/*/Release/'+T)+glob.glob('src/*/*/Release/'+T))[0]
    A=Image('out/reference/'+T); B=Image(built); sym={}
    for l in open(os.path.splitext(built)[0]+'.map',errors='replace'):
        m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
        if m: v=int(m[2],16); sym[(m[3].split()[-1],m[1])]=v; sym.setdefault(m[1],v)
    bs=sorted({v for v in sym.values()}); import bisect
    size={int(r['addr'],16):int(r['size']) for r in csv.DictReader(open('out/reference/%s-functions.csv'%K))}
    fs=sorted(size); parts=set()
    for l in open('progress/%s-screen-exclude.csv'%K):
        m=re.match(r'0x([0-9a-f]+),.*interior block of',l)
        if m: parts.add(int(m[1],16))
    for i,f in enumerate(fs):
        j=i+1
        while f not in parts and j<len(fs) and fs[j] in parts: size[f]=fs[j]+size[fs[j]]-f; j+=1
    nt=nc=bad=0
    for r in csv.DictReader(open('out/progress/pairs-%s.csv'%K)):
        if r['target']!=T or r['status']!='near' or ':' not in r['symbol'] or not pat.search(r['symbol']): continue
        ob,s=r['symbol'].split(':',1); b=sym.get((ob,s),sym.get(s)); f=int(r['shipped'],16)
        if b is None: continue
        k=bisect.bisect(bs,b); e=bs[k] if k<len(bs) else b+64
        ta,tb=tables(A,f,size.get(f,0)),tables(B,b,e-b)
        if len(ta)!=len(tb): print('%x %s: %d tables, ours %d'%(f,s[:60],len(ta),len(tb)))
        for q,((la,x),(lb,y)) in enumerate(zip(ta,tb)):
            nt+=1
            if la!=lb or len(x)!=len(y): print('%x %s table %d: values %d+%d, ours %d+%d'%(f,s[:60],q,la,len(x),lb,len(y)))
            ga,gb={},{}
            for v in range(min(len(x),len(y))):
                nc+=1; p,o=block(A,x[v]),block(B,y[v])
                c=len(set(p)&set(o)); u=max(1,min(len(set(p)),len(set(o))))
                # cases with one block in retail must have one block in ours
                same=ga.setdefault(x[v],v)==gb.setdefault(y[v],v)
                if c/u<0.6 and set(p)!=set(o) or not same:
                    bad+=1; print('%x %s table %d case %d%s\n    %s\n    %s'%(f,s[:60],q,la+v,'' if same else ' (other group: %d, ours %d)'%(la+ga[x[v]],la+gb[y[v]]),' '.join(p)[:150],' '.join(o)[:150]))
    print('%s: %d tables, %d cases, %d to examine'%(T,nt,nc,bad))
main()
