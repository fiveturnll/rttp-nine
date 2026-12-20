
"""Run from the root of the archive with assertions enabled."""
import sys,os,subprocess as sp,tempfile,pathlib,collections
from concurrent.futures import ThreadPoolExecutor
P=pathlib.Path
assert __debug__
jobs=int(os.getenv("JOBS",4))
stage=sys.argv[1] if len(sys.argv)>1 else 'select'
assert stage=='select'
temp=tempfile.TemporaryDirectory()
root=P(temp.name)
def get(name,*args,data=b''):
    return sp.run([str(root/name),*map(str,args)],input=data,stdout=sp.PIPE,check=True).stdout
def build(n):
    sp.run(['g++','-std=c++17','-O3','-march=native',n+'.cpp','-o',str(root/n)],check=True)
def expected(key,v):
    assert (P('results')/key).read_bytes()==v,(key,v[:400])
    if key!='nl':print(v.decode().rstrip(),flush=True)
if stage in ['select','all']:
    expected('nl',sp.check_output([sys.executable,'newlocal.py']))
    print("Local checks passed",flush=True)
    with ThreadPoolExecutor(jobs)as pool:
        list(pool.map(build,['newhigh','newcore','newpost']))
        def high(c):
            expected('q'+str(c),get('newhigh',c))
        list(pool.map(high,range(6,9)))
        def group(c):
            opts=[(a,1,0)for a in range(max(0,2*c-8),c+1)]
            if c==2:opts.append((4,1,0,4))
            if c==3:opts.extend([(3,1,0,1),(9,1,0,1)])
            return [(c,o)for o in opts]
        todo=sum((group(c)for c in range(2,6)),[])
        def test(arg):
            c,o=arg
            raw=get("newcore",c,*o).splitlines()
            footer=raw.pop().split()
            assert footer[0]==b'C' and int(footer[-3])==len(raw)
            assert all(len(r.split())==3+2*(8-c) and int(r.split()[0])==c for r in raw)
            return c,b''.join(x+b'\n'for x in raw)
        chunks=collections.defaultdict(bytes)
        for c,body in pool.map(test,todo):chunks[c]+=body
        for c in range(2,6):expected('q'+str(c),get('newpost',data=chunks[c]))
