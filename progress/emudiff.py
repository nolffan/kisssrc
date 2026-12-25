"""emudiff.py -- run a near function of retail and ours in an emulator, compare.

    PYTHONPATH=out/pylib python3 progress/emudiff.py object|cshell [REGEX] [-n SEEDS] [-v] [-i]

A near function has other bytes than retail. This tool looks for differences
that a player could see. It gives the two functions the same input (seeded
data in the object, the arguments and the globals) and replaces the engine
with stubs. Then it compares the calls to the engine with their arguments, the
result, and the memory. It cannot prove that two functions are equal: `cover`
tells how much of the retail function did run.

The first 8 seeds are random dwords. The others give each field a value of its
kind (`fields`), and run ours only when the seed gives new coverage. `-i` runs
identical functions: a control, there must be almost no difference. In each
second seed of them, the calls to other functions with a pair are stubs too:
thus a bad pointer in a base class does not end the run.

Needs unicorn and capstone, out/reference/, a build, and out/progress/pairs-KIND.csv (gametry.py writes it).
Results: out/emudiff-<dll>.txt, one block for each function that differs.
"""
import bisect,collections,csv,os,re,struct,sys,random,multiprocessing,pickle
from unicorn import *
from unicorn.x86_const import *
import capstone

KIND={'object':dict(ref='object.lto',built='src/game/ObjectDLL/Release/object',
        g={'?g_pServerDE@@3PAVServerDE@@A':('ServerDE',0x1016de80),'?g_pPhysicsLT@@3PAVPhysicsLT@@A':('PhysicsLT',0x1016de64),'?g_pCommonLT@@3PAVCommonLT@@A':('CommonLT',0x1016de68)},
        crt={'_rand':0x101055ce,'??2@YAPAXI@Z':0x1010517e,'??3@YAXPAX@Z':0x10105066,'_atexit':0x101056c0},
        engine=('server_de.h','ServerDE'),pool=['CStump','CPlayerObj','CBaseClass','CDoor','CBaseMonster','CSpawner','CNodeVolume','CBaseAI']),
      'cshell':dict(ref='cshell.dll',built='src/game/ClientShellDLL/Release/cshell',
        g={'?g_pClientDE@@3PAVClientDE@@A':('ClientDE',0x201c8dfc),'?g_pCommonLT@@3PAVCommonLT@@A':('CommonLT',0x201c8de0),'?g_pPhysicsLT@@3PAVPhysicsLT@@A':('PhysicsLT',0x201c8de4)},
        crt={'_rand':0x200e5dd9,'??2@YAPAXI@Z':0x200e547a,'??3@YAXPAX@Z':0x200e541e,'_atexit':0x200e666e},
        engine=('client_de.h','ClientDE'),pool=['ClientShell'])}
M32=0xffffffff
STACK=0x0f000000; STKSZ=0x40000; RET=0x0effff00
IFACE=0x50000000; STUB=0x51000000; RESULT=0x52000000
UNIT=0x53000000; POOL=0x70000000; THIS=0x71000000; SCR=0x73000000; STRS=0x74000000; HEAP=0x75000000
STRINGS=['','Idle','Player','models/x.abc','1','12.5','Walk','sounds/a.wav','cmd arg','on']
LIMIT=60000
PLAIN=8     # so many seeds have input without types

# ------------------------------------------------------------------ headers
def split(a):
    o=[];d=0;c=''
    for ch in a:
        if ch=='(':d+=1
        if ch==')':d-=1
        if ch==','and not d:o.append(c);c=''
        else:c+=ch
    if c.strip() and c.strip()!='void':o.append(c)
    return [' '.join(x.split()) for x in o]
def iface(path,name,first,v0):
    x=open(path,errors='replace').read(); x=re.sub(r'//.*|(?m:^[ \t]*#.*)','',x); x=re.sub(r'/\*.*?\*/','',x,flags=re.S)
    i=re.search(r'class %s\b[^;{]*\{'%name,x).end(); d=1; j=i
    while d: d+={'{':1,'}':-1}.get(x[j],0); j+=1
    b=re.sub(r'\{[^{}]*\}',';',x[i:j-1]); fp={};vt={};o=first;v=v0
    for st in b.split(';'):
        st=re.sub(r'\b(public|private|protected)\s*:','',' '.join(st.split())).strip()
        m=re.search(r'^(.*?)\(\s*\*\s*(\w+)\s*\)\s*\((.*)\)',st)
        if m: fp[o]=(m[2],m[1].strip(),split(m[3]),0); o+=4; continue
        m=re.match(r'virtual\b([^(]*?)(~?\w+)\s*\((.*)\)',st)
        if m: vt[v]=(m[2],m[1].strip(),split(m[3]),1); v+=4
    return fp,vt,v

# ------------------------------------------------------------------ mangled names
class Mangled:
    """The class, the result and the argument types of a VC6 symbol."""
    def __init__(s,t):
        s.t=t;s.i=0;s.names=[];s.types=[];s.cls=None;s.this=False;s.ret='X';s.args=None
        try: s.parse()
        except Exception: s.args=None
    def c(s): ch=s.t[s.i]; s.i+=1; return ch
    def frag(s):
        ch=s.t[s.i]
        if ch.isdigit(): s.i+=1; return s.names[int(ch)]
        if s.t.startswith('?$',s.i):
            s.i+=2; sv=(s.names,s.types); s.names=[];s.types=[]; n=s.frag(); a=[]
            while s.t[s.i]!='@':
                if s.t.startswith('$0',s.i):
                    s.i+=2
                    if s.t[s.i].isdigit(): s.i+=1
                    else:
                        while s.c()!='@': pass
                    a.append('n')
                else: a.append(s.type())
            s.i+=1; s.names,s.types=sv; n='?$'+n
        else: j=s.t.index('@',s.i); n=s.t[s.i:j]; s.i=j+1
        if len(s.names)<10 and n not in s.names: s.names.append(n)
        return n
    def scope(s):
        o=[]
        while s.t[s.i]!='@': o.append(s.frag())
        s.i+=1; return o
    def type(s):
        ch=s.c()
        if ch=='_': return '_'+s.c()
        if ch=='?': s.c(); return s.type()
        if ch in 'PQRSA':
            if s.t[s.i]=='6':
                s.i+=1; s.c(); s.type() if s.t[s.i]!='X' else s.c(); s.arglist(); s.i+=1; return 'P6'
            s.c(); return 'P'+s.type()
        if ch in 'VUT': return ch+s.scope()[0]
        if ch=='W': s.c(); s.scope(); return 'H'
        if ch in 'XDCEFGHIJKMNO': return ch
        raise ValueError(ch)
    def arglist(s):
        o=[]
        if s.t[s.i]=='X': s.i+=1; return o
        while s.t[s.i] not in '@Z':
            if s.t[s.i].isdigit(): o.append(s.types[int(s.c())]); continue
            j=s.i; t=s.type(); o.append(t)
            if s.i-j>1 and len(s.types)<10: s.types.append(t)
        if s.t[s.i]=='@': s.i+=1
        return o
    def parse(s):
        t=s.t
        if t[0]!='?': return
        s.i=1; ctor=False
        if t.startswith('??'):
            s.i=2; op=s.c(); ctor=op in '01'
            if op=='_': s.c(); s.args=None
        else: s.frag()
        sc=s.scope(); s.cls=sc[0] if sc else None
        a=s.c()
        if a=='Y': pass
        elif a in 'ABEFIJMNQRUV': s.this=True; s.c()
        elif a in 'CDKLST': pass
        else: return
        s.c()
        if s.t[s.i]=='@': s.i+=1; s.ret='X'
        else: s.ret='S'+s.type() if s.t.startswith('?A',s.i) else s.type()
        s.args=s.arglist()
        if ctor and t[2]=='0': s.ret='X'

