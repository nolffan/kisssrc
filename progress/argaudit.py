"""argaudit.py -- the constant arguments of the calls in the near functions.

    PYTHONPATH=out/pylib python3 progress/argaudit.py client|server|d3d|cshell|object

For each near function, the tool follows the constants in the registers and
on the stack of the retail function and of ours, from the first instruction to
the last. If the two functions have the same number of calls, it shows each
call with a constant argument that is different. An argument that is not
known in one of them, or that is an address, is not shown. The tool does not
follow the branches, thus some rows are wrong: read the code of each one.
Reads out/progress/pairs-KIND.csv (gametry.py KIND).
"""
import csv,glob,os,re,sys
import capstone
from emudiff import Image
if len(sys.argv)<2: sys.exit(__doc__)
K=sys.argv[1]; T={'client':'client.exe','server':'server.dll','d3d':'d3d.ren','cshell':'cshell.dll','object':'object.lto'}[K]
built=[p for p in glob.glob('src/*/Release/'+T)+glob.glob('src/*/*/Release/'+T)][0]
A=Image('out/reference/'+T); B=Image(built)
sym={};obj={}
for l in open(os.path.splitext(built)[0]+'.map',errors='replace'):
    m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
    if m: a=int(m[2],16); sym.setdefault(m[1],a); obj[(m[3].split()[-1],m[1])]=a
starts=sorted(set(sym.values()))
import bisect
size={int(r[0],16):int(r[1]) for r in list(csv.reader(open('out/reference/%s-functions.csv'%K)))[1:] if len(r)>1}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; X=capstone.x86
def calls(im,a,n):
    reg={}; st=[]; out=[]
    for i in md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a):
        m=i.mnemonic; o=i.operands
        def val(p):
            if p.type==X.X86_OP_IMM: return p.imm&0xffffffff
            if p.type==X.X86_OP_REG: return reg.get(i.reg_name(p.reg))
        if m=='push': st.append(val(o[0]))
        elif m=='pop':
            v=st.pop() if st else None
            if o[0].type==X.X86_OP_REG: reg[i.reg_name(o[0].reg)]=v
        elif m=='call':
            out.append((i.address,st[::-1][:8]))
            for r in('eax','ecx','edx'): reg.pop(r,None)
        elif m=='add' and o[0].type==X.X86_OP_REG and i.reg_name(o[0].reg)=='esp':
            n4=(o[1].imm&0xffffffff)//4 if o[1].type==X.X86_OP_IMM else 0
            del st[max(0,len(st)-n4):]
        elif m=='xor' and o[0].type==o[1].type==X.X86_OP_REG and o[0].reg==o[1].reg: reg[i.reg_name(o[0].reg)]=0
        elif m=='mov' and o[0].type==X.X86_OP_REG and o[0].size==4: reg[i.reg_name(o[0].reg)]=val(o[1])
        elif o and o[0].type==X.X86_OP_REG and m not in('cmp','test'):
            r=i.reg_name(o[0].reg); full={'al':'eax','ah':'eax','ax':'eax','bl':'ebx','bx':'ebx','cl':'ecx','cx':'ecx','dl':'edx','dx':'edx','si':'esi','di':'edi'}.get(r,r)
            reg.pop(full,None)
    return out
rows=diff=skip=0
for r in csv.DictReader(open('out/progress/pairs-%s.csv'%K)):
    if r['target']!=T or r['status']!='near' or ':' not in r['symbol']: continue
    a=int(r['shipped'],16); o,n=r['symbol'].split(':',1); b=obj.get((o,n),sym.get(n))
    if b is None or a not in size: continue
    rows+=1; k=bisect.bisect_right(starts,b)
    x=calls(A,a,size[a]); y=calls(B,b,starts[k]-b if k<len(starts) else size[a])
    if len(x)!=len(y): skip+=1; continue
    L=[]
    for (p,u),(q,v) in zip(x,y):
        d=[(j,s,t) for j,(s,t) in enumerate(zip(u,v)) if s is not None and t is not None and s!=t and not(A.has(s) and B.has(t))]
        if d and d[0][0]<6: L.append('  0x%x: '%p+', '.join('arg%d %x|%x'%z for z in d[:4]))
    if L: diff+=1; print('0x%x %s'%(a,n[:80])); print('\n'.join(L[:8]))
print('%s: %d near functions, %d with a different argument, %d with another number of calls'%(T,rows,diff,skip))
