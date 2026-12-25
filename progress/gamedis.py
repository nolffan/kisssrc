"""gamedis.py -- compact disassembly of the game DLLs and client.exe, with names.

    python3 progress/gamedis.py object|cshell|client|server 0xFROM [0xTO]
    python3 progress/gamedis.py object|cshell -c 0xADDR   who calls it, or uses this global

One line per instruction run, `;` between instructions. It shows the names of
the engine's functions (from src/AppHeaders), of the functions of ours that
are identical (out/progress/pairs.csv), of the strings and of the constants.
Without 0xTO it prints one function. Addresses are cut to the low five digits.
Needs out/reference/ and objdump. The listing is kept in out/.
"""
import bisect,csv,os,re,struct,subprocess,sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
def cls(path,name,first,v0):
    x=open(path,errors='replace').read(); x=re.sub(r'//.*|(?m:^[ \t]*#.*)','',x); x=re.sub(r'/\*.*?\*/','',x,flags=re.S)
    i=re.search(r'class %s\b[^;{]*\{'%name,x).end(); d=1; j=i
    while d: d+={'{':1,'}':-1}.get(x[j],0); j+=1
    b=re.sub(r'\{[^{}]*\}',';',x[i:j-1]); fp={};vt={};o=first;v=v0
    for st in b.split(';'):
        st=re.sub(r'\b(public|private|protected)\s*:','',' '.join(st.split())).strip()
        m=re.search(r'\(\s*\*\s*(\w+)\s*\)\s*\(',st)
        if m: fp[o]=m[1]; o+=4; continue
        m=re.match(r'virtual\b[^(]*?(~?\w+)\s*\(',st)
        if m: vt[v]=m[1]; v+=4
    return fp,vt,v
class PE:
    def __init__(s,p):
        d=s.d=open(p,'rb').read();o=struct.unpack_from('<I',d,60)[0];n,=struct.unpack_from('<H',d,o+6);oh,=struct.unpack_from('<H',d,o+20)
        s.base,=struct.unpack_from('<I',d,o+24+28)
        s.sec=[struct.unpack_from('<8sIIII',d,o+24+oh+40*i) for i in range(n)]
    def off(s,a):
        r=a-s.base
        for n,v,va,rs,ro in s.sec:
            if va<=r<va+rs: return ro+r-va
    def st(s,a):
        o=s.off(a)
        if o is None: return None
        e=s.d.index(b'\0',o); t=s.d[o:e]
        return t.decode('latin-1') if len(t)>0 and all(c in(9,10,13) or 31<c<127 for c in t) else None
    def flt(s,a,q):
        o=s.off(a); return struct.unpack_from('<d' if q else '<f',s.d,o)[0] if o is not None else None