# ------------------------------------------------------------------ images
class Image:
    def __init__(s,p):
        d=s.raw=open(p,'rb').read(); o=struct.unpack_from('<I',d,60)[0]; n,oh=struct.unpack_from('<H',d,o+6)[0],struct.unpack_from('<H',d,o+20)[0]
        s.base,=struct.unpack_from('<I',d,o+52); s.size=struct.unpack_from('<I',d,o+80)[0]; s.mem=bytearray((s.size+0xfff)&~0xfff); s.sec={}
        for i in range(n):
            nm,vs,va,rs,ro=struct.unpack_from('<8sIIII',d,o+24+oh+40*i); s.mem[va:va+rs]=d[ro:ro+rs]; s.sec[nm.strip(b'\0').decode()]=(s.base+va,s.base+va+max(vs,rs))
        s.text=s.sec['.text']; s.data=s.sec['.data']; s.imports={}
        q=struct.unpack_from('<I',d,o+24+104)[0]
        while q and struct.unpack_from('<I',s.mem,q+12)[0]:
            lk,_,_,nm,ft=struct.unpack_from('<5I',s.mem,q); k=0
            while 1:
                v,=struct.unpack_from('<I',s.mem,(lk or ft)+4*k)
                if not v: break
                s.imports[s.base+ft+4*k]='#%d'%(v&0xffff) if v>>31 else s.z(s.base+v+2)
                k+=1
            q+=20
    def z(s,a): a-=s.base; return s.mem[a:s.mem.index(0,a)].decode('latin1')
    def d(s,a): return struct.unpack_from('<I',s.mem,a-s.base)[0]
    def has(s,a): return s.base<=a<s.base+len(s.mem)

def load(kind):
    K=KIND[kind]; A=Image('out/reference/'+K['ref']); B=Image(K['built']+os.path.splitext(K['ref'])[1])
    sym={};names={}; objsym={}
    for l in open(K['built']+'.map',errors='replace'):
        m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
        if m: a=int(m[2],16); sym.setdefault(m[1],a); names.setdefault(a,m[1]); objsym[(m[3].split()[-1],m[1])]=a
    P=[r for r in csv.DictReader(open('out/progress/pairs-%s.csv'%kind)) if r['target']==K['ref'] and ':' in r['symbol']]
    size={int(r[0],16):int(r[1]) for r in list(csv.reader(open('out/reference/%s-functions.csv'%kind)))[1:]}
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
    m={};rn={};F=[]
    def ours(r):
        o,n=r['symbol'].split(':',1); return objsym.get((o,n),sym.get(n))
    for r in P:
        a=int(r['shipped'],16); b=ours(r)
        rn[a]=r['symbol'].split(':',1)[1]
        if b is None: continue
        m.setdefault(b,a); F.append((a,b,size.get(a,0),r['status'],r['symbol']))
    vote=collections.defaultdict(collections.Counter)
    for a,b,n,st,sy in F:
        if st not in('identical','small'): continue
        x=bytes(A.mem[a-A.base:a-A.base+n]); y=bytes(B.mem[b-B.base:b-B.base+n])
        for i,j in zip(md.disasm(x,a),md.disasm(y,b)):
            if i.size!=j.size or i.mnemonic!=j.mnemonic: break
            for p,q in zip(i.operands,j.operands):
                if p.type!=q.type: break
                u,v=(p.imm,q.imm) if p.type==capstone.x86.X86_OP_IMM else (p.mem.disp,q.mem.disp) if p.type==capstone.x86.X86_OP_MEM else (0,0)
                u&=M32;v&=M32
                if A.has(u) and B.has(v): vote[v][u]+=1
    named=set(m)
    for v,c in vote.items():
        if v not in named: m[v]=c.most_common(1)[0][0]
    for n,(i,ad) in K['g'].items(): m[sym[n]]=ad
    for n,ad in K['crt'].items():
        if n in sym: m[sym[n]]=ad
    return K,A,B,sym,names,m,rn,F

# ------------------------------------------------------------------ typed input
def fields(im,md,a,n):
    """The fields that a function uses: {offset: (kind, constants)}, its other
    constants, its floats. Kinds: b byte, w word, f float, p pointer, d other."""
    from capstone import x86 as X
    F={};V=set();FC=set();src={};frame=False
    code=list(md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a))
    def put(d,k,v=()):
        o=F.setdefault(d,[k,set()])
        if k=='p' or o[0]=='d': o[0]=k
        o[1].update(v)
    for i,c in enumerate(code[:3]):
        if c.mnemonic=='mov' and c.op_str=='ebp, esp': frame=True
    for i,c in enumerate(code):
        ops=c.operands; key=None
        for o in ops:
            if o.type!=X.X86_OP_MEM: continue
            b=o.mem.base and c.reg_name(o.mem.base); d=o.mem.disp
            if b in src and src[b] is not None: put(src[b],'p')
            if not b:
                if c.mnemonic[0]=='f' and o.size==4 and im.has(d&M32) and im.sec['.rdata'][0]<=(d&M32)<im.sec['.rdata'][1]: FC.add(im.d(d&M32))
                continue
            if b=='esp' or b=='ebp' and frame or o.mem.index or not 0<=d<0x4000: continue
            k='f' if c.mnemonic[0]=='f' and not c.mnemonic.startswith('fi') and o.size==4 else {1:'b',2:'w'}.get(o.size,'d')
            if c.mnemonic!='lea' and o.size<=4: put(d,k); key=d
        im_=[o.imm&M32 for o in ops if o.type==X.X86_OP_IMM]
        if c.mnemonic in('cmp','sub','test','and') and im_ and im_[0]<0x10000:
            v={im_[0]}
            if c.mnemonic in('cmp','sub'): v|={im_[0]+1,max(0,im_[0]-1)}
            if any(x.mnemonic=='ja' for x in code[i+1:i+3]): v|=set(range(0,min(im_[0],300)+8))
            r=ops[0].type==X.X86_OP_REG and c.reg_name(ops[0].reg)
            if key is not None: put(key,F[key][0],v)
            elif r in src and src[r] is not None: put(src[r],F[src[r]][0],v)
            V|=v
        if c.mnemonic=='call': src={k:v for k,v in src.items() if k in('ebx','esi','edi','ebp')}
        elif ops and ops[0].type==X.X86_OP_REG and c.mnemonic not in('cmp','test','push'):
            r=c.reg_name(ops[0].reg); src[r]=key if c.mnemonic.startswith('mov') and len(ops)>1 and ops[1].type==X.X86_OP_MEM else src.get(c.reg_name(ops[1].reg)) if c.mnemonic=='mov' and len(ops)>1 and ops[1].type==X.X86_OP_REG else src.get(r) if c.mnemonic in('dec','inc','add','sub') else None
    return {d:(k,sorted(v)) for d,(k,v) in F.items()},sorted(V),sorted(FC)
