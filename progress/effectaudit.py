"""effectaudit.py -- what a near function does, without the registers and the order.

    python3 progress/effectaudit.py [client|server|d3d|cshell|object|dedicated ...] [-m N] [-x KINDS] [-n]

For each near function it makes the SET of these effects in retail and in our
image, and shows the effects that only one of the two has:

    ld/st OFF.W     a read or a write of [register+OFF], W bytes (not the stack)
    st OFF=IMM      a write of a number
    ret N           the bytes of the parameters that the function removes
    vcall OFF       a call through a table
    call NAME       a call of a function that has a place in both images
    push IMM        a number as a parameter
    cmp IMM         a number in a test
    signed/unsigned the type of the compares and of the divisions, movsx/movzx
    fsub fdiv ...   the operations of the FPU

A set has no counts: the compiler makes copies of code. Thus a line here is a
wrong member, a missing store, a missing parameter or a wrong type more often
than in a comparison of the instructions. An offset can also be different
because one compiler run keeps a pointer to a part of the object.
-n compares only the numbers and the strings that the function uses, in no matter
which instruction: a number in a test, a parameter, a store, a float constant,
the offset of a call through a table. It has the fewest false lines.
-m N shows only functions with at most N lines (default 6). -x ld,st removes
these kinds. Reads the same files as nearclass.py.
"""
import bisect,csv,multiprocessing,os,re,struct,sys
sys.path[:0]=['out/pylib','progress']
import capstone
from capstone import x86
import nearclass as N
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); MD.detail=True
SG={'jl':'signed','jg':'signed','jle':'signed','jge':'signed','jb':'unsigned','ja':'unsigned','jbe':'unsigned','jae':'unsigned',
    'idiv':'idiv','div':'div','movsx':'movsx','movzx':'movzx','sar':'sar','shr':'shr'}
def effects(im,a,n,names):
    E=set()
    for i in MD.disasm(im.read(a,n).rstrip(b'\x90\xcc'),a):
        m=i.mnemonic; ops=i.operands
        if m in SG: E.add(SG[m])
        elif m[0]=='f' and m[:4] in('fsub','fdiv','fsqr','fabs','fchs','fild','fist','fmul','fadd','fpat','fsin','fcos','fiad','fimu','fisu','fidi'): E.add(m[:4])
        if m=='ret': E.add('ret %d'%(ops[0].imm if ops else 0)); continue
        if m=='call':
            o=ops[0]
            if o.type==x86.X86_OP_IMM: E.add('call '+names.get(o.imm,'?'))
            elif o.type==x86.X86_OP_MEM and o.mem.base: E.add('vcall %x'%o.mem.disp)
            continue
        if m[0]=='j': continue
        if m=='push' and ops[0].type==x86.X86_OP_IMM and not im.lo<=ops[0].imm<im.hi: E.add('push %x'%(ops[0].imm&0xffffffff))
        if m=='cmp' and ops[1].type==x86.X86_OP_IMM and not im.lo<=ops[1].imm<im.hi: E.add('cmp %x'%(ops[1].imm&(1<<8*ops[0].size)-1))
        if m=='lea' or m=='nop': continue
        for k,o in enumerate(ops):
            if o.type!=x86.X86_OP_MEM or not o.mem.base and not o.mem.index: continue
            b=i.reg_name(o.mem.base) if o.mem.base else ''
            if b in('esp','ebp') and (b=='esp' or o.mem.disp<0 or FR[0]): continue
            d=o.mem.disp
            if im.lo<=d<im.hi: continue
            w=k==0 and m in('mov','add','sub','or','and','xor','inc','dec','fst','fstp') and m not in('cmp','test')
            E.add('%s %x.%d'%('st' if w else 'ld',d&0xffffffff,o.size))
            if w and m=='mov' and ops[1].type==x86.X86_OP_IMM: E.add('st %x=%s'%(d&0xffffffff,'@' if im.lo<=ops[1].imm<im.hi else '%x'%(ops[1].imm&(1<<8*o.size)-1)))
    return E
def lit(im,v,size):
    """the value of a constant in the image: a string, or a float"""
    b=im.read(v,64)
    if size==0:
        s=b.split(b'\0')[0]
        return repr(s.decode('latin1')) if len(s)>2 and all(9<=c<127 for c in s) else None
    if len(b)<size: return None
    f=struct.unpack('<f' if size==4 else '<d',b[:size])[0]
    return 'float %.6g'%f
