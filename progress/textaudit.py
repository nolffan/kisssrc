"""textaudit.py -- the texts and the float constants of each pair of functions.

    PYTHONPATH=out/pylib python3 progress/textaudit.py BINARY [-f]

BINARY is a name in out/reference/ (client.exe, server.dll, d3d.ren,
cshell.dll, object.lto, ...). The score does not compare the text that an
address operand points to. Thus an "identical" function can print a different
text. This tool reads out/progress/pairs.csv (`make progress` writes it) and
compares the texts that the two functions use. A line shows the texts that
only one of them has. With -f it also shows the float constants.
"""
import bisect,collections,csv,glob,os,re,struct,sys
import capstone
from emudiff import Image
if len(sys.argv)<2: sys.exit(__doc__)
T=sys.argv[1]; FL='-f' in sys.argv
built=[p for p in glob.glob('src/*/Release/'+T)+glob.glob('src/*/*/Release/'+T)][0]
A=Image('out/reference/'+T); B=Image(built)
sym={};obj={}
for l in open(os.path.splitext(built)[0]+'.map',errors='replace'):
    m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
    if m: a=int(m[2],16); sym.setdefault(m[1],a); obj[(m[3].split()[-1],m[1])]=a
starts=sorted(set(sym.values())|set(obj.values()))
P=[r for r in csv.DictReader(open('out/progress/pairs.csv')) if r['target']==T and ':' in r['symbol']]
kind={'client.exe':'client','server.dll':'server','d3d.ren':'d3d','cshell.dll':'cshell','object.lto':'object'}.get(T,os.path.splitext(T)[0])
size={int(r[0],16):int(r[1]) for r in list(csv.reader(open('out/reference/%s-functions.csv'%kind)))[1:] if len(r)>1}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
X=capstone.x86
def text(im,v):
    if not im.has(v) or v-im.base>=len(im.mem): return None
    s=(bytes(im.mem[v-im.base:v-im.base+400])+b'\0').split(b'\0')[0]
    if len(s)<2 or any(c>126 or (c<32 and c not in(9,10,13)) for c in s): return None
    return s.decode('latin1')
def used(im,a,n):
    t=collections.Counter(); f=collections.Counter()
    for i in md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a):
        for o in i.operands:
            if o.type==X.X86_OP_IMM and i.mnemonic in('push','mov'):
                s=text(im,o.imm&0xffffffff)
                if s and len(s)>2: t[s]+=1
            if o.type==X.X86_OP_MEM and o.size==1:      # an expanded strcpy or strcmp
                s=text(im,o.mem.disp&0xffffffff)
                if s and len(s)>2: t[s]+=1
            if o.type==X.X86_OP_MEM and i.mnemonic[0]=='f' and not o.mem.base and not o.mem.index and i.mnemonic not in('fst','fstp','fistp'):
                v=o.mem.disp&0xffffffff
                if im.has(v) and im.ro(v): f['%.7g'%struct.unpack('<f' if o.size==4 else '<d',bytes(im.mem[v-im.base:v-im.base+o.size]))[0]]+=1
    return t,f
if not hasattr(Image,'ro'):
    def ro(s,v):
        d=s.raw; pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
        for k in range(n):
            nm,vs,va=struct.unpack_from('<8sII',d,o+40*k)
            if s.base+va<=v<s.base+va+vs: return nm.startswith(b'.rdata')
        return False
    Image.ro=ro
A.raw=open('out/reference/'+T,'rb').read(); B.raw=open(built,'rb').read()
c=0
for r in P:
    a=int(r['shipped'],16); o,n=r['symbol'].split(':',1); b=obj.get((o,n),sym.get(n))
    if b is None or a not in size: continue
    k=bisect.bisect_right(starts,b); nb=(starts[k]-b) if k<len(starts) else size[a]
    if r['status'] in('identical','small'): nb=size[a]
    ta,fa=used(A,a,size[a]); tb,fb=used(B,b,nb)
    x=set(ta)-set(tb); y=set(tb)-set(ta); L=[]
    x={s for s in x if not any(t.endswith(s) for t in tb)}; y={s for s in y if not any(t.endswith(s) for t in ta)}
    if x or y: L.append('  text  retail %s | ours %s'%(sorted(x),sorted(y)))
    if FL and (set(fa)!=set(fb)): L.append('  float retail %s | ours %s'%(sorted(set(fa)-set(fb)),sorted(set(fb)-set(fa))))
    if L: c+=1; print('0x%x %s %s'%(a,r['status'],r['symbol'][:110])); print('\n'.join(L))
print('%s: %d of %d pairs differ'%(T,c,len(P)))
