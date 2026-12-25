"""flagaudit.py -- the flags that the near functions of retail and ours test, set and clear.

    PYTHONPATH=out/pylib python3 progress/flagaudit.py object|cshell

The program changes `test`, `and` and `or` with a number to the bits of the
32-bit value (`test ah,2` is `test:200`). A line shows the bits that only one of
the two functions has. Tests of the FPU status are not shown.
"""
import bisect,collections,sys
import capstone
import emudiff as E
if len(sys.argv)<2: sys.exit(__doc__)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
K,A,B,sym,names,m,rn,F=E.load(sys.argv[1]); bs=sorted(names)
def flags(im,a,n):
    c=set()
    for i in md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a):
        if i.mnemonic not in('test','and','or') or i.operands[-1].type!=capstone.x86.X86_OP_IMM: continue
        v=i.operands[1].imm; o=i.operands[0]; sh=0
        if o.type==capstone.x86.X86_OP_REG and i.reg_name(o.reg) in('ah','bh','ch','dh'): sh=8
        if o.type==capstone.x86.X86_OP_MEM and o.size==1: sh=8*(o.mem.disp&3)
        full={1:0xff,2:0xffff,4:0xffffffff}[o.size]; v&=full
        k=('clear',(~v&full)<<sh) if i.mnemonic=='and' else (i.mnemonic,v<<sh)
        if k not in(('test',0x4100),('test',0x100),('test',0x4000)): c.add(k)
    return c
n=0
for a,b,size,st,s in F:
    if st!='near': continue
    n+=1; j=bisect.bisect(bs,b); e=bs[j] if j<len(bs) else b+size
    x,y=flags(A,a,size),flags(B,b,e-b)
    if x!=y: print('%x %s | retail %s | ours %s'%(a,s.split(':',1)[-1][:70],' '.join('%s:%x'%q for q in sorted(x-y)),' '.join('%s:%x'%q for q in sorted(y-x))))
print('%d functions compared'%n)
