"""todoaudit.py -- what each function is that the score could not pair ("todo").

    PYTHONPATH=out/pylib python3 progress/todoaudit.py [client|server|d3d|cshell|object ...]

The score pairs a retail function with ours by its name, its bytes or its
callers. A function that stays without a pair is "todo". That does not tell
that our source does not have it. This tool finds the references to each one in
retail (calls, and pointers in code and data), goes to the same place in our
build, and tells what is there. The class of a function is one of:

  stub      only jumps to imported functions
  same      a reference of ours at the same place goes to a function that has
            (almost) the same instructions
  inline    a caller is paired, and ours has no call at that place: usually the
            compiler expanded the function. Compare the caller to be sure
  folded    a function of ours has the same instructions, but at no known place
  dead      nothing in retail refers to it
  LOOK      none of these: read it

Reads out/progress/functions.csv and pairs.csv (make progress).
"""
import collections,csv,difflib,glob,os,re,struct,sys,bisect
import capstone
from emudiff import Image
FILES={'client':'client.exe','server':'server.dll','d3d':'d3d.ren','cshell':'cshell.dll','object':'object.lto'}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
X=capstone.x86
def rows(p): return list(csv.DictReader(open(p)))
def audit(K):
    T=FILES[K]; built=(glob.glob('src/*/Release/'+T)+glob.glob('src/*/*/Release/'+T))[0]
    A=Image('out/reference/'+T); B=Image(built)
    sym={}; name={}
    for l in open(os.path.splitext(built)[0]+'.map',errors='replace'):
        m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (.*)',l)
        if m:
            a=int(m[2],16); sym[(m[3].split()[-1],m[1])]=a; sym.setdefault(m[1],a)
            if B.text[0]<=a<B.text[1]: name.setdefault(a,m[1])
    bs=sorted(name)
    asize={int(r['addr'],16):int(r['size']) for r in rows('out/reference/%s-functions.csv'%K)}
    as_=sorted(asize)
    def bsize(b):
        i=bisect.bisect_right(bs,b); return min(bs[i]-b if i<len(bs) else 64,0x8000)
    def dis(im,a,n): return list(md.disasm(bytes(im.mem[a-im.base:a-im.base+n]),a))
    cache={}
    def ins(im,a,n):
        k=(im is A,a)
        if k not in cache:
            I=dis(im,a,n)
            while I and I[-1].mnemonic in('nop','int3'): I.pop()
            cache[k]=I
        return cache[k]
    def shape(im,I):
        o=[]
        for i in I:
            t=i.mnemonic
            for p in i.operands:
                if p.type==X.X86_OP_IMM: v=p.imm&0xffffffff; t+=' @' if im.has(v) and v>im.base+0x1000 else ' %x'%v
                elif p.type==X.X86_OP_MEM: t+=' [@]' if im.has(p.mem.disp&0xffffffff) else ' [%x]'%p.mem.disp
                else: t+=' r'
            o.append(t if not i.mnemonic.startswith('j') and i.mnemonic!='call' else i.mnemonic)
        return o
    def refs(im,I):
        """(index, target) of each call, jump out and code pointer"""
        lo,hi=im.text; s,e=I[0].address,I[-1].address+I[-1].size; o=[]
        for k,i in enumerate(I):
            for p in i.operands:
                if p.type==X.X86_OP_IMM:
                    v=p.imm&0xffffffff
                    if lo<=v<hi and not s<=v<e: o.append((k,v))
        return o
    pair={}
    for r in rows('out/progress/pairs.csv'):
        if r['target']!=T or ':' not in r['symbol']: continue
        ob,s=r['symbol'].split(':',1); b=sym.get((ob,s),sym.get(s))
        if b: pair[int(r['shipped'],16)]=(b,r['status'])
    todo=[]
    for r in rows('out/progress/functions.csv'):
        if r['target']==T and r['status']=='todo':
            m=re.search(r'([0-9a-f]{6,8})$',r['function'])
            if m: todo.append((int(m[1],16),int(r['size'])))
    want={a for a,_ in todo}; use=collections.defaultdict(list); found=collections.defaultdict(list)
    for a in as_:
        I=ins(A,a,asize[a])
        if not I: continue
        R=[(k,v) for k,v in refs(A,I) if v in want]
        if not R: continue
        for _,v in R: use[v].append(a)
        if a in pair:
            b=pair[a][0]; J=ins(B,b,bsize(b)); sa,sb=shape(A,I),shape(B,J)
            to={}
            for g in difflib.SequenceMatcher(None,sa,sb,autojunk=False).get_matching_blocks():
                for q in range(g.size): to[g.a+q]=g.b+q
            rb=dict(refs(B,J))
            for k,v in R:
                t=rb.get(to.get(k)); found[v].append(t if t in name else None)
    # pointers in the data (vtables, tables)
    dp=collections.defaultdict(list)
    for sec in('.rdata','.data'):
        if sec in A.sec:
            lo,hi=A.sec[sec]
            for x in range(lo,hi-3,4):
                v=A.d(x)
                if v in want: dp[v].append(x)
    # our tables: the places that hold the pair of a neighbour
    where=collections.defaultdict(list)
    for sec in('.rdata','.data'):
        if sec in B.sec:
            lo,hi=B.sec[sec]
            for x in range(lo,hi-3,4):
                v=B.d(x)
                if B.text[0]<=v<B.text[1]: where[v].append(x)
    def table(x):
        votes=collections.Counter()
        for d in range(-40,41):
            y=x+4*d
            if d and A.has(y) and A.d(y) in pair:
                for z in where[pair[A.d(y)][0]]: votes[z-4*d]+=1
        if not votes: return None
        z,n=votes.most_common(1)[0]
        return B.d(z) if B.has(z) and B.text[0]<=B.d(z)<B.text[1] else None
    index=collections.defaultdict(list)
    for b in bs:
        n=bsize(b)
        index[tuple(shape(B,ins(B,b,n)))].append(b) if n<4000 else 0
    count=collections.Counter(); out=[]
    for a,n in sorted(todo,key=lambda t:-t[1]):
        I=ins(A,a,n); s=shape(A,I)
        if I and all(i.mnemonic=='jmp' for i in I): c,w='stub',''
        else:
            cand=[t for t in found[a] if t]+[t for t in map(table,dp[a]) if t]
            best=max(((difflib.SequenceMatcher(None,s,shape(B,ins(B,t,bsize(t))),autojunk=False).ratio(),t) for t in set(cand)),default=(0,0))
            used=len(use[a])+len(dp[a])
            if best[0]>=.6: c,w='same','%.2f %s'%(best[0],name[best[1]])
            elif tuple(s) in index: c,w='folded',name[index[tuple(s)][0]]
            elif not used: c,w='dead',''
            elif found[a] and not dp[a] and any(t is None for t in found[a]): c,w='inline','in %s'%', '.join(name[pair[u][0]][:50] for u in use[a] if u in pair)[:110]
            else: c,w='LOOK','calls %d tables %d; ours there: %s'%(len(use[a]),len(dp[a]),['%.2f %s'%(best[0],name[best[1]])] if best[1] else '-')
        count[c]+=1; out.append((c,a,n,w))
    for c,a,n,w in sorted(out,key=lambda t:(t[0]!='LOOK',t[0],-t[2])): print('%-7s 0x%x %5d  %s'%(c,a,n,w))
    print('%s: %d todo: %s'%(T,len(todo),', '.join('%d %s'%(v,k) for k,v in count.most_common())))
if __name__=='__main__':
    a=sys.argv[1:]
    if set(a)-set(FILES): sys.exit(__doc__)
    for K in a or FILES: audit(K)
