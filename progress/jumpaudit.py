"""jumpaudit.py -- conditions that are inverted in the near functions.

    python3 progress/jumpaudit.py cshell|object|client|server [REGEX]

A condition of our source can be the opposite of the condition of retail
(`!= true` and not `== true`). The code is then almost the same: a `jne` is a
`je`. nearaudit.py does not see it. This tool shows each place where the two
functions have an opposite jump after the same compare, and where the code
after the jump is the same in the two functions. If the compiler put the two
blocks in the opposite sequence, the code after the jump is different: this is
not an error, and the tool does not show it.
-w shows also the weak signs (one equal instruction after the jump).
It shows also a jump for a different relation (`<` and not `<=`).
Reads the output of gamediff.py -a. Run gametry.py KIND first.
"""
import contextlib,io,re,sys
ARGS=sys.argv[:]; sys.argv=[x for x in sys.argv if x!='-w']
if len(sys.argv)<2: sys.exit(__doc__)
kind=sys.argv[1]; pat=sys.argv[2] if len(sys.argv)>2 else '.'
out=io.StringIO(); sys.argv=['x',kind,pat,'-a']
src=open('progress/gamediff.py').read().replace('%-46.46s','%-160.160s').replace('[:40]','[:150]')
with contextlib.redirect_stdout(out): exec(compile(src,'gamediff','exec'),{'__name__':'x'})
NEED=3
if "-w" in ARGS: NEED=1
P1='je jne|jz jnz|jl jge|jg jle|jb jae|ja jbe|js jns|jp jnp'
INV={}
for p in P1.split('|'):
    a,b=p.split(); INV[a]=b; INV[b]=a
def norm(t):
    t=re.sub(r'\bL[0-9a-f]+\b','L',t)
    t=re.sub(r'\b(e?[abcd]x|[abcd][lh]|e?[sd]i|ebp)\b','R',t)
    t=re.sub(r'(ds:)?@[0-9a-f]{8}|<[^>]*>|\bds:0x\S+','G',t)
    t=re.sub(r'^call .*','call',t)
    return re.sub(r'\s+',' ',t).strip()
name=''; rows=[]; found=0; funcs=0
def end():
    global found
    hits=[]
    R=[r for r in rows]
    for i,(l,r) in enumerate(R):
        a=l.split(); b=r.split()
        if not a or not b: continue
        if a[0]!=b[0] and a[0] in INV and b[0] in INV and INV[a[0]]!=b[0] and i and norm(R[i-1][0])==norm(R[i-1][1]):
            hits.append((i,l,r,R[i-1])); continue		# < and not <=
        if a[0]==b[0] and a[0] in INV and i and R[i-1][0].startswith('test ah') and R[i-1][1].startswith('test ah') and R[i-1][0].split()!=R[i-1][1].split() \
                and i>2 and norm(R[i-3][0])==norm(R[i-3][1]) and R[i-3][0].startswith('fcom'):
            hits.append((i,l,r,R[i-1])); continue
        if INV.get(a[0])!=b[0]: continue
        # the next instructions of each side
        x=[norm(p) for p,_ in R[i+1:i+14] if p.strip()][:4]
        y=[norm(q) for _,q in R[i+1:i+14] if q.strip()][:4]
        n=sum(p==q for p,q in zip(x,y))
        if n>=NEED: hits.append((i,l,r,R[i-1]))
    if hits:
        found+=1; print(name)
        for i,l,r,p in hits: print('   row %d: %s ; %s   ours: %s ; %s'%(i,p[0].strip(),l.strip(),p[1].strip(),r.strip()))
for t in out.getvalue().splitlines():
    if t.startswith('==='):
        if name: end()
        name=t[4:]; rows=[]; funcs+=1
    elif ' | ' in t[2:] or t.endswith(' |'):
        l,_,r=t[2:].partition(' | '); rows.append((l,r))
if name: end()
print('%s: %d functions, %d with an inverted condition'%(kind,funcs,found))
