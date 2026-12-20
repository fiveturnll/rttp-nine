"""Run inside this directory. GNU C++17 and Python >=3.10. Do not disable assertions."""
import os,subprocess as sp,sys,tempfile,collections
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from itertools import combinations
from profile_tools import load,dump,increments,combine
assert __debug__
root=Path(__file__).resolve().parent
os.chdir(root)
mode=sys.argv[1] if len(sys.argv)>1 else 'check'
assert mode in ('check','selection','prefix','eight','nine','all')
jobs=int(os.getenv('JOBS',4))
assert jobs>0
if mode in ('selection','all'):
    sp.run([sys.executable,'run.py','select'],check=True,cwd='selection')
    if mode=='selection':sys.exit(0)
scratch=tempfile.TemporaryDirectory()
base=Path(scratch.name)
def build(n):
    sp.run(['g++','-std=c++17','-O3','-march=native',n+'.cpp','-o',str(base/n)],check=True)
build('graphs')
raw=sp.check_output([str(base/'graphs')])
G=[list(map(int,s.split())) for s in raw.splitlines()]
assert len(G)==50787
# Count labeled graphs independently via the indegrees and total arc count.
d={tuple([0]*7):1}
for u in range(7):
    e=collections.Counter()
    for j,t in d.items():
        for size in range(min(2,9-sum(j))+1):
            for S in combinations([v for v in range(7)if v!=u and j[v]<3],size):
                k=list(j)
                for v in S:k[v]+=1
                e[tuple(k)]+=t
    d=e
counts=collections.Counter()
for j,v in d.items():counts[sum(j)]+=v
assert all(counts[s]==sum(w for a,w,*_ in G if a==s) for s in range(10))
def ok(out):
    if sum(sum(v>>i&1 for v in out)==3 for i in range(7))>1:return False
    nodes=set(range(7))
    while nodes:
        nxt={v for v in nodes if sum(out[v]>>w&1 for w in nodes)>=2}
        if nodes==nxt:return False
        nodes=nxt
    return True
ids={i for i,(s,w,*out)in enumerate(G,1)if ok(out)}
assert len(ids)==46586
p=load("results/prefix.log")
lib=load("results/lib")
ad=load("results/adapt.log")
assert ids==set(p)==set(lib)
assert {i for i,v in lib.items()if v[1]}==set(ad)
def prefix_stat(p):
    n=c=k=0
    for i,(s,m,q,tries,big,avg,ops,w,reject,good)in p.items():
        x,y,*out=G[i-1]
        b=sum(u.bit_count()==2 for u in out)
        assert (x,y)==(s,w)and m==7**b*10**(7-b) and q==reject+good and good>=1
        n+=m;c+=m*w;k+=good
    print('Prefix graphs, projected inputs, labeled inputs, rectangles',len(p),n,c,k,flush=True)
prefix_stat(p);prefix_stat(ad)
def bounds(i,v):
    out=G[i-1][2:]
    for x in v:
        assert 0<=x<16384 and ((x>>7)&x)==x>>7
        assert all(sum(t>>u&1 for t in out)<=1+(x>>u&1)+(x>>(u+7)&1) for u in range(7))
for i,v in lib.items():
    assert v[7]==len(v[8:])>0 and 0<=v[1]<=v[0] and v[2]>=1
    bounds(i,v[8:])
print('Eight-team stage, minima, unretained minima, visitor pairs, tests, sets, witnesses, nodes, stored vectors')
print(*[sum(x[a]for x in lib.values())for a in range(8)],flush=True)
for opt in [[],['2']]:sp.run([sys.executable,'obstruction.py']+opt,check=True)
def confirm(name,want,*args):
    print('Recomputing',name,args,flush=True)
    build(name)
    def run(j):
        return sp.run([str(base/name),str(jobs),str(j),*map(str,args)],cwd=base,stdout=sp.PIPE,input=raw,check=True).stdout
    with ThreadPoolExecutor(jobs)as pool:
        res=b''.join(pool.map(run,range(jobs)))
    f=base/(name+'.out')
    f.write_bytes(res)
    got=load(f)
    assert got==want,(name,set(got)^set(want),next((i for i in got if got[i]!=want.get(i)),None))
    print(name,'matched',len(got),flush=True)
dump(base/'lib',lib)
if mode in ('all','prefix'):confirm('prefix',p)
if mode in ('all','eight'):
    confirm('step8',lib)
    confirm('adapt',ad,'lib')
if mode in ('check','all','nine'):
    t=load("results/base9.log")
    lift=load("results/lift9.log")
    ap=load("results/recover9.log")
    C=increments(lib,t)
    need={i for i,v in t.items() if v[0]!=v[4]}
    assert set(lift)=={i for i,v in C.items()if v[7]}
    assert set(ap)==need
    assert set(t)==ids
    a=combine(lib,t,lift)
    for i,v in t.items():
        assert v[1]==lib[i][2]
        for r,candidates in [(v,lib[i][8:] if i!=50787 else [0])]+([(lift[i],C[i][8:])]if i in lift else []):
            assert r[0]==len(candidates) and r[4]==len(r[5:]) and r[1]==v[1]
            assert len(set(r[5:]))==r[4] and set(r[5:])<=set(candidates)
            bounds(i,r[5:])
        assert a[i][7]>0 if i in need else v[4]>0
    prefix_stat(ap)
    for w in (t,lift):
        print('Nine-team graphs, tested vectors, W pairs by graph, calls, witnesses attempted, accepted vectors')
        print(len(w),*[sum(x[q]for x in w.values())for q in range(5)],flush=True)
    if mode!='check':
        dump(base/'incr',C)
        dump(base/'cert',a)
        confirm('pairs',{i:v for i,v in t.items() if G[i-1][3]==0})
        confirm('bulk',{i:v for i,v in t.items() if G[i-1][3]!=0})
        confirm('bulk',lift,'incr')
        confirm('adapt',ap,'cert')
print('Done.',mode,flush=True)
