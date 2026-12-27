"""nearclass.py -- why the near functions are different, in classes.

    python3 progress/nearclass.py [client|server|d3d|cshell|object|dedicated ...] [-o CLASS] [-t N]

Reads out/progress/pairs.csv and functions.csv (`make progress`), the retail
image and our linked image with its map. It writes out/nearclass.csv: the
binary, the address, the size, our size, the class, the number of
instructions that are different, the symbol. The classes:

    same      the instructions are the same; only addresses are different
    slots     only the places of variables on the stack are different
    regs      only registers and stack places are different
    order     the same instructions in a different sequence
    small     at most 6 instructions are different (registers aside)
    large     more

-o CLASS lists the functions of a class. -t N shows the N most frequent
differences: one cause can be in many functions.
"""
import collections,csv,difflib,multiprocessing,os,re,struct,sys
sys.path.insert(0,'out/pylib')
import capstone
IMAGES={'client':('client.exe','engine/client/Release/client'),'server':('server.dll','engine/server/Release/server'),
        'd3d':('d3d.ren','engine/d3d/Release/d3d'),'cshell':('cshell.dll','game/ClientShellDLL/Release/cshell'),
        'object':('object.lto','game/ObjectDLL/Release/object'),'dedicated':('dedicated.exe','server/Release/dedicated')}
class Image:
    def __init__(self,path):
        self.b=b=open(path,'rb').read(); pe,=struct.unpack_from('<I',b,60); n,=struct.unpack_from('<H',b,pe+6)
        o,=struct.unpack_from('<H',b,pe+20); self.base,=struct.unpack_from('<I',b,pe+52)
        self.s=[struct.unpack_from('<IIII',b,pe+24+o+40*i+8) for i in range(n)]
        self.lo=self.base; self.hi=self.base+max(v+max(a,c) for a,v,c,d in self.s)
    def read(self,a,n):
        for vs,va,rs,rp in self.s:
            if va<=a-self.base<va+max(vs,rs): return self.b[rp+a-self.base-va:rp+a-self.base-va+n]
        return b''
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
R32=r'\b(e?[abcd]x|e?[sd]i|e?bp|[abcd][lh])\b'
def listing(im,a,n):
    out=[]
    for i in MD.disasm(im.read(a,n).rstrip(b'\x90\xcc'),a):
        t=i.op_str.replace('dword ptr ','')
        if i.mnemonic[0]=='j' or i.mnemonic=='call':
            if re.match(r'0x[0-9a-f]+$',t): t='@'
        t=re.sub(r'0x[0-9a-f]+',lambda m:'#' if im.lo<=int(m[0],16)<im.hi else m[0],t)
        out.append((i.mnemonic+' '+t).strip())
    return out
def slots(l): return [re.sub(r'\[esp( \+ \w+)?\]|\[ebp - \w+\]','[S]',x) for x in l]
def regs(l): return [re.sub(R32,'R',x) for x in slots(l)]
def work(job):
    lab,a,n,b,m,sym=job; x=listing(I[lab][0],a,n); y=listing(I[lab][1],b,m)
    sx,sy=slots(x),slots(y); rx,ry=regs(x),regs(y); hunks=[]
    d=0
    if x==y: c='same'
    elif sx==sy: c='slots'
    elif rx==ry: c='regs'
    elif collections.Counter(rx)==collections.Counter(ry): c='order'
    else:
        for op,i,j,k,l in difflib.SequenceMatcher(None,rx,ry,False).get_opcodes():
            if op!='equal': d+=max(j-i,l-k); hunks.append((' ; '.join(rx[i:j]),' ; '.join(ry[k:l])))
        c='small' if d<=6 else 'large'
    return lab,a,n,m,c,d,sym,hunks
def main():
    A=[x for x in sys.argv[1:]]; opt={}
    for f in('-o','-t'):
        if f in A: i=A.index(f); opt[f]=A[i+1]; del A[i:i+2]
    global I; I={}; jobs=[]; kinds=A or list(IMAGES)
    st={(r[0],r[1]):(int(r[2]),r[3]) for r in csv.reader(open('out/progress/functions.csv')) if r[1].startswith('sub_')}
    for k in kinds:
        lab,p=IMAGES[k]; ext=lab.split('.')[1]; I[lab]=(Image('out/reference/'+lab),Image(f'src/{p}.{ext}')); M={}; P=[]
        for l in open(f'src/{p}.map',errors='replace'):
            q=re.match(r'\s*0001:\S+\s+(\S+)\s+([0-9a-f]{8}) (.*?)(\S+)$',l)
            if q: M.setdefault((q[4].replace('.obj','').split(':')[-1],q[1]),int(q[2],16)); M.setdefault(q[1],int(q[2],16)); P.append(int(q[2],16))
        P=sorted(set(P))
        import bisect
        for r in list(csv.reader(open('out/progress/pairs.csv')))[1:]:
            if r[0]!=lab: continue
            a=int(r[1],16); s=st.get((lab,'sub_%x'%a))
            if not s or s[1]!='near': continue
            o,_,n=r[3].partition(':'); o=re.sub(r'.*\(|\)|\.obj','',o); b=M.get((o,n)) or M.get(n)
            if not b: continue
            i=bisect.bisect(P,b); jobs.append((lab,a,s[0],b,(P[i]-b) if i<len(P) else s[0],r[3]))
    with multiprocessing.get_context('fork').Pool(min(8,os.cpu_count())) as pool: res=pool.map(work,jobs,8)
    with open('out/nearclass.csv','w') as f:
        w=csv.writer(f); w.writerow(('image','addr','size','ours','class','different','symbol'))
        for r in res: w.writerow((r[0],hex(r[1]),r[2],r[3],r[4],r[5],r[6]))
    T=collections.Counter((r[0],r[4]) for r in res); C=['same','slots','regs','order','small','large']
    print('%-14s'%''+''.join('%8s'%c for c in C)); 
    for lab in I: print('%-14s'%lab+''.join('%8d'%T[lab,c] for c in C))
    if '-o' in opt:
        for r in sorted(res,key=lambda r:(r[0],r[5],r[2])):
            if r[4]==opt['-o']: print(r[0],hex(r[1]),r[2],r[3],r[5],r[6][:110])
    if '-t' in opt:
        H=collections.defaultdict(set)
        for r in res:
            for h in r[7]: H[h].add((r[0],r[1],r[6]))
        for h,s in sorted(H.items(),key=lambda x:-len(x[1]))[:int(opt['-t'])]:
            print('%4d  retail: %s\n      ours:   %s\n      e.g. %s'%(len(s),h[0][:170] or '-',h[1][:170] or '-',', '.join('%s %#x'%(x[0].split('.')[0],x[1]) for x in sorted(s,key=lambda x:st[(x[0],'sub_%x'%x[1])][0])[:4])))
if __name__=='__main__': main()
