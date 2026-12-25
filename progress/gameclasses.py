"""gameclasses.py -- the classes of object.lto and their properties, as source.

    python3 progress/gameclasses.py [class ...]

Prints a BEGIN_CLASS ... END_CLASS block (src/AppHeaders/serverobj_de.h) for
each class of the retail object.lto, in the link order. The property tables
are in uninitialized data: the static initializers fill them. This script runs
those initializers (a small part of the x86 instruction set), then it follows
the list of the class definers. Needs out/reference/object.lto and objdump.
"""
import re,struct,subprocess,sys

class PE:
    def __init__(s,p):
        d=s.d=open(p,'rb').read();o=struct.unpack_from('<I',d,60)[0];n,=struct.unpack_from('<H',d,o+6);oh,=struct.unpack_from('<H',d,o+20)
        s.base,=struct.unpack_from('<I',d,o+24+28);s.exp,=struct.unpack_from('<I',d,o+24+96)
        s.sec=[struct.unpack_from('<8sIIII',d,o+24+oh+40*i) for i in range(n)]
    def off(s,a):
        r=a-s.base
        for n,v,va,rs,ro in s.sec:
            if va<=r<va+rs: return ro+r-va
    def u(s,a): 
        o=s.off(a); return struct.unpack_from('<I',s.d,o)[0] if o is not None else None
    def st(s,a):
        o=s.off(a)
        if o is None: return None
        e=s.d.index(b'\0',o); t=s.d[o:e]
        return t.decode('latin-1') if len(t)<80 and all(31<c<127 for c in t) else None
REF='out/reference/object.lto'
s=PE(REF)
I=[];A={}
for l in subprocess.run(['objdump','-d','-Mintel','--no-show-raw-insn',REF],capture_output=True,text=True,check=True).stdout.splitlines():
    m=re.match(r'\s*([0-9a-f]+):\t(.*?)\s*$',l)
    if m: A[int(m[1],16)]=len(I); I.append((int(m[1],16),re.sub(r'\s+',' ',m[2])))
mem={}
def rd(a,n):
    r=0
    for i in range(n):
        b=mem.get(a+i)
        if b is None:
            o=s.off(a+i); b=s.d[o] if o is not None and a>0x10000000 else 0
        r|=b<<(8*i)
    return r
def wr(a,v,n):
    for i in range(n): mem[a+i]=(v>>(8*i))&255
R={}
sub={'ax':('eax',0,2),'bx':('ebx',0,2),'cx':('ecx',0,2),'dx':('edx',0,2),'si':('esi',0,2),'di':('edi',0,2),'bp':('ebp',0,2)}
for r in 'abcd': sub[r+'l']=('e%sx'%r,0,1); sub[r+'h']=('e%sx'%r,1,1)
def ea(t):
    t=t.replace('ds:','').replace('fs:',''); 
    if t.startswith('0x'): return int(t,16)
    t=t.strip('[]'); v=0
    for sg,p in re.findall(r'([+-]?)([^+-]+)',t):
        if '*' in p: a,b=p.split('*'); x=R[a]*int(b)
        elif p.startswith('0x'): x=int(p,16)
        else: x=R[p]
        v+= -x if sg=='-' else x
    return v&0xffffffff
def size(o,other=''):
    if 'DWORD' in o: return 4
    if 'WORD' in o: return 2
    if 'BYTE' in o: return 1
    if o in sub: return sub[o][2]
    if o in R: return 4
    return size(other) if other else 4
def get(o,n):
    if o in R: return R[o]
    if o in sub: r,k,z=sub[o]; return (R[r]>>(8*k))&((1<<8*z)-1)
    if re.fullmatch(r'0x[0-9a-f]+',o): return int(o,16)&0xffffffff
    return rd(ea(re.sub(r'^\w+ PTR ','',o)),n)
def put(o,v,n):
    v&=(1<<8*n)-1
    if o in R: R[o]=v; return
    if o in sub: r,k,z=sub[o]; m=((1<<8*z)-1)<<(8*k); R[r]=(R[r]&~m)|(v<<(8*k)); return
    wr(ea(re.sub(r'^\w+ PTR ','',o)),v,n)
def push(v): R['esp']-=4; wr(R['esp'],v,4)
def pop(): v=rd(R['esp'],4); R['esp']+=4; return v
def run(a):
    for r in('eax','ebx','ecx','edx','esi','edi','ebp'): R[r]=0
    R['esp']=0x7f0000; push(0xdeadbeef); n=0
    while n<4000:
        n+=1; ad,i=I[A[a]]; nx=I[A[a]+1][0]; op,_,ar=i.partition(' '); ar=ar.split('#')[0].strip()
        p=[x.strip() for x in ar.split(',')] if ar else []
        if op=='mov': z=size(p[0],p[1]); put(p[0],get(p[1],z),z)
        elif op=='lea': R[p[0]]=ea(p[1])
        elif op=='push': push(get(p[0],4))
        elif op=='pop': R[p[0]]=pop()
        elif op in('xor','or','and','add','sub'):
            z=size(p[0],p[1]); x,y=get(p[0],z),get(p[1],z)
            if op in('or',) and p[1]=='0xffffffff': y=0xffffffff
            put(p[0],{'xor':x^y,'or':x|y,'and':x&y,'add':x+y,'sub':x-y}[op],z)
        elif op=='nop': pass
        elif op=='jmp': a=int(p[0],16); continue
        elif op=='ret': return True
        elif op=='call':
            t=int(p[0],16)
            if t==0x10008a80:
                for k in range(3): wr(R['ecx']+4*k,pop(),4)
                R['eax']=R['ecx']
            elif t==0x10008040:
                q=[pop() for _ in range(8)]; c=R['ecx']
                wr(c,q[0],4);wr(c+4,q[1],2);wr(c+8,q[2],4);wr(c+12,q[3],4);wr(c+16,q[4],4);wr(c+20,q[5],4);wr(c+24,q[6],4);wr(c+28,q[7],2);wr(c+32,0,4)
            else: return 'call %x'%t
        else: return i
        a=nx
    return 'long'