def numbers(im,a,n,names):
    E=set()
    for i in MD.disasm(im.read(a,n).rstrip(b'\x90\xcc'),a):
        m=i.mnemonic; ops=i.operands
        if m=='ret': E.add('ret %d'%(ops[0].imm if ops else 0)); continue
        if m=='call':
            if ops[0].type==x86.X86_OP_MEM and ops[0].mem.base: E.add('vcall %x'%ops[0].mem.disp)
            continue
        if m[0]=='j' or m in('lea','nop'): continue
        if any(o.type==x86.X86_OP_REG and i.reg_name(o.reg)=='esp' for o in ops) and m in('add','sub','and'): continue
        for o in ops:
            if o.type==x86.X86_OP_IMM:
                v=o.imm&0xffffffff
                if im.lo<=v<im.hi:
                    s=lit(im,v,0)
                    if s: E.add(s)
                    continue
                if m in('shl','sar','shr') : continue
                if o.size==4 and 0x38000000<=v<0x4a000000 or 0xb8000000<=v<0xca000000: E.add('float %.6g'%struct.unpack('<f',struct.pack('<I',v))[0]); continue
                v&=(1<<8*ops[0].size)-1
                if ops[0].size<4 and v>>(8*ops[0].size-1): v|=0xffffffff<<(8*ops[0].size)&0xffffffff
                E.add('%x'%v)
            elif o.type==x86.X86_OP_MEM and not o.mem.base and not o.mem.index and m[0]=='f':
                s=lit(im,o.mem.disp&0xffffffff,o.size)
                if s: E.add(s)
    return E-{'0','1','ffffffff','float 0','float 1'}
FR=[False]; NUM=[False]
def frame(im,a): return im.read(a,3)==b'\x55\x8b\xec'
def work(j):
    lab,a,n,b,m,sym=j; r,o=I[lab]
    f=numbers if NUM[0] else effects
    FR[0]=frame(r,a); x=f(r,a,n,NM[lab][0]); FR[0]=frame(o,b); y=f(o,b,m,NM[lab][1])
    for s in(x,y): s.discard('call ?')
    # the same number as a compare with a register that holds it is not a finding
    return lab,a,n,sym,sorted(x-y),sorted(y-x)
def main():
    A=sys.argv[1:]
    if '-n' in A: A.remove('-n'); NUM[0]=True
    opt={'-m':'6','-x':''}
    for f in opt:
        if f in A: i=A.index(f); opt[f]=A[i+1]; del A[i:i+2]
    global I,NM; I={}; NM={}; jobs=[]
    st={(r[0],r[1]):(int(r[2]),r[3]) for r in csv.reader(open('out/progress/functions.csv')) if r[1].startswith('sub_')}
    pairs=list(csv.reader(open('out/progress/pairs.csv')))[1:]
    for k in A or list(N.IMAGES):
        lab,p=N.IMAGES[k]; ext=lab.split('.')[1]; I[lab]=(N.Image('out/reference/'+lab),N.Image(f'src/{p}.{ext}')); M={}; P=[]
        for l in open(f'src/{p}.map',errors='replace'):
            q=re.match(r'\s*0001:\S+\s+(\S+)\s+([0-9a-f]{8}) (.*?)(\S+)$',l)
            if q: M.setdefault((q[4].replace('.obj','').split(':')[-1],q[1]),int(q[2],16)); M.setdefault(q[1],int(q[2],16)); P.append(int(q[2],16))
        P=sorted(set(P)); nr,no={},{}
        for r in pairs:
            if r[0]!=lab: continue
            a=int(r[1],16); o,_,n=r[3].partition(':'); o=re.sub(r'.*\(|\)|\.obj','',o); b=M.get((o,n)) or M.get(n)
            if not b: continue
            nr[a]=no[b]=n; s=st.get((lab,'sub_%x'%a))
            if s and s[1]=='near': i=bisect.bisect(P,b); jobs.append((lab,a,s[0],b,(P[i]-b) if i<len(P) else s[0],r[3]))
        NM[lab]=(nr,no)
    with multiprocessing.get_context('fork').Pool(min(8,os.cpu_count())) as pool: res=pool.map(work,jobs,8)
    X=tuple(opt['-x'].split(',')) if opt['-x'] else ()
    n=0
    for lab,a,z,sym,x,y in sorted(res,key=lambda r:(r[0],len(r[4])+len(r[5]),r[1])):
        x=[e for e in x if e.split()[0] not in X]; y=[e for e in y if e.split()[0] not in X]
        if not x and not y or len(x)+len(y)>int(opt['-m']): continue
        n+=1; print(f"{lab.split('.')[0]} {a:#x} {z} {sym[:80]}\n    retail: {'; '.join(x) or '-'}\n    ours:   {'; '.join(y) or '-'}")
    print(n,'functions')
if __name__=='__main__': main()
