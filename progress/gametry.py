"""gametry.py -- compile one game DLL, score only that DLL, show what is open.

    python3 progress/gametry.py object|cshell|client|server [REGEX]

It prints the compiler's errors, the score of the DLL, and the functions that
are near, unplaced or unlinked. REGEX selects them by object file or symbol.
`unlinked` is a function of ours for which no retail function is found. See
the difference with progress/gamediff.py. It takes about 5 seconds, and it
can run in several worktrees at the same time. The full check stays
`make compile`, `make progress`.
"""
import csv,os,re,subprocess,sys
def main():
    if len(sys.argv)<2: sys.exit(__doc__)
    f,ref={'object':('ObjectDLL','object.lto'),'cshell':('ClientShellDLL','cshell.dll'),'client':('client','client.exe'),'server':('server','server.dll')}[sys.argv[1]]
    K=sys.argv[1]; pat=re.compile(sys.argv[2] if len(sys.argv)>2 else '')
    r=subprocess.run(['docker','run','--rm','--init','-u','%d:%d'%(os.getuid(),os.getgid()),'-e','HOME=/tmp/home','-v',os.getcwd()+':/repo','-w','/repo','kisssrc-build','make','-k','-j4','-s','-f','build/build.mk',f],capture_output=True,text=True)
    e=sorted({l.strip() for l in (r.stdout+r.stderr).splitlines() if re.search(r'error C|fatal error|\*\*\*|LNK(?!4070|2001|1120|4088|4006)',l)})
    for l in e[:30]: print(l)
    if r.returncode and not e: print((r.stdout+r.stderr)[-1500:])
    sys.path.insert(0,'ext/tools'); sys.argv=['progress.py']
    import progress as P
    T=[t for t in P.TARGETS if t['label']==ref]; P.TARGETS[:]=T
    o=os.dup(1); e=os.dup(2); n=os.open(os.devnull,os.O_WRONLY); sys.stdout.flush(); os.dup2(n,1); os.dup2(n,2)
    try: P.main()
    finally: sys.stdout.flush(); os.dup2(o,1); os.dup2(e,2)
    open('out/progress/pairs-%s.csv'%K,'w').write(open('out/progress/pairs.csv').read())
    C={}; L=[]
    for x in csv.reader(open('out/progress/functions.csv')):
        if x[0]!=ref: continue
        C.setdefault(x[3],[0,0]); C[x[3]][0]+=1; C[x[3]][1]+=int(x[2])
        if x[3] in('unplaced','unlinked')+(('todo',) if ref in('client.exe','server.dll') else ()) and pat.search(x[1]): L.append((x[1].split(':')[0],x[3],x[1].split(':',1)[-1],x[2]))
    for x in csv.DictReader(open('out/progress/pairs.csv')):
        if x['target']==ref and x['status']=='near' and pat.search(x['symbol']): L.append((x['symbol'].split(':')[0],'near '+x['shipped'],x['symbol'].split(':',1)[1],''))
    print('%s: %s'%(ref,', '.join('%d %s (%d bytes)'%(C[k][0],k,C[k][1]) for k in('identical','near','small','todo','unplaced','unlinked') if k in C)))
    for a,b,c,d in sorted(L): print('  %-20s %-16s %s %s'%(a,b,c[:90],d))
main()
