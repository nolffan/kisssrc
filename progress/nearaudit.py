"""nearaudit.py -- the near functions of a binary that can behave differently.

    python3 progress/nearaudit.py object|cshell|client|server [REGEX] [-s]

A near function is not byte-identical. Often only the registers or the sequence
are different, and it does the same. This program compares what does not depend
on them: the calls, the offsets of the members (read and written), the numbers
and the float constants. It lists each function where these are different:
`-` is only in retail, `+` is only in ours, with the count. A difference is not
always an error: the compiler can expand a function, or read a member again.
-s shows only the strong signs: a value that one of the two does not have at
all, and that the expansion of a function does not explain.
Run progress/gametry.py or `make progress` first.
"""
import collections,contextlib,csv,io,re,struct,sys
def load(ref):
    d=open('out/reference/'+ref,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]
    n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
    base=struct.unpack_from('<I',d,pe+52)[0]
    S=[struct.unpack_from('<4I',d,o+40*i+8) for i in range(n)]
    def rd(a,l):
        for vs,va,rs,ro in S:
            if va<=a-base<va+rs: return d[ro+a-base-va:ro+a-base-va+l]
    return rd
def real(h):
    e=int(h[:4],16); m=int(h[4:20],16)
    if not e&0x7fff: return 0.0
    return (-1 if e&0x8000 else 1)*m*2.0**((e&0x7fff)-16383-63)
def main():
    if len(sys.argv)<2: sys.exit(__doc__)
    global SHORT
    SHORT='-s' in sys.argv; sys.argv=[x for x in sys.argv if x!='-s']
    f=sys.argv[1]; pat=sys.argv[2] if len(sys.argv)>2 else '.'
    rd=load({'object':'object.lto','cshell':'cshell.dll','client':'client.exe','server':'server.dll','d3d':'d3d.ren','ima':'ima.dll','dedicated':'dedicated.exe'}[f])
    src=open('progress/gamediff.py').read().replace('%-46.46s','%-160.160s').replace('[:40]','[:150]')
    out=io.StringIO(); sys.argv=['x',f,pat,'-a']
    with contextlib.redirect_stdout(out): exec(compile(src,'gamediff','exec'),{'__name__':'x'})
    def feat(L,retail):
        C=collections.Counter(); W=collections.Counter()
        for t in L:
            m=re.match(r'call (.*)',t)
            if m:
                c=m[1].strip('<>'); v=re.search(r'\[e..(\+0x[0-9a-f]+)?\]',c)
                if v: C['vcall'+(v[1] or '+0x0')]+=1
                else: C['call']+=1
                continue
            # A store to a global: only their number.
            if re.match(r'(mov|fstp?|add|sub|or|and|inc|dec|xor)\b (?:\w+ PTR )?(ds:[@0]|<[^>]*>(?:,|$)|\[(@|0x0,|<))',t) and (not retail or '@' in t): C['gset']+=1
            m=re.search(r'\[(?!esp|ebp-)(e..)(?:\+(e..)(?:\*\d)?)?\+(0x[0-9a-f]+)\]',t)
            if m and int(m[3],16)<0x100000:
                w=re.match(r'(mov|fstp?|add|sub|or|and|inc|dec|xor)\b[^,]*\[',t)
                C[('set' if w else 'get')+' +'+m[3]]+=1
            if re.match(r'f\w+ ',t):
                if retail:
                    m=re.search(r'(?:@|ds:0x)([0-9a-f]{7,8})\b',t)
                    if m:
                        b=rd(int(m[1],16),8)
                        if b and int(m[1],16)<{'object':0x10129000,'cshell':0x20109000,'client':0x1d42000,'server':0x1004c000}.get(f,1<<32):
                            q='QWORD' in t; C['float %.6g'%struct.unpack('<d' if q else '<f',b[:8 if q else 4])[0]]+=1
                else:
                    m=re.search(r'real@\d@([0-9a-f]{20})',t)
                    if m: C['float %.6g'%real(m[1])]+=1
            m=re.search(r'(?:,|push )(0x[0-9a-f]+)$',t)
            if m and f=='client' and 0x1ca0000<=int(m[1],16)<0x1f00000: m=None
            if m and not re.match(r'(add|sub|lea|and) esp',t) and int(m[1],16)<0x10000000 or m and int(m[1],16)>=0x20200000: 
                i=int(m[1],16)
                if 0x38000000<=i&0x7fffffff<0x50000000: C['float %.6g'%struct.unpack('<f',struct.pack('<I',i))[0]]+=1
                elif i not in(0,1,0x1f,0x92492493,0x2aaaaaab,0xffffffff) and not re.match(r'(test|mov|cmp|and) \w[hl],',t): C['num '+m[1]]+=1
            m=re.match(r'(j\w+) ',t)
            if m and m[1]!='jmp': C['branch']+=1
        return C
    n=bad=0; R=[]
    for part in out.getvalue().split('=== ')[1:]:
        h,_,b=part.partition('\n'); x=[]; y=[]
        for l in b.splitlines():
            u,v=l[2:162].strip(),l[164:].strip()
            if u: x.append(u)
            if v: y.append(v)
        a,c=feat(x,True),feat(y,False); n+=1; D=[]
        for k in sorted(set(a)|set(c)):
            p,q=a[k],c[k]
            if p==q: continue
            # retail calls more: we expanded something, so what only ours has is
            # expected; and the other way round
            if SHORT and (p and q or (q and a['call']>c['call']) or (p and c['call']>a['call'])
               or k in('call','branch','vcall+0x0','vcall+0x4') or k.startswith('get')): continue
            # a second read of the same member, and the number of plain calls and
            # branches when a function is expanded, are weak signs
            weak=k.startswith('get') and p and q or k=='branch' and abs(p-q)<2
            if not weak: D.append('%s%s%s'%('-' if p>q else '+',k,'' if abs(p-q)==1 else ' x%d'%abs(p-q)))
        if D: bad+=1; R.append((len(D),h,D))
    for k,h,D in sorted(R): print(h,'\n    ','; '.join(D[:24]),'...' if len(D)>24 else '')
    print('%d near functions, %d with a difference to examine'%(n,bad))
main()