def fl(v):
    f=struct.unpack('<f',struct.pack('<I',v))[0]
    for k in range(1,10):
        t='%.*g'%(k,f)
        if struct.pack('<f',float(t))==struct.pack('<f',f): break
    if 'e' in t: t=('%.9f'%f).rstrip('0').rstrip('.')
    return t+('.0f' if '.' not in t else 'f')
want=sys.argv[1:]
T=[]; a=0x10129004
while rd(a,4): T.append(rd(a,4)); a+=4
for t in T:
    try: run(t)
    except (KeyError,ValueError,TypeError,IndexError): pass   # not a class: the code does something that run() does not know
def cs(v):
    e=''
    while rd(v,1) and len(e)<300: e+=chr(rd(v,1)); v+=1
    return e.replace('\\','\\\\').replace('"','\\"')
FL={1<<0:'PF_HIDDEN',1<<1:'PF_RADIUS',1<<2:'PF_DIMS',1<<3:'PF_FIELDOFVIEW',1<<4:'PF_LOCALDIMS',1<<5:'PF_GROUPOWNER'}
def flags(f):
    if not f: return '0'
    r=[]
    G=(f>>6)&0x3f
    if G: r.append('PF_GROUP%d'%[k+1 for k in range(6) if G>>k&1][0]) if bin(G).count('1')==1 else r.append('0x%x'%(G<<6))
    for b,n in FL.items():
        if f&b: r.append(n)
    if f>>12: r.append('0x%x'%(f>>12<<12))
    return ' | '.join(r)
def block(ad):
    nm0=cs(rd(ad,4)); par=rd(ad+4,4); np=rd(ad+28,2); pp=rd(ad+32,4)
    o=['// 0x%08x  size 0x%x  constructor 0x%08x  destructor 0x%08x'%(ad,rd(ad+36,4),rd(ad+12,4),rd(ad+16,4)),'BEGIN_CLASS(%s)'%nm0]
    for k in range(np):
        q=pp+36*k; nm=cs(rd(q,4)); ty=rd(q+4,2); v=[rd(q+8+4*j,4) for j in range(3)]; f=rd(q+20,4); st=rd(q+24,4); fg=rd(q+28,2)
        if ty==0: o.append('\tADD_STRINGPROP_FLAG(%s, %s, %s)'%(nm,'"%s"'%cs(st) if st else 'NULL',flags(fg)))
        elif ty==1: o.append('\tADD_VECTORPROP_VAL_FLAG(%s, %s, %s)'%(nm,', '.join(map(fl,v)),flags(fg)))
        elif ty==2: o.append('\tADD_COLORPROP_FLAG(%s, %s, %s)'%(nm,', '.join(map(fl,v)),flags(fg)))
        elif ty==3: o.append('\tADD_REALPROP_FLAG(%s, %s, %s)'%(nm,fl(f),flags(fg)))
        elif ty in(4,8,9): o.append('\tADD_PROP_FLAG(%s, %s, %s, %s, %s)'%(nm,{4:'PT_FLAGS',8:'PT_UNKNOWN8',9:'PT_UNKNOWN9'}[ty],fl(f),'"%s"'%cs(st) if st else '0',flags(fg)))
        elif ty==5: o.append('\tADD_BOOLPROP_FLAG(%s, %s, %s)'%(nm,'%d'%int(float(fl(f)[:-1])),flags(fg)))
        elif ty==6: o.append('\tADD_LONGINTPROP_FLAG(%s, %s, %s)'%(nm,'%d'%int(float(fl(f)[:-1])),flags(fg)))
        elif ty==7: o.append('\tADD_ROTATIONPROP_FLAG(%s, %s)  // %s'%(nm,flags(fg),' '.join(map(fl,v))))
        else: o.append('\t??? type %d %s'%(ty,nm))
    fn=lambda v:'NULL' if not v else 'fn_%x'%v
    fl0=rd(ad+8,4); f=' | '.join(n for b,n in((1,'CF_HIDDEN'),(2,'CF_NORUNTIME'),(4,'CF_STATIC'),(8,'CF_ALWAYSLOAD')) if fl0&b) or '0'
    em,om=fn(rd(ad+20,4)),fn(rd(ad+24,4))
    if par: o.append('END_CLASS_DEFAULT_FLAGS(%s, %s, %s, %s, %s)'%(nm0,cs(rd(par,4)),em,om,f))
    else: o.append('END_CLASS_DEFAULT_NOPARENT(%s, %s, %s)'%(nm0,em,om))
    return '\n'.join(o)
if __name__=='__main__':
    d=rd(0x1016de84,4); L=[]          # __g_ClassDefinerHead
    while d: L.append(rd(d,4)); d=rd(d+4,4)
    L.reverse()                        # the link order
    for ad in L:
        if not want or cs(rd(ad,4)) in want: print(block(ad)+'\n')
    print('// %d classes'%len(L))
