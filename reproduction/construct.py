"""Build an actual projection for one input. Rows may be written as in example.json.
Usage: python3 construct.py example.json 9 > schedule.json
An optional fourth argument limits the number of prefixes on which to also try
the tenth team's actual trips. Failure of those extra attempts proves nothing.
"""
from functools import lru_cache
from itertools import combinations,product,permutations,groupby
import sys,json
from pathlib import Path
assert __debug__
V=tuple(range(10))
def cuts(rows,x):
    for y,z in combinations([u for u in V if u!=x],2):
        H=(x,y,z);U=tuple(v for v in V if v not in H)
        for a in product(*[[t for t in rows[u] if set(H).intersection(t)]for u in U]):
            T=dict(zip(U,a))
            j=[sum(v in t for t in a)for v in V]
            if min(j[v]for v in H)<4 or sum(max(0,j[v]-2) for v in U)>1:continue
            S=set(U)
            while S:
                s={v for v in S if len(S.intersection(T[v]))>=2}
                if s==S:break
                S=s
            if not S:yield H,U,T,j
def order(rows,x=9,extra=0):
    assert x in V and len(rows)==10
    for v,row in enumerate(rows):
        lengths=sorted(map(len,row))
        assert lengths==[3]*3 or v==x and lengths==[2,2,2,3]
        assert sorted(w for t in row for w in t)==[i for i in V if i!=v]
    H,U,T,j=next(cuts(rows,x))
    A=[(u,t)for u in U for t in rows[u] if t!=T[u]]
    full=(1<<len(A))-1
    dep=[sum(1<<i for i,(u,t)in enumerate(A)if u==v)for v in V]
    early=[sum(1<<i for i,(u,t)in enumerate(A)if v in t)for v in V]
    empty=not sum(j[v]for v in U)
    cap=[3 if v in H or empty and v==U[0] else min(2,3-j[v])for v in V]
    def suffix(h,whole):
        active=H if whole else H[1:]
        events=list(T.items())+[(u,t)for u in active for t in rows[u]]
        if not whole:events.append((x,tuple(v for v in V if v!=x)))
        owners=[sum(1<<i for i,(u,t)in enumerate(events) if u==v)for v in V]
        hit=[sum(1<<i for i,(u,t)in enumerate(events) if v in t)for v in V]
        @lru_cache(None)
        def walk(left,g):
            if not left:return ()
            avail=left;urgent=0
            for v in U:
                if left&owners[v]:
                    p=(hit[v]&~left).bit_count()
                    if p+h[v]>3:return
                    if p+h[v]==3:avail&=~hit[v];urgent|=owners[v]
                    if p<j[v] or not h[v]+p:avail&=~owners[v]
            for k,v in enumerate(active):
                if g[k]==3:avail&=~hit[v];urgent|=owners[v]
                if g[k]==0 and owners[v]&~left:avail&=~owners[v]
            while avail:
                r=((urgent&avail)or avail)
                i=(r&-r).bit_length()-1
                avail^=1<<i;u,t=events[i]
                nxt=tuple(0 if v==u else g[k]+(v in t)for k,v in enumerate(active))
                a=walk(left^(1<<i),nxt)
                if a is not None:return ((u,t),)+a
        ans=walk((1<<len(events))-1,tuple(h[v]for v in active))
        walk.cache_clear()
        return ans
    budget=extra
    best=None;visited=set();pref=[]
    def dfs(left,h):
        nonlocal best,budget
        key=left,h
        if key in visited:return False
        visited.add(key)
        if not left:
            if budget:
                budget-=1
                t=suffix(h,True)
                if t is not None:best=(True,tuple(pref)+t);return True
            if best is None:
                t=suffix(h,False)
                if t is not None:best=(False,tuple(pref)+t)
            return best is not None and not budget
        for i in sorted((q for q in range(14)if left>>q&1),key=lambda q:-h[A[q][0]]):
            u,t=A[i]
            if dep[u]&~left and not h[u]:continue
            if (early[u]&left).bit_count()>cap[u]+3*int(not (dep[u]&~left)):continue
            g=list(h);g[u]=0
            new=left^(1<<i)
            for v in t:g[v]+=1
            if any(g[v]>(3 if new&dep[v] else cap[v])for v in t):continue
            pref.append((u,t))
            if dfs(new,tuple(g)):return True
            pref.pop()
        return False
    dfs(full,(0,)*10)
    if best is None:raise RuntimeError("No witness for this input. Inspect the supplied rows and cut.")
    whole,word=best
    games=[]
    for k,(u,t) in enumerate(word):
        prev=next((v for v,b in word[:k][::-1]if u==v or u in b),-1)
        after=next((v for v,b in word[k+1:]if u==v or u in b),-1)
        if not whole and u==x:
            route=sum((tuple(q)for q in rows[x]),())
        else:route=next(w for w in (t,t[::-1]) if w[0]!=prev and w[-1]!=after)
        games.extend((u,v)for v in route)
    assert sorted(games)==list(permutations(V,2))
    histories=[]
    for v in V:
        a=[(int(v==i),j if v==i else i) for i,j in games if v in (i,j)]
        good=all(y[1]!=z[1]for y,z in zip(a,a[1:])) and max(len(list(g))for k,g in groupby(a,key=lambda r:r[0]))<=3
        if v!=x or whole:assert good
        histories.append(dict(team=v,legal=good,home_away=''.join('A'if u else 'H'for u,q in a)))
    return dict(status='all_ten'if whole else 'nine_only',H=H,marker=None if whole else x,T=T,events=word,games_away_home=games,histories=histories)
if __name__=='__main__':
    r=json.loads(Path(sys.argv[1]).read_text())
    x=int(sys.argv[2]) if len(sys.argv)>=3 else 9
    budget=int(sys.argv[3]) if len(sys.argv)>=4 else 0
    assert budget>=0
    print(json.dumps(order(r['trips']if isinstance(r,dict)else r,x,budget),indent=1))
