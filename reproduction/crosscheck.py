"""Optional: independently group the visitor pairs on a deterministic subset.
The two traversals share the per-order and per-row tests, so this is not a fully
independent implementation of the finite proof."""
import subprocess as sp
from pathlib import Path
import os,sys,tempfile
from concurrent.futures import ThreadPoolExecutor
from profile_tools import *
assert __debug__
os.chdir(Path(__file__).resolve().parent)
jobs=int(os.getenv('JOBS',4))
stride=int(sys.argv[1]) if len(sys.argv)>1 else 257
assert stride>=1
with tempfile.TemporaryDirectory()as tmp:
    folder=Path(tmp)
    for name in ('pairs','bulk','graphs'):
        sp.run(['g++','-O3','-march=native','-std=c++17',name+'.cpp','-o',str(folder/name)],check=True)
    raw=sp.check_output([str(folder/'graphs')])
    graph=raw.splitlines()
    base=load("results/base9.log")
    lib=load("results/lib")
    for k,prog in enumerate(['bulk','pairs']):
        chosen={i for i in sorted(lib)[::stride] if int(graph[i-1].split()[3])==0 and k==0 or int(graph[i-1].split()[3])!=0 and k==1}
        dump(folder/'sub',{i:(v if i in chosen else [0]*8) for i,v in lib.items()})
        def f(z):
            return sp.run([str(folder/prog),str(jobs),str(z),'sub'],cwd=folder,stdout=sp.PIPE,input=raw,check=True).stdout
        with ThreadPoolExecutor(jobs)as pool:data=b''.join(pool.map(f,range(jobs)))
        (folder/'output').write_bytes(data)
        got=load(folder/'output')
        assert set(got)==chosen
        for i,r in got.items():assert r[4:]==base[i][4:],i
        print('Agreed on all retained vectors for',len(chosen),'graphs with',prog,flush=True)
