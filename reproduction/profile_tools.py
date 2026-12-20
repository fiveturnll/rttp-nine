def load(f):
    lines=[list(map(int,s.split())) for s in open(f)]
    out={r[0]:r[1:] for r in lines}
    assert len(lines)==len(out)
    return out
def dump(f,table):
    with open(f,'w') as out:
        for i,y in sorted(table.items()):print(i,*y,file=out)

def increments(lib,src):
    candidates={}
    for i,v in lib.items():
        r=set()
        if i in src and src[i][0]!=src[i][4]:
            ok=src[i][5:]
            for m in v[8:]:
                if m in ok:continue
                for z in range(7):
                    if (m>>(7+z))&1:continue
                    a=m|(1<<(z+(7 if (m>>z)&1 else 0)))
                    if not any(a&w==w for w in ok):r.add(a)
        candidates[i]=[0]*7+[len(r)]+sorted(r)
    return candidates

def combine(lib,src,lifted):
    result={}
    for i in lib:
        r=[]
        need=int(i in src and src[i][0]!=src[i][4])
        if need:
            r=src[i][5:]+lifted.get(i,[])[5:]
            if not r:print('No bound for graph',i)
        result[i]=[0,need]+[0]*5+[len(r)]+r
    return result