def typed(w,R,k,v):
    if k=='p' and not(v and R.random()<.6): return struct.pack('<I',R.choice([0]+[w.ptr(R)]*6))
    if k=='f':
        c=[struct.unpack('<f',struct.pack('<I',x))[0] for x in w.hint[2]]; c=[x for x in c if x==x and 1e-3<abs(x)<1e6] or [1.0]
        x=R.choice([0.0,0.0,1.0,R.uniform(-1,1),R.uniform(0,20),R.uniform(-400,400),R.uniform(90,110)]+[R.choice(c)*R.choice([.5,.9,1,1.1,2])]*4)
        return struct.pack('<f',round(x,3))
    x=R.choice(([0,1] if k=='b' or v else [0,1,2,3,w.ptr(R),R.randrange(64)])+(v*2 if len(v)<4 else v))
    return struct.pack('<I',x&M32)[:{'b':1,'w':2}.get(k,4)]

# ------------------------------------------------------------------ the machine
def rnd(*k): return random.Random(repr(k))
class Side:
    def __init__(s,img,w,which):
        s.im=img;s.w=w;s.which=which; u=s.u=Uc(UC_ARCH_X86,UC_MODE_32)
        u.mem_map(img.base,len(img.mem)); u.mem_write(img.base,bytes(img.mem))
        u.mem_map(STACK,STKSZ,UC_PROT_READ|UC_PROT_WRITE); u.mem_map(0,0x1000); u.mem_map(RET&~0xfff,0x1000)
        u.mem_map(IFACE,0x100000); u.mem_map(STUB,0x100000); u.mem_map(RESULT,0x1000)
        s.stubs=dict(w.stubs); s.lazy=set(); s.seed=0; s.log=[]; s.cnt=collections.Counter(); s.heap=HEAP; s.cover=None; s.reason=''
        for a,(kind,idx,sig,pops) in s.stubs.items():
            fl=re.search(r'\b(float|DFLOAT)$',sig[1]) is not None
            u.mem_write(a,(b'\xd9\x05' if fl else b'\xa1')+struct.pack('<I',RESULT)+(b'\xc2'+struct.pack('<H',pops)))
        for a,v in w.ifmem.items(): u.mem_write(a,struct.pack('<I',v))
        k=STUB+0x80000; s.special={}
        for a,n in img.imports.items():
            u.mem_write(a,struct.pack('<I',k)); u.mem_write(k,b'\xa1'+struct.pack('<I',RESULT)+b'\xc2'+struct.pack('<H',4*w.winargs(n))); s.stubs[k]=('import',0,(n,'int',['int']*w.winargs(n),0),0); k+=16
        for n,ad in w.K['crt'].items():
            a=ad if which=='A' else w.sym.get(n)
            if a: u.mem_write(a,b'\xa1'+struct.pack('<I',RESULT)+b'\xc3'); s.special[a]=n; s.stubs[a]=('crt',0,(n,'int',[],0),0)
        u.hook_add(UC_HOOK_MEM_UNMAPPED,s.unmapped)
        u.hook_add(UC_HOOK_CODE,s.stub,begin=STUB,end=STUB+0xfffff)
        for a in s.special: u.hook_add(UC_HOOK_CODE,s.stub,begin=a,end=a)
        u.hook_add(UC_HOOK_CODE,s.wild,begin=IFACE,end=IFACE+0xfffff)
        u.hook_add(UC_HOOK_CODE,s.wild,begin=0,end=0xfff)
        rd=img.sec['.rdata'][0]; u.hook_add(UC_HOOK_CODE,s.wild,begin=rd,end=img.base+len(img.mem)-1)
        for g,(i,ad) in w.K['g'].items(): s.setg(ad if which=='A' else w.sym[g],w.ifaddr[i])
        s.pristine=None
        u.mem_protect(img.base,img.data[0]-img.base,UC_PROT_READ|UC_PROT_EXEC); u.mem_protect(STUB,0x100000,UC_PROT_READ|UC_PROT_EXEC); u.mem_protect(IFACE,0x100000,UC_PROT_READ|UC_PROT_EXEC)
        u.hook_add(UC_HOOK_MEM_WRITE_PROT|UC_HOOK_MEM_FETCH_PROT,s.prot)
        s.clean=u.context_save()
    def patch(s,on,l):
        # jump to a stub in place of the function, or the function again
        for a,i in l:
            s.u.mem_write(a,b'\xe9'+struct.pack('<i',UNIT+i*16-a-5) if on else bytes(s.im.mem[a-s.im.base:a-s.im.base+5]))
            s.u.ctl_remove_cache(a,a+16)
    def unit(s,u,a,n,ud):
        if a&15: return
        w=s.w; ra,g,pa,pb,sy=w.units[(a-UNIT)>>4]; esp=u.reg_read(UC_X86_REG_ESP); site=s.d(esp); nm='%x'%ra
        s.cnt[nm]+=1; R=rnd(s.seed,nm,s.cnt[nm]); L=[]; p=esp+4
        if g.this: L.append(s.norm(u.reg_read(UC_X86_REG_ECX)))
        buf=None
        if g.ret.startswith('S'): buf=s.d(p); p+=4
        for t in g.args:
            v=s.d(p); p+=4
            if t=='N': L.append(struct.unpack('<d',s.r(p-4,8))[0]); p+=4; continue
            if t.startswith('V?$_CVector'): L.append(struct.unpack('<3f',s.r(p-4,12))); p+=8; continue
            if t=='M': L.append(struct.unpack('<f',struct.pack('<I',v))[0]); continue
            if t[0] in'VU': L.append(s.norm(v)); continue
            if t in('_N','D','E'): v&=255
            if t in('F','G'): v&=65535
            q=s.norm(v); L.append(q)
            if q=='STK':
                if 'DamageInfo' in t: L.append(tuple(s.norm(x) for x in struct.unpack('<10I',s.r(v,40)))); continue
                c=s.r(v,12)
                if 'Vector' in t:
                    if c[:4]==b'\xcc'*4: s.wr(v,struct.pack('<3f',*[round(R.uniform(-60,60),2) for _ in range(3)]))
                    else: L.append(struct.unpack('<3f',c))
                elif c[:4]==b'\xcc'*4 and t in('PM','PH','PI','PK','PPVDObject'): s.wr(v,struct.pack('<f',R.uniform(0,20)) if t=='PM' else struct.pack('<I',w.ptr(R) if 'P' in t[1:] else R.randrange(4)))
        s.log.append((site,sy,tuple(L)))
        t=g.ret
        if buf is not None: s.wr(buf,struct.pack('<4f',*[round(R.uniform(-1,1),2) for _ in range(4)])); res=buf
        elif t=='X': res=0xdead0000
        elif t in('_N',): res=R.randrange(2)
        elif t in('PD','PE'): res=STRS+0x100*R.randrange(len(STRINGS))
        elif t=='M': res=struct.unpack('<I',typed(w,R,'f',[]))[0]
        elif t[0]=='P': res=R.choice([0]+[w.classptr(t[2:],R)]*5)
        else: res=R.choice([0,1,1,2,3]+(w.hint[1] if w.hint else []))
        u.mem_write(RESULT,struct.pack('<I',res))
    def setg(s,a,v): s.u.mem_write(a,struct.pack('<I',v))
    def r(s,a,n):
        try: return bytes(s.u.mem_read(a,n))
        except UcError: s.map(a); s.map(a+n-1); return bytes(s.u.mem_read(a,n))
    def d(s,a): return struct.unpack('<I',s.r(a,4))[0]
    def map(s,a):
        p=a&~0xfff
        if p in s.lazy: return
        try: s.u.mem_map(p,0x1000,UC_PROT_READ|UC_PROT_WRITE)
        except UcError: return
        s.lazy.add(p); s.u.mem_write(p,s.w.page(p,s.seed,s))
    def unmapped(s,u,acc,a,n,v,ud):
        if acc==UC_MEM_FETCH_UNMAPPED: s.reason='wild'; return False
        s.map(a); s.map(a+n-1); return True
    def prot(s,u,acc,a,n,v,ud): s.reason='wild'; return False
    def wild(s,u,a,n,ud): s.reason='wild'; u.emu_stop()
    def cstr(s,a,n=200): return s.r(a,n).split(b'\0')[0]
    def norm(s,v):
        """A value that does not depend on the image."""
        if STACK<=v<STACK+STKSZ: return 'STK'
        if HEAP<=v<s.w.hbase: return 'HEAP'
        im=s.im
        if im.has(v) and v>=im.text[0]:
            if s.which=='B':
                v2=s.w.m.get(v) or (0 if im.text[1]<=v else s.w.near(v))    # a guessed address of data is not evidence
            else: v2=v
            if im.text[1]>v: return 'F%x'%v2 if v2 else 'F?'
            t=s.cstr(v)
            if im.data[0]<=v and len(t)>0 and all(31<c<127 or c in(9,10,13) for c in t) and len(t)>1: return 'S'+t.decode('latin1')
            return 'G%x'%v2 if v2 else 'G?'
        return v
    def stub(s,u,a,n,ud):
        if a not in s.stubs: return
        kind,idx,sig,pops=s.stubs[a]; nm,ret,args,virt=sig; esp=u.reg_read(UC_X86_REG_ESP); site=s.d(esp)
        s.cnt[nm]+=1; R=rnd(s.seed,nm,s.cnt[nm])
        if kind=='crt':
            res=0
            if nm=='_rand': res=R.randrange(32768); s.log.append((site,nm,()))
            elif nm.startswith('??2'):
                z=s.d(esp+4); res=s.heap; s.heap=(s.heap+min(z,0x100000)+0x100f)&~0xff; s.log.append((site,'new',(z,)))
            elif nm.startswith('??3'): s.log.append((site,'delete',(s.norm(s.d(esp+4)),)))
            u.mem_write(RESULT,struct.pack('<I',res)); return
        out=re.match(r'(Get|Read|Find|Intersect|Cast|Is|Interpolate|Setup|Align|Euler|RotateAround|Create|Parse|Test)',nm) is not None and nm not in('CreateObject','CreateObjectProps','CreateString','IntersectBox'); L=[]
        p=esp+4+(4 if virt=='self' else 0)
        for ti,t in enumerate(args):
            if t.startswith('...'): break
            v=s.d(p); p+=4
            if re.search(r'\b(float|DFLOAT)\b(?!\s*[*&])',t): L.append(struct.unpack('<f',struct.pack('<I',v))[0]); continue
            if re.search(r'char\s*\*(?!\s*\*)',t) and not(out and ti+1<len(args) and re.match(r'(int|DDWORD) ',args[ti+1]) or out and re.search('Ret|argB|pData',t)): L.append('S'+s.cstr(v).decode('latin1') if v else 0); continue
            if re.match(r'char\s*\*(?!\s*\*)',t): s.wr(v,b'Text\0'); L.append('STK'); continue
            m=re.match(r'(?:const )?(?:struct )?(\w+)\s*(\*+|&|\*\s*&)',t)
            if m and v and m[1] not in('HOBJECT','void','LMessage') or (m and v and m[1]=='HOBJECT' and out):
                ty=m[1]; ln={'DVector':12,'DRotation':16,'IntersectQuery':0x20,'float':4,'DFLOAT':4}.get(ty)
                if out and ty not in('IntersectQuery','DRotation') or out and ty=='DRotation' and nm.startswith(('Get','Read')):
                    L.append(s.norm(v) if not isinstance(s.norm(v),str) else 'STK')
                    if ty in('DVector','DRotation','float','DFLOAT'): s.wr(v,struct.pack('<%df'%((ln)//4),*[round(R.uniform(-60,60),2) for _ in range(ln//4)]))
                    elif ty=='IntersectInfo': s.wr(v,struct.pack('<7f',*[round(R.uniform(-60,60),2) for _ in range(7)])+struct.pack('<4I',*[R.choice([0,s.w.ptr(R)]) for _ in range(4)]))
                    elif ty in('HOBJECT','HATTACHMENT','HCLASS','LMessage'): s.wr(v,struct.pack('<I',s.w.msg if ty=='LMessage' else R.choice([0]+[s.w.ptr(R)]*3)))
                    elif ty in('DDWORD','DBOOL','int','long','DBYTE','D_WORD'): s.wr(v,struct.pack('<I',R.choice([0,1,1,2,3,5,R.randrange(64)]))[:{'DBYTE':1,'D_WORD':2}.get(ty,4)])
                    elif ty=='GenericProp': s.wr(v,struct.pack('<I',R.choice([0,1,0x40000000]))*8)
                elif ln:
                    f=struct.unpack('<%df'%(ln//4),s.r(v,ln)) if ty!='IntersectQuery' else struct.unpack('<6fI',s.r(v,28)); L.append(tuple(f))
                else: L.append(s.norm(v) if not isinstance(s.norm(v),str) else 'STK')
                continue
            if t.startswith(('DBYTE','DBOOL')) : v&=255
            elif t.startswith('D_WORD'): v&=65535
            L.append(s.norm(v))
        s.log.append((site,nm,tuple(L)))
        if re.search(r'float|DFLOAT',ret): res=struct.unpack('<I',struct.pack('<f',(100.0+s.cnt[nm]*.25) if nm=='GetTime' else 0.05 if 'FrameTime' in nm else self_uniform(R,s,args,esp,nm)))[0]
        elif re.search(r'char\s*\*',ret): res=STRS+0x100*R.randrange(len(STRINGS))
        elif 'DRESULT' in ret: res=R.choice([0]*5+[1])
        elif 'DBOOL' in ret: res=R.randrange(2)
        elif ret in('int','DDWORD','DBYTE','D_WORD','short'): res=R.choice([0,1,1,2,3,4,8,R.randrange(1<<16)]+(s.w.hint[1] if s.w.hint else []))
        elif ret=='void': res=0xdead0000
        else: res=R.choice([0]+[s.w.ptr(R)]*(12 if s.w.hint else 3))
        if nm=='StartHMessageWrite': res=POOL+0x770000
        if kind=='import': res=R.choice([0,1,5])
        if kind=='LMessage' and nm.startswith('Read'): res=0
        u.mem_write(RESULT,struct.pack('<I',res))
    def wr(s,a,b):
        s.r(a,len(b))
        try: s.u.mem_write(a,b)
        except UcError: pass
    def call(s,a,ecx,args,limit=LIMIT):
        # wild code can change the segments and other state
        u=s.u; esp=STACK+STKSZ-0x4000; s.reason=''; u.context_restore(s.clean)
        u.mem_write(STACK+STKSZ-0x14000,b'\xcc'*0x14000)
        u.mem_write(esp,struct.pack('<I',RET)+b''.join(struct.pack('<I',x&M32) for x in args)); u.reg_write(UC_X86_REG_ESP,esp)
        for r in(UC_X86_REG_EAX,UC_X86_REG_EDX,UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP): u.reg_write(r,0xcccccccc)
        u.reg_write(UC_X86_REG_ECX,ecx); u.reg_write(UC_X86_REG_FPCW,0x27f); u.reg_write(UC_X86_REG_FPSW,0); u.reg_write(UC_X86_REG_FPTAG,0xffff)
        u.reg_write(UC_X86_REG_EFLAGS,0x202)
        try: u.emu_start(a,RET,count=limit)
        except UcError as e: s.reason=s.reason or 'err %s'%e
        pc=u.reg_read(UC_X86_REG_EIP)
        if pc!=RET and not s.reason: s.reason='limit'
        s.pc=pc
        return s.reason
    def reset(s,seed):
        u=s.u
        for p in s.lazy: u.mem_unmap(p,0x1000)
        s.lazy=set(); s.seed=seed; s.log=[]; s.cnt.clear(); s.heap=HEAP
        u.mem_write(s.im.data[0],s.pristine); u.mem_write(0,b'\0'*0x1000)
    def st0(s):
        # store ST0 through a small piece of code
        u=s.u; u.mem_write(RET&~0xfff,b'\xdd\x1d'+struct.pack('<I',RESULT+16)+b'\x90')
        try: u.emu_start(RET&~0xfff,(RET&~0xfff)+6)
        except UcError: return 0.0
        return struct.unpack('<d',u.mem_read(RESULT+16,8))[0]
def self_uniform(R,s,args,esp,nm):
    if nm=='Random' and len(args)==2:
        a,b=struct.unpack('<2f',s.r(esp+4,8))
        if abs(a)<1e6 and abs(b)<1e6: return a+(b-a)*R.random()
    return round(R.uniform(0,50),2)

class World:
    def __init__(s,kind):
        s.hint=None; s.kind=kind; s.K,s.A,s.B,s.sym,s.names,s.m,s.rn,s.F=load(kind); H='src/AppHeaders/'
        # the guard bits of local statics: their use depends on the compiler
        def guards(im):
            t=bytes(im.mem[im.text[0]-im.base:im.text[1]-im.base]); o=set()
            for m in re.finditer(rb'(?:\xa0|\x8a[\x05\x0d\x15\x1d])(....)(?=.{0,14}?[\x84\xa8\xf6])',t,re.S):
                a=struct.unpack('<I',m[1])[0]
                if im.data[0]<=a<im.data[1] and re.search(rb'(?:\xa2|\x88[\x05\x0d\x15\x1d])'+re.escape(m[1]),t[m.end():m.end()+48],re.S): o.add(a)
            return o
        s.ga,s.gb=guards(s.A),guards(s.B); s.gs=(s.ga|{a+4 for a in s.ga},s.gb|{b+4 for b in s.gb})
        s.keys=sorted(s.m); s.bnames=sorted(a for a in s.names if s.B.text[0]<=a<s.B.text[1]); s.anames=sorted({f[0] for f in s.F}|set(s.rn))
        _,cb,n=iface(H+'CSBase.h','CSBase',0,0); fp,vt,_=iface(H+s.K['engine'][0],s.K['engine'][1],4,n); vt.update(cb)
        I={s.K['engine'][1]:(fp,vt),'PhysicsLT':({},iface(H+'physics_lt.h','PhysicsLT',0,0)[1]),'CommonLT':({},iface(H+'common_de.h','CommonLT',0,0)[1]),'LMessage':({},iface(H+'lmessage.h','LMessage',0,0)[1])}
        s.stubs={};s.ifmem={};s.ifaddr={}; k=STUB
        for i,(n,(fp,vt)) in enumerate(I.items()):
            o=IFACE+i*0x10000; v=o+0x8000; s.ifaddr[n]=o; s.ifmem[o]=v
            for tab,base,pop in((fp,o,0),(vt,v,1)):
                for off in range(0 if pop else 4,0x800,4):
                    sig=tab.get(off)
                    if not sig:
                        if tab is fp and not fp: continue
                        sig=('%s_%x'%(n,off),'int',[],pop)
                    var=any(a.startswith('...') for a in sig[2]); pops=0 if not pop or var else 4*sum(3 if re.match(r'(DVector|DRotation)\b(?!\s*[*&])',a) else 1 for a in sig[2])
                    s.stubs[k]=(n,off,sig[:3]+('self' if var and pop else pop,),pops); s.ifmem[base+off]=k; k+=16
        s.msg=s.ifaddr['LMessage']
        s.vt={}
        im={}
        for b,a in s.m.items(): im.setdefault(b,a)
        for n,b in s.sym.items():
            q=re.match(r'\?\?_7(\w+)@@6B@$',n)
            if q and b in s.m and s.A.has(s.m[b]): s.vt[q[1]]=(s.m[b],b)
        s.pool=[p for p in s.K['pool'] if p in s.vt]; s.tab={}
        s.hbase=HEAP; s.sa=Side(s.A,s,'A'); s.sb=Side(s.B,s,'B')
        s.init()
    def winargs(s,n): return {'GetTickCount':0,'LoadStringA':4,'GetLastError':0,'SetLastError':1,'CloseHandle':1,'CreateFileA':7,'ReadFile':5,'WriteFile':5,'DeleteFileA':1,'FindFirstFileA':2,'FindNextFileA':2,'FindClose':1,'InterlockedIncrement':1,'InterlockedDecrement':1,'EnterCriticalSection':1,'LeaveCriticalSection':1,'timeGetTime':0,'GetCurrentThreadId':0,'TlsGetValue':1,'Sleep':1,'QueryPerformanceCounter':1,'GetAsyncKeyState':1,'SetCurrentDirectoryA':1,'GetCurrentDirectoryA':2}.get(n,0)
    def near(s,v):
        i=bisect.bisect(s.keys,v)-1
        if i>=0 and v-s.keys[i]<0x200: return s.m[s.keys[i]]+v-s.keys[i]
        return 0
    def ptr(s,R): return POOL+0x10000*R.randrange(24)
    def init(s):
        ta=[(s.A.data[0]+4)]; ia=[]; a=s.A.data[0]+4
        while s.A.text[0]<=s.A.d(a)<s.A.text[1]: ia.append(s.A.d(a)); a+=4
        ib=[s.B.d(x) for x in range(s.sym['___xc_a']+4,s.sym['___xc_z'],4) if s.B.d(x)]
        for sd,l in((s.sa,ia),(s.sb,ib)):
            sd.pristine=bytes(sd.u.mem_read(sd.im.data[0],s.dl(sd))); bad=0
            for f in l:
                if s.B is sd.im and 'LIBCMT' in s.names.get(f,''): continue
                bad+=bool(sd.call(f,0,[],400000))
            sd.bad=(bad,len(l)); sd.pristine=bytes(sd.u.mem_read(sd.im.data[0],s.dl(sd)))
            sd.heapkeep={p:bytes(sd.u.mem_read(p,0x1000)) for p in sd.lazy if HEAP<=p<HEAP+0x8000000}
        s.hbase=(max(s.sa.heap,s.sb.heap)+0xffff)&~0xffff
        # zero globals that identical functions use as a dword, for extra input
        g=[]
        for b,a in s.m.items():
            if re.search(r'\?1\?\?|\?\?_B|\?\$S',s.names.get(b,'')) or b not in s.names or a in s.gs[0] or b in s.gs[1]: continue
            if s.A.data[0]<=a<s.A.data[1] and s.B.data[0]<=b<s.B.data[1] and not s.dd(s.sa,a) and not s.dd(s.sb,b): g.append((a,b))
        s.zero=sorted(g)
        # the units: the functions with a pair that a call can reach
        s.units=[]; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
        def pops(im,a,n):
            r={int(i.op_str or '0',0) for i in md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a) if i.mnemonic=='ret'}
            return r.pop() if len(r)==1 else None
        seen=set(s.sa.special)|set(s.sb.special); bn=s.bnames
        for a,b,n,st,sy in s.F:
            g=Mangled(sy.split(':',1)[1])
            if st=='small' or n<=48 or g.args is None or a in seen or b in seen or not s.A.text[0]<=a<s.A.text[1]: continue
            j=bisect.bisect(bn,b); x,y=pops(s.A,a,n),pops(s.B,b,(bn[j] if j<len(bn) else b+n)-b)
            if x is None or x!=y: continue
            seen|={a,b}; s.units.append((a,g,b,x,sy.split(':',1)[1]))
        s.uid={u[0]:i for i,u in enumerate(s.units)}
        s.ua,s.ub=Side(s.A,s,'A'),Side(s.B,s,'B')
        for sd,o in((s.ua,s.sa),(s.ub,s.sb)):
            sd.pristine,sd.heapkeep,sd.bad=o.pristine,o.heapkeep,o.bad; sd.u.mem_map(UNIT,0x100000)
            for i,(a,g,b,x,_) in enumerate(s.units): sd.u.mem_write(UNIT+i*16,(b'\xd9\x05' if g.ret=='M' else b'\xa1')+struct.pack('<I',RESULT)+b'\xc2'+struct.pack('<H',x))
            sd.u.mem_protect(UNIT,0x100000,UC_PROT_READ|UC_PROT_EXEC); sd.u.hook_add(UC_HOOK_CODE,sd.unit,begin=UNIT,end=UNIT+0xfffff)
            sd.patch(True,[(u[0] if sd is s.ua else u[2],i) for i,u in enumerate(s.units)]); sd.clean=sd.u.context_save()
        s.both=((s.sa,s.sb),(s.ua,s.ub)); s.real=[]
    def classptr(s,c,R):
        l=[i for i in range(24) if s.pool and s.pool[i%len(s.pool)]==c]
        return POOL+0x10000*R.choice(l) if l else s.ptr(R)+(0 if c in('DObject','CBaseClass') or c in s.vt else 0x8000)
    def direct(s,im,a,n):
        c=collections.Counter()
        for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(bytes(im.mem[a-im.base:a-im.base+n]),a):
            if i.mnemonic=='call' and i.op_str.startswith('0x'): c[int(i.op_str,16)]+=1
        return c
    def isolate(s,f):
        # this function is real, and each function that only one side calls, or not as often
        a,b,n=f[:3]; bn=s.bnames; j=bisect.bisect(bn,b); x=s.direct(s.A,a,n); y=collections.Counter()
        for t,k in s.direct(s.B,b,(bn[j] if j<len(bn) else b+n)-b).items(): y[s.m.get(t,-t)]+=k
        for sd,k in((s.ua,0),(s.ub,2)):
            sd.patch(True,[(s.units[i][k],i) for i in s.real])
        s.real=sorted({s.uid[t] for t in set(x)|set(y)|{a} if t in s.uid and (x[t]!=y[t] or t==a)})
        for sd,k in((s.ua,0),(s.ub,2)): sd.patch(False,[(s.units[i][k],i) for i in s.real])
    def dl(s,sd): return sd.im.base+len(sd.im.mem)-sd.im.data[0]
    def dd(s,sd,a): o=a-sd.im.data[0]; return struct.unpack_from('<I',sd.pristine,o)[0]
    def table(s,seed):
        if seed not in s.tab:
            R=rnd('tab',seed); t=[]; f=[]
            z=[.35,.5,.2][seed%3]
            for i in range(8192):
                x=R.random()
                if x<z: v=0
                elif x<z+.12: v=0x01010101
                elif x<z+.24: v=R.randrange(1,17)
                elif x<z+.42: v=struct.unpack('<I',struct.pack('<f',round(R.choice([1,10,100,400])*R.uniform(-1,1),2)))[0]
                elif x<z+.46: v=R.getrandbits(32)
                else: v=s.ptr(R)
                t.append(v); f.append(struct.unpack('<I',struct.pack('<f',round(R.choice([1,10,200])*R.uniform(-1,1),2)))[0])
            s.tab={seed:(struct.pack('<8192I',*t),struct.pack('<8192I',*f))}
        return s.tab[seed]
    def page(s,p,seed,sd):
        if p in getattr(sd,'heapkeep',{}): return sd.heapkeep[p]
        if HEAP<=p<HEAP+0x8000000: return b'\xcd'*0x1000
        if STRS<=p<STRS+0x1000: return b''.join(x.encode().ljust(256,b'\0') for x in STRINGS).ljust(4096,b'\0')
        t,f=s.table(seed); o=(rnd('pg',p,seed).randrange(0,7168))*4; b=bytearray((f if SCR<=p<SCR+0x10000 else t)[o:o+0x1000])
        if POOL<=p<POOL+0x1000000 and p&0xffff==0 and s.pool:
            b[0:4]=struct.pack('<I',s.vt[s.pool[(p>>16)%len(s.pool)]][sd.which=='B'])
        if p==THIS and s.cls in s.vt: b[0:4]=struct.pack('<I',s.vt[s.cls][sd.which=='B'])
        o=p-THIS if THIS<=p<THIS+0x4000 else p&0x7fff if POOL<=p<POOL+0x1000000 and p&0x7fff<0x4000 else None
        if s.hint and o is not None:
            for d,(k,v) in s.hint[0].items():
                if o<=d<o+0xffd:
                    R=rnd('ty',p,seed,d)
                    if (d or p&0x8000) and R.random()<.9: q=typed(s,R,k,v); b[d-o:d-o+len(q)]=q
        return bytes(b)
    def arg(s,t,R):
        if t=='M': return [struct.unpack('<I',struct.pack('<f',R.choice([0.0,1.0,.5,round(R.uniform(-200,200),2),round(R.uniform(0,5),2)])))[0]]
        if t=='N': return list(struct.unpack('<2I',struct.pack('<d',R.uniform(-9,9))))
        if t=='_N': return [R.randrange(2)]
        if t in('PD','PE'): return [R.choice([0]+[STRS+0x100*i for i in range(len(STRINGS))])]
        if t=='PVLMessage': return [s.msg]
        if t.startswith('V?$_CVector') : return [s.arg('M',R)[0] for _ in range(3)]
        if t.startswith('P'):
            c=t[2:]
            if c in s.vt or c in('HOBJ_t','CBaseClass','HCLASSX'):
                l=[i for i in range(24) if s.pool and s.pool[i%len(s.pool)]==c] or range(24); return [R.choice([0]+[POOL+0x10000*R.choice(list(l))]*5)]
            if t=='P6': return [0]
            if t[1:] in('M',) or 'Vector' in t or 'Rotation' in t: return [SCR+0x100*R.randrange(16)]
            return [R.choice([0]+[s.ptr(R)+(0x8000 if s.hint else 0x400)]*6)]
        return [R.choice([0,1,1,2,3,4,5,7,R.randrange(64),R.randrange(1<<16)]+(s.hint[1] if s.hint else []))]
    def run(s,f,seed,seen=None):
        a,b,n,st,sy=f; s.hint=s.hints(f) if seed>=PLAIN else None; g=Mangled(sy.split(':',1)[1]); s.cls=g.cls
        R=rnd(seed,sy); args=[]
        if g.args is None: args=[s.ptr(R) for _ in range(8)]
        else:
            if g.ret.startswith('S'): args.append(SCR+0x8000)
            for t in g.args: args+=s.arg(t,R)
        gl=[]
        if seed%3:
            for i,(x,y) in enumerate(s.zero):
                if R.random()<.5: gl.append((x,y,struct.unpack('<I',s.table(seed)[0][4*(i%8192):][:4])[0]))
        s.sa,s.sb=s.both[seed>=PLAIN and seed%2]
        for sd,ad in((s.sa,a),(s.sb,b)):
            sd.reset(seed); sd.heap=s.hbase
            for x,y,v in gl: sd.setg(x if sd is s.sa else y,v)
            for q,(i,ad2) in s.K['g'].items(): sd.setg(ad2 if sd is s.sa else s.sym[q],s.ifaddr[i])
            sd.before=bytes(sd.u.mem_read(sd.im.data[0],s.dl(sd)))
        cov=set(); h=s.sa.u.hook_add(UC_HOOK_BLOCK,lambda u,x,z,d:cov.update(range(x,x+z)),begin=a,end=a+n-1)
        ra=s.sa.call(a,THIS if g.this else 0xcccccccc,args); s.sa.u.hook_del(h)
        if seen is not None and cov<=seen: return None,cov,ra    # nothing new: ours need not run
        rb=s.sb.call(b,THIS if g.this else 0xcccccccc,args)
        return s.compare(g,ra,rb),cov,ra
    def hints(s,f):
        if getattr(s,'hf',None)!=f[0]:
            md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; s.hf=f[0]; s.isolate(f); s.hv=fields(s.A,md,f[0],f[2])
        return s.hv
    def same(s,x,y):
        if x==y or 0xcccccccc in(x,y): return True
        if isinstance(x,tuple) and isinstance(y,tuple): return len(x)==len(y) and all(s.same(p,q) for p,q in zip(x,y))
        if isinstance(x,float) and isinstance(y,float):
            if x!=x or y!=y or abs(x)>1e7 or abs(y)>1e7 or (x and abs(x)<1e-20) or (y and abs(y)<1e-20): return True
            return abs(x-y)<=2e-3*max(1,abs(x),abs(y))
        if isinstance(x,str) and isinstance(y,str) and x[:1]=='G'==y[:1] and s.rv(x) and s.rv(y): return True
        if isinstance(x,str) and isinstance(y,str): return '?' in(x[-1:],y[-1:]) and x[:1]==y[:1] or x=='S'+'' or False
        if isinstance(x,int) and isinstance(y,int):
            if 0xcdcdcdcd in(x,y): return True
            if x&255==y&255==0xe9 and x>255: return True    # the code of a patch, read as data
            if all(all(31<c<127 for c in struct.pack('<I',v).rstrip(b'\0')) and v>0xffff for v in(x,y)): return True    # text, read as a pointer
            p,q=struct.unpack('<2f',struct.pack('<2I',x,y))
            if 1e-6<abs(p)<1e7 or 1e-6<abs(q)<1e7: return s.same(p,q) and abs(p)<1e7 and abs(q)<1e7 and p==p and q==q
        return False
    def rv(s,x):    # a vtable: many are equal, thus the map can give another one
        try: a=int(x[1:],16)
        except ValueError: return False
        r=s.A.sec['.rdata']; return r[0]<=a<r[1] and s.A.text[0]<=s.A.d(a&~3)<s.A.text[1]
    def fn(s,side,a):
        l=s.anames if side=='A' else s.bnames; i=bisect.bisect(l,a)-1; return ((s.rn if side=='A' else s.names).get(l[i],'?') if i>=0 else '?')[:60]
    def compare(s,g,ra,rb):
        A,B=s.sa,s.sb; la,lb=A.log,B.log; full=not ra and not rb
        for i,(x,y) in enumerate(zip(la,lb)):
            if x[1]!=y[1] or not s.same(x[2],y[2]):
                return 'call','%s in %s | %s in %s'%(x[1]+repr(x[2])[:150],s.fn('A',x[0]),y[1]+repr(y[2])[:150],s.fn('B',y[0])),i
        if bool(ra)!=bool(rb): return 'end','retail %s at %s | ours %s at %s'%(ra or 'returns',s.fn('A',A.pc),rb or 'returns',s.fn('B',B.pc)),len(la)
        if not full: return None
        if len(la)!=len(lb):
            x=(la if len(la)>len(lb) else lb)[min(len(la),len(lb))]; return 'count','only %s: %s in %s'%('retail' if len(la)>len(lb) else 'ours',x[1]+repr(x[2])[:150],s.fn('A' if len(la)>len(lb) else 'B',x[0])),i if la and lb else 0
        t=g.ret
        if t!='X' and g.args is not None and not t.startswith('S'):
            if t in('M','N'): x,y=A.st0(),B.st0()
            else:
                k={'_N':255,'D':255,'E':255,'F':65535,'G':65535}.get(t,M32); x=A.u.reg_read(UC_X86_REG_EAX)&k; y=B.u.reg_read(UC_X86_REG_EAX)&k
                x,y=A.norm(x),B.norm(y)
            if not s.same(x,y): return 'result','%r | %r'%(x,y),0
        o=[]
        for p in sorted(A.lazy|B.lazy):
            if p<0x1000 or HEAP<=p<s.hbase or 0xccccc000<=p<0xccccd000: continue
            x,y=A.r(p,0x1000),B.r(p,0x1000)
            if x==y: continue
            X,Y=struct.unpack('<1024I',x),struct.unpack('<1024I',y)
            for i in range(1024):
                if X[i]!=Y[i] and not s.same(A.norm(X[i]),B.norm(Y[i])) and not (p+4*i)in(POOL,):
                    if p&0xffff==0 and i==0 and POOL<=p<SCR: 
                        if p!=THIS: continue
                    if A.norm(X[i])=='STK'==B.norm(Y[i]): continue
                    o.append('%s: %s | %s'%('this+0x%x'%(p-THIS+4*i) if THIS<=p<THIS+0x10000 else '%x'%(p+4*i),show(A.norm(X[i])),show(B.norm(Y[i]))))
        if o and o[0].startswith('this+0x0: G') and '| G' in o[0]: return 'pair','; '.join(o[:3]),0
        if o: return 'memory','; '.join(o[:6])+(' +%d'%(len(o)-6) if len(o)>6 else ''),0
        ca,cb={},{}
        for sd,c in((A,ca),(B,cb)):
            now=bytes(sd.u.mem_read(sd.im.data[0],s.dl(sd)))
            if now!=sd.before:
                for i in range(0,len(now),0x400):
                    if now[i:i+0x400]!=sd.before[i:i+0x400]:
                        for j in range(i,i+0x400,4):
                            if now[j:j+4]!=sd.before[j:j+4]:
                                q=sd.im.data[0]+j
                                if s.gs[sd is B]&{q,q+1,q+2,q+3} or sd is B and 'hClass@' in s.names.get(q,''): continue
                                v=sd.norm(struct.unpack_from('<I',now,j)[0]); c[q if sd is A else s.m.get(q) or s.near(q) or -q]=v
        o=[('%x' if q>0 else 'ours %x')%abs(q)+': %s | %s'%(show(ca.get(q,'-')),show(cb.get(q,'-'))) for q in sorted(set(ca)|set(cb)) if not s.same(ca.get(q,'-'),cb.get(q,'-'))]
        if o:
            # the pair of two globals can be wrong: then the values agree
            va=[v for q,v in ca.items() if not s.same(v,cb.get(q,'-'))]; vb=[v for q,v in cb.items() if not s.same(v,ca.get(q,'-'))]
            for v in list(va):
                w=next((w for w in vb if s.same(v,w) or isinstance(v,int) and isinstance(w,int) and strip(v)==strip(w)),None)
                if w is not None: va.remove(v); vb.remove(w)
            if va or vb: return 'globals','; '.join(o[:6]),0
        return None
def strip(v):
    while v and not v&255: v>>=8
    return v
def show(v):
    if isinstance(v,int):
        f=struct.unpack('<f',struct.pack('<I',v))[0]; return '%#x'%v+('{%.4g}'%f if 1e-6<abs(f)<1e8 else '')
    return str(v)

W=None
def start(kind):
    global W; W=World(kind)
def one(a):
    f,n=a; bad=[];cov=set();ends=collections.Counter()
    for seed in range(n):
        if seed>=PLAIN and len(cov)>=.985*f[2]: break
        try: d,c,e=W.run(f,seed,cov if seed>=PLAIN+4 else None)
        except Exception as x:
            import traceback; d,c,e=('tool',traceback.format_exc()[-300:],0),set(),''
        cov|=c; ends[e or 'ok']+=1
        if d: bad.append((seed,)+d)
    return f,bad,100*len(cov)//max(1,f[2]),dict(ends)
def main():
    a=sys.argv[1:]; n=40; v='-v' in a
    if v: a.remove('-v')
    if '-n' in a: i=a.index('-n'); n=int(a[i+1]); del a[i:i+2]
    st='near'
    if '-i' in a: a.remove('-i'); st='identical'
    if not a: sys.exit(__doc__)
    kind=a[0]; rx=re.compile(a[1] if len(a)>1 else '.')
    K,A,B,sym,names,m,rn,F=load(kind)
    T=[f for f in F if f[3]==st and rx.search(f[4])]
    if st=='identical' and len(a)<2: T=T[::8]
    out=open('out/emudiff-%s%s.txt'%(kind,'-i' if st=='identical' else ''),'w'); c=collections.Counter()
    with multiprocessing.Pool(min(8,len(T) or 1),start,(kind,)) as p:
        for f,bad,cov,ends in p.imap(one,[(f,n) for f in T],chunksize=2):
            c['bad' if bad else 'ok']+=1
            if bad or v:
                k=collections.Counter(b[1] for b in bad)
                t='=== %x %s size %d cover %d%% %s bad %d/%d %s\n'%(f[0],f[4],f[2],cov,ends,len(bad),n,dict(k)); s_=set()
                for b in sorted(bad,key=lambda b:b[3]):
                    q=re.sub(r'-?\d+\.\d+|0x[0-9a-f]+','#',b[2])
                    if q in s_: continue
                    s_.add(q); t+='   seed %d %s: %s\n'%(b[0],b[1],b[2])
                    if len(s_)>=(12 if v else 4): break
                out.write(t); v and print(t,end='')
    print(kind,st,len(T),dict(c))
if __name__=='__main__': main()
