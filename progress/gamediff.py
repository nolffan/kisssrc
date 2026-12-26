"""gamediff.py -- a function of the game DLLs side by side: retail | ours.

    python3 progress/gamediff.py object|cshell|client|server|d3d|ima|dedicated REGEX [-a] [-i]
    python3 progress/gamediff.py object|cshell FILE.obj:SYMBOL 0xADDR [SIZE]   compare
                                            a function that is not paired

REGEX selects the functions of ours in out/progress/pairs.csv (the name of the
object file and the symbol). Without -a it shows only the lines that differ,
with one line of context. -i shows the identical functions too. Run
progress/gametry.py or
`make progress` first. Ours comes from the object files, because the linker
removes a function that nothing calls.
"""
import csv,difflib,os,re,struct,subprocess,sys,tempfile
def dis(a):
    return subprocess.run(['objdump','-Mintel','--no-show-raw-insn']+a,capture_output=True,text=True).stdout
def disobj(p):
    # objdump starts again at each symbol. The compiler puts $L symbols inside of
    # functions, not always at an instruction: make these absolute in a copy.
    d=bytearray(open(p,'rb').read()); so,n=struct.unpack_from('<II',d,8); st=so+18*n; i=0
    while i<n:
        o=so+18*i; z,q=struct.unpack_from('<II',d,o)
        if (d[st+q:st+q+2] if z==0 else d[o:o+2])==b'$L': struct.pack_into('<h',d,o+12,-1)
        i+=1+d[o+17]
    with tempfile.NamedTemporaryFile(suffix='.obj') as t:
        t.write(d); t.flush(); return dis(['-dr',t.name]).splitlines()
def main():
    A=[x for x in sys.argv[1:] if x not in('-a','-i')]
    if len(A)<2: sys.exit(__doc__)
    f=A[0]; pat=re.compile(A[1]); ref={'object':'object.lto','cshell':'cshell.dll','client':'client.exe','server':'server.dll','d3d':'d3d.ren','ima':'ima.dll','dedicated':'dedicated.exe'}[f]
    R='src/%s/Release/'%{'object':'game/ObjectDLL','cshell':'game/ClientShellDLL','client':'engine/client','server':'engine/server','d3d':'engine/d3d','ima':'engine/ima','dedicated':'server'}[f]
    Z={int(r[0],16):int(r[1]) for r in list(csv.reader(open(f'out/reference/{f}-functions.csv')))[1:] if r}
    # gametry.py keeps the pairs of each binary: take the newest file that has them
    F=[p for p in(f'out/progress/pairs-{f}.csv','out/progress/pairs.csv') if os.path.exists(p) and '\n'+ref+',' in open(p).read()]
    P=[r for r in csv.DictReader(open(max(F,key=os.path.getmtime))) if r['target']==ref and ':' in r['symbol'] and '(' not in r['symbol'].split(':')[0]]
    # starts that are not functions: their bytes are of the function in front
    if os.path.exists(f'progress/{f}-screen-exclude.csv'):
        for r in csv.DictReader(open(f'progress/{f}-screen-exclude.csv')):
            a=int(r['addr'],16)
            if a in Z: b=max(z for z in Z if z<a); Z[b]=a+Z.pop(a)-b
    N={int(r['shipped'],16):r['symbol'].split(':',1)[1] for r in P}; O={}
    sh=lambda s: '::'.join(q for q in reversed(s.lstrip('?_').split('@')[:2]) if q) if s[:1]=='?' else s.lstrip('_')
    if len(A)>2: P=[dict(shipped=A[2],symbol=A[1],status='by hand')]; pat=re.compile('')
    for r in P:
        if not pat.search(r['symbol']) or r['status']=='identical' and '-i' not in sys.argv: continue
        a=int(r['shipped'],16); ob,sy=(':'+r['symbol'] if ':' not in r['symbol'] else r['symbol']).split(':',1); x=[]; y=[]
        if a not in Z: Z[a]=int(A[3]) if len(A)>3 else 512   # no known boundary
        for l in dis(['-d','--start-address=%d'%a,'--stop-address=%d'%(a+Z[a]),'out/reference/'+ref]).splitlines():
            m=re.match(r'\s*([0-9a-f]+):\t(.*?)\s*$',l)
            if m and m[2] not in('nop','int3'):
                t=re.sub(r'0x([0-9a-f]{7,8})\b',lambda m:(sh(N[int(m[1],16)]) if int(m[1],16) in N else 'L%x'%(int(m[1],16)-a) if a<=int(m[1],16)<a+Z[a] else '@%s'%m[1] if 0x10000000<=int(m[1],16)<0x10180000 or 0x20000000<=int(m[1],16)<0x201e0000 or f=='client' and 0x1ca0000<=int(m[1],16)<0x1f00000 else '0x%x'%int(m[1],16)),m[2])
                x.append(re.sub(r' +',' ',t).replace('DWORD PTR ',''))
        if ob not in O: O[ob]=disobj(R+ob)
        on=False
        for l in O[ob]:
            if l.endswith('>:') and '<$L' in l: continue
            if l.endswith('>:'): on=l.split('<',1)[1][:-2]==sy; b=int(l.split()[0],16); continue
            if not on: continue
            m=re.match(r'\s*[0-9a-f]+: (dir32|DISP32|\S*)\s*(\S+)',l)
            if '\t' in l and re.match(r'\s+[0-9a-f]+:\t(?!\s)',l) and not re.search(r'\t(dir32|DISP32|IMAGE_REL)',l):
                t=l.split('\t',1)[1].split('#')[0].strip()
                if t in('nop','int3'): continue
                t=re.sub(r'(\b(?:j\w+|call|loop)\s+)(?:0x)?([0-9a-f]+)( <.*>)?$',lambda m:m[1]+'L%x'%(int(m[2],16)-b),t)
                y.append(re.sub(r' +',' ',t).replace('DWORD PTR ',''))
            elif y:
                m=re.search(r'(?:dir32|DISP32|DIR32\S*|REL32)\s+(\S+)',l)
                if m: y[-1]=re.sub(r'(ds:)?0x0\b|L[0-9a-f]+$|(?<=\[)0x0','<%s>'%sh(m[1])[:40],y[-1],count=1) if re.search(r'0x0\b|L[0-9a-f]+$',y[-1]) else y[-1]+' <%s>'%sh(m[1])[:40]
        print('=== %s %s  retail 0x%x (%d) %s'%(ob,sy,a,Z[a],r['status']))
        k=lambda t: re.sub(r'<[^>]*>|@[0-9a-f]{7,8}|\bL[0-9a-f]+\b|ds:|\w+::~?\w+','A',t).replace('AA','A')
        kx=[k(t) for t in x]; ky=[k(t) for t in y]; G=[]
        for op,i1,i2,j1,j2 in difflib.SequenceMatcher(None,kx,ky,autojunk=False).get_opcodes():
            for n in range(max(i2-i1,j2-j1)):
                G.append((op=='equal',x[i1+n] if i1+n<i2 else '',y[j1+n] if j1+n<j2 else ''))
        for i,(e,u,v) in enumerate(G):
            if '-a' in sys.argv or any(not q[0] for q in G[max(0,i-1):i+2]): print('%s %-46.46s| %s'%(' ' if e else '*',u,v))
main()
