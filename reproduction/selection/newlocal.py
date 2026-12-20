
from itertools import combinations as sub,combinations_with_replacement as multisets,product
def solve(t,d):
 r=7-t-sum(d)
 rows=[[7]]*t+sum(([[7^1<<i,1<<i]]*m for i,m in enumerate(d)),[])+[[1,2,4]]*r
 U=range(7)
 sol=[a for a in product(*rows)if min(sum(z>>i&1 for z in a)for i in range(3))>=4]
 sol.sort(key=lambda a:-sum(x.bit_count()for x in a))
 slots=[{}for _ in U]
 cap=[{x:3-x.bit_count()for x in row}for row in rows]
 calls=0
 def search():
    nonlocal calls
    calls+=1
    for a in sol:
       hits=[{u for u,k in slots[v].items() if k==a[u]}for v in U]
       if any(len(s)>3 for s in hits):continue
       if sum(len(h)>=3 for h in hits)>=2:continue
       active=set(U)
       while True:
           nxt={i for i in active if sum(i in hits[v]for v in active)>=2}
           if nxt==active:break
           active=nxt
       if active:continue
       break
    else:return True
    def attempt(edges):
        added=[];ans=False
        for u,v in edges:
            k=a[u]
            if u in slots[v]:
                if slots[v][u]!=k:break
                continue
            if not cap[u][k]:break
            slots[v][u]=k;cap[u][k]-=1;added.append((u,v))
        else:ans=search()
        for u,v in added:cap[u][a[u]]+=1;del slots[v][u]
        return ans
    for v in U:
        js=[u for u in U if v!=u and u not in slots[v] and cap[u][a[u]]]
        for q in sub(js,4-len(hits[v])):
            if attempt([(u,v)for u in q]):return True
    for v,w in sub(U,2):
        for vs in sub([i for i in U if i!=v and i not in slots[v] and cap[i][a[i]]],3-len(hits[v])):
            for ws in sub([i for i in U if i!=w and i not in slots[w] and cap[i][a[i]]],3-len(hits[w])):
                if attempt([(u,v)for u in vs]+[(u,w)for u in ws]):return True
    for k in (3,4):
        for S in sub([i for i in U if a[i].bit_count()==1],k):
            for adj in product(*(list(sub([v for v in S if i!=v],2))for i in S)):
                if attempt([(i,v)for i,row in zip(S,adj)for v in row]):return True
    return False
 ans=search()
 print(t,d,r,len(sol),calls,ans,flush=True)
 assert not ans
for t in [3,2,4,5,6,7]:
 for c,b,a in multisets(range(8),3):
    if t+a+b+c>7 or t==2 and a==0:continue
    solve(t,(a,b,c))
