"""globalmap.py -- the globals of ours that do not agree with those of retail.

    PYTHONPATH=out/pylib python3 progress/globalmap.py client|server|d3d|cshell|object

The pairs of functions give the pairs of the globals: the same operand of the
same instruction (near functions are aligned with difflib). The tool shows:
  JOIN   one global of retail that is two or more globals of ours. If a
         function writes one of ours and a function reads the other, the
         value is lost.
  SPLIT  one global of ours that is two or more globals of retail.
  NOSET  a global of ours that the code reads but never writes, and that
         retail writes.
Reads out/progress/pairs-KIND.csv (gametry.py KIND).
"""
import bisect,collections,csv,difflib,glob,os,re,struct,sys
import capstone
from emudiff import Image
if len(sys.argv)<2: sys.exit(__doc__)
K=sys.argv[1]; T={'client':'client.exe','server':'server.dll','d3d':'d3d.ren','cshell':'cshell.dll','object':'object.lto'}[K]
built=[p for p in glob.glob('src/*/Release/'+T)+glob.glob('src/*/*/Release/'+T)][0]
A=Image('out/reference/'+T); B=Image(built)
sym={};obj={};nm={}
for l in open(os.path.splitext(built)[0]+'.map',errors='replace'):
    m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
    if m: a=int(m[2],16); sym.setdefault(m[1],a); obj[(m[3].split()[-1],m[1])]=a; nm.setdefault(a,(m[1],m[3].split()[-1]))
starts=sorted(nm)
def hdr(p):
    d=open(p,'rb').read(0x1000); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
    base=struct.unpack_from('<I',d,pe+52)[0]
    for k in range(n):
        s,vs,va,rs=struct.unpack_from('<8sIII',d,o+40*k)
        if s.startswith(b'.data'): return base+va,base+va+max(vs,rs)
da=hdr('out/reference/'+T); db=hdr(built)
size={int(r[0],16):int(r[1]) for r in list(csv.reader(open('out/reference/%s-functions.csv'%K)))[1:] if len(r)>1}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; X=capstone.x86
WR=('mov','fst','fstp','fistp','add','sub','inc','dec','or','and','xor','setne','sete','stosd','push','lea')
def dis(im,a,n,D):
    o=[]
    for i in md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a):
        g=[]
        for k,p in enumerate(i.operands):
            v=(p.imm if p.type==X.X86_OP_IMM else p.mem.disp if p.type==X.X86_OP_MEM else 0)&0xffffffff
            if D[0]<=v<D[1]:
                w=p.type==X.X86_OP_IMM or (k==0 and i.mnemonic in WR and i.mnemonic!='push') 
                g.append((v,w))
        o.append((i.mnemonic,tuple(p.type for p in i.operands),g))
    return o
pair=collections.defaultdict(collections.Counter); rw=[collections.defaultdict(set),collections.defaultdict(set)]; where=collections.defaultdict(set)
for r in csv.DictReader(open('out/progress/pairs-%s.csv'%K)):
    if r['target']!=T or ':' not in r['symbol']: continue
    a=int(r['shipped'],16); o,n=r['symbol'].split(':',1); b=obj.get((o,n),sym.get(n))
    if b is None or a not in size: continue
    k=bisect.bisect_right(starts,b); nb=size[a] if r['status'] in('identical','small') else (starts[k]-b if k<len(starts) else size[a])
    x=dis(A,a,size[a],da); y=dis(B,b,nb,db)
    for q,L in((0,x),(1,y)):
        for _,_,g in L:
            for v,w in g: rw[q][v].add('w' if w else 'r')
    if r['status'] in('identical','small'): Z=[(i,i) for i in range(min(len(x),len(y)))]
    else:
        s=difflib.SequenceMatcher(None,[(p[0],p[1],len(p[2])) for p in x],[(p[0],p[1],len(p[2])) for p in y],False)
        Z=[(m.a+i,m.b+i) for m in s.get_matching_blocks() if m.size>2 for i in range(m.size)]
    wgt=5 if r['status']=='identical' else 1
    for i,j in Z:
        for (u,_),(v,_) in zip(x[i][2],y[j][2]): pair[v][u]+=wgt; where[(v,u)].add(n[:50])
def name(v):
    k=bisect.bisect_right(starts,v)-1; s=starts[k]; return '%s%s [%s]'%(nm[s][0][:60],'+0x%x'%(v-s) if v!=s else '',nm[s][1])
back=collections.defaultdict(dict)
for v,c in pair.items():
    for u,n in c.items(): back[u][v]=n
for u in sorted(back):
    s={v:n for v,n in back[u].items() if n>=5 and pair[v].most_common(1)[0][0]==u}
    if len(s)>1: print('JOIN  0x%x: %s'%(u,' | '.join('%s x%d %s'%(name(v),n,''.join(sorted(rw[1][v]))) for v,n in s.items())))
for v in sorted(pair):
    s={u:n for u,n in pair[v].items() if n>=5}
    if len(s)>1: print('SPLIT %s: %s'%(name(v),' | '.join('0x%x x%d'%(u,n) for u,n in s.items())))
for v in sorted(pair):
    u=pair[v].most_common(1)[0][0]
    if 'w' not in rw[1][v] and 'w' in rw[0][u]: print('NOSET %s: retail 0x%x writes; %s'%(name(v),u,sorted(where[(v,u)])[:3]))