def main():
    if len(sys.argv)<3: sys.exit(__doc__)
    f=sys.argv[1]; ref='out/reference/'+{'object':'object.lto','cshell':'cshell.dll','client':'client.exe','server':'server.dll'}[f]; lst=f'out/gamedis-{f}.txt'
    if not os.path.exists(lst):
        t=subprocess.run(['objdump','-d','-Mintel','--no-show-raw-insn',ref],capture_output=True,text=True,check=True).stdout
        open(lst+'.%d'%os.getpid(),'w').write(t); os.replace(lst+'.%d'%os.getpid(),lst)
    s=PE(ref); F=sorted((int(r[0],16),int(r[1])) for r in list(csv.reader(open(f'out/reference/{f}-functions.csv')))[1:] if r); S=[x for x,_ in F]; Z=dict(F)
    N={}
    if os.path.exists('out/progress/pairs.csv'):
        for r in csv.DictReader(open('out/progress/pairs.csv')):
            if r['target']==os.path.basename(ref) and r['symbol'] and ':' in r['symbol']:
                n=r['symbol'].split(':',1)[1]; p=n.lstrip('?').split('@'); n='::'.join(q for q in (p[1] if len(p)>1 else '',p[0]) if q) if n[0]=='?' else n
                N[int(r['shipped'],16)]=n+('' if r['status']=='identical' else '~')
    if f=='object':      # the C runtime
        N.update({0x10105066:'delete',0x1010517e:'new',0x10105190:'stricmp',0x10105080:'strncpy',0x101055ce:'rand',0x101056c0:'atexit',0x1010582c:'_ftol',0x101057db:'_vsnprintf'})
    H='src/AppHeaders/'; G={}
    _,cb,n=cls(H+'CSBase.h','CSBase',0,0)
    if f=='object':
        fp,vt,_=cls(H+'server_de.h','ServerDE',4,n); vt.update(cb)
        G={0x1016de80:('server',fp,vt),0x1016de64:('physics',{},cls(H+'physics_lt.h','PhysicsLT',0,0)[1]),0x1016de68:('common',{},cls(H+'common_de.h','CommonLT',0,0)[1])}
    elif f=='cshell':
        fp,vt,_=cls(H+'client_de.h','ClientDE',4,n); vt.update(cb)
        G={0x201c8dfc:('client',fp,vt),0x201c8de0:('common',{},cls(H+'common_de.h','CommonLT',0,0)[1]),0x201c8de4:('physics',{},cls(H+'physics_lt.h','PhysicsLT',0,0)[1])}
        N.update({0x200e541e:'delete',0x200e547a:'new',0x200e5580:'strncpy',0x200e5dd9:'rand',0x200e666e:'atexit',0x200e5558:'_ftol',0x200e5d7c:'_vsnprintf',0x200e5429:'_snprintf',0x200e5a8a:'atoi',0x200e5b4f:'atof'})
    if sys.argv[2]=='-c':
        w=int(sys.argv[3],16); cnt={}
        for l in open(lst):
            if '0x%x'%w in l:
                m=re.match(r'\s*([0-9a-f]+):\t(.*)',l)
                if m: a=S[bisect.bisect(S,int(m[1],16))-1]; cnt[a]=cnt.get(a,0)+1
        for a,k in sorted(cnt.items()): print('%x %s x%d'%(a,N.get(a,''),k))
        return
    a=int(sys.argv[2],16); b=int(sys.argv[3],16) if len(sys.argv)>3 else (S[bisect.bisect(S,a)] if bisect.bisect(S,a)<len(S) else a+4096)
    V={}
    p=f'out/reference/{f}-vtables.csv'
    if os.path.exists(p):
        for r in csv.DictReader(open(p)): V.setdefault(int(r['target'],16),[]).append(r['table'][-6:]+'['+r['slot']+']')
    R={}; o=[]
    for l in open(lst):
        m=re.match(r'\s*([0-9a-f]+):\t(.*?)\s*$',l)
        if not m: continue
        x=int(m[1],16)
        if x<a: continue
        if x>=b: break
        i=re.sub(r'\s+',' ',m[2])
        if i in('nop','int3'): continue
        if x in Z and x>=a:
            v=V.get(x,[]); o.append('\n== %x (%d) %s %s%s\n'%(x,Z[x],N.get(x,''),' '.join(v[:4]),' +%d'%(len(v)-4) if len(v)>4 else '')); R={}
        q='QWORD' in i; op=i.split(' ',1)[0]; ar=i.split(' ',1)[1] if ' ' in i else ''
        e=''; c=re.match(r'call DWORD PTR \[(\w+)(?:\+0x([0-9a-f]+))?\]',i)
        if c and c[1] in R:
            k,t=R[c[1]]; z=int(c[2] or '0',16)
            if k=='g': e=' <%s.%s>'%(t[0],t[1].get(z,'?'))
            elif k=='v': e=' <%s->%s>'%(t[0],t[2].get(z,'?'))
        m=re.match(r'mov (e\w\w),(?:DWORD PTR )?ds:0x([0-9a-f]+)$',i); d=re.match(r'mov (e\w\w),DWORD PTR \[(e\w\w)\]$',i)
        if m and int(m[2],16) in G: R[m[1]]=('g',G[int(m[2],16)])
        elif d and d[2] in R and R[d[2]][0]=='g': R[d[1]]=('v',R[d[2]][1])
        elif op=='call': [R.pop(k,None) for k in('eax','ecx','edx')]
        elif ',' in ar and op not in('cmp','test') and ar.split(',')[0] in R: R.pop(ar.split(',')[0])
        for h in re.findall(r'0x([0-9a-f]{8})\b',i):
            w=int(h,16)
            if w in N: e+=' <%s>'%N[w]
            elif w in G: e+=' <g_%s>'%G[w][0]
            elif op[0]=='f' and s.flt(w,q) is not None: e+=' {%.9g}'%s.flt(w,q)
            elif w>s.base:
                t=s.st(w)
                if t and len(t)>1: e+=' "%s"'%t[:70].replace('\n','\\n')
            elif not re.match('ds:',ar) and 0x3a000000<=w<0x48000000 or 0xba000000<=w<0xc8000000: e+=' {%.9g}'%struct.unpack('<f',struct.pack('<I',w))[0]
        i=i.replace('DWORD PTR ','').replace('BYTE PTR ','b').replace('ds:0x','@').replace('QWORD PTR ','q')
        o.append('%x %s%s; '%(x&0xfffff,i,e))
    print(''.join(o))
main()
