"""Direct small certificate. No solver, random choices, external packages or input parameters."""
import json,sys
from itertools import permutations,product,groupby
from pathlib import Path
assert __debug__
V=tuple(range(10));U=V[:7];H=V[7:]
second=len(sys.argv)>1
d=json.loads(Path(__file__).with_name('example2.json' if second else 'example.json').read_text())
rows=d['trips'];T=d['T']
for i,row in enumerate(rows):
    assert len(row)==3 and all(len(t)==3 for t in row)
    assert sorted(sum(row,[]))==[v for v in V if v!=i]
    if i<7:assert T[i]==row[2]and set(T[i])&set(H)
j=[sum(v in t for t in T) for v in V]
assert j==d['j'] and min(j[7:])>=4 and max(j[:7])<=3 and j[:7].count(3)<=1
S=set(U)
while S:
    S1={v for v in S if len(S.intersection(T[v]))>=2}
    assert S1!=S
    S=S1
def start(word):
    assert len(word)==14
    for i in V:assert sorted(t for a,t in word if a==i)==(sorted(rows[i][:2])if i in U else [])
    h=[0]*10;done=set()
    for u,t in word:
        assert u not in done or h[u]>=1
        h[u]=0;done.add(u)
        for v in t:h[v]+=1
        assert max(h)<=3
    assert max(h[:7])<=2 and all(j[i]+h[i]<=3 for i in U)
    return h
h=start(d['original']);assert h==d['h']
assert start(d['changed'])==d['h2']
# Replay the projected histories. A marker travels once to all other teams.
# Its row can instead be concatenated from its three given trips.
def check(word,marked):
    for u in V:
        legs=[t for i,t in word if i==u]
        if u in marked:
            assert legs==[[v for v in V if v!=u]]
        else:assert sorted(legs)==sorted(rows[u])
    games=[];hist=[[]for u in V]
    for r,(i,t) in enumerate(word):
        before=next((v for v,b in word[:r][::-1]if i in b or i==v),-1)
        after=next((v for v,b in word[r+1:]if i in b or i==v),-1)
        a=t if i in marked else next(w for w in (t,t[::-1]) if w[0]!=before and w[-1]!=after)
        for v in a:
            hist[i].append((1,v));hist[v].append((0,i));games.append([i,v])
    assert sorted(map(tuple,games))==list(permutations(V,2))
    for i in V:
        if i in marked:continue
        a=hist[i];assert len(a)==18
        assert all(u[1]!=v[1]for u,v in zip(a,a[1:]))
        assert max(len(list(g)) for _,g in groupby(a,lambda t:t[0]))<=3
    return games
def marker(v):return [v,[i for i in V if i!=v]]
word=d['original'].copy();r=0
for v,e in d['seven']:
    assert r<=e<=3
    while r<e:word.append(marker(H[r]));r+=1
    word.append([v,T[v]])
while r<3:word.append(marker(H[r]));r+=1
check(word,H)
for x,tail in zip(H,d['nine']):
    check(d['original']+tail,[x])
    for v in U:
        p=sum(v in t for i,t in tail[:next(r for r,(i,t) in enumerate(tail) if i==v)])
        assert max(j[v],1)<=p<=3-h[v]
print('One prefix passes seven and each of the three nine-team tests.')
# In each remaining team's first trip choose the indicated zero-based row index.
groups={
   '789':'022 122 202 210 211 212 222',
   '2789':'011 101 110 111 112 121',
   '02789':'001 010 012 021',
   '3789':'200 201 220',
   '189':'002 102',
   '36789':'120 221',
   '13789':'100',
   '345789':'000',
   '346789':'020',
}
if second:
    groups={'789':'201 210 211 212 221','0789':'002 012 022 102 202',
            '679':'101 111 121','189':'020 120 220','89':'122 222',
            '378':'010 011','0378':'000 001','4679':'100 110',
            '1789':'021','6789':'112'}
tested=set()
for ss,qs in groups.items():
    S=tuple(map(int,ss))
    for q in qs.split():
        assert q not in tested;tested.add(q)
        first=T+[rows[i][int(q[i-7])]for i in H]
        excess=[h[v]+sum(v in first[i]for i in S)-3 for v in S]
        assert min(excess)>=1
assert tested==set(''.join(q)for q in product('012',repeat=3))-({'200'}if second else set())
print('Blocked first choices',len(tested))
# Extra independent one-pass test for a nonempty residual core.
def core(s,first):
    while True:
        r={v for v in s if h[v]+sum(v in first[i]for i in s)>3}
        if s==r:return r
        s=r
for q in product(range(3),repeat=3):
    first=T+[rows[i][q[i-7]] for i in H]
    assert bool(core(set(V),first))==(not second or q!=(2,0,0))
    if not core(set(V),first):
        prior=[]
        for v in (9,8,7,0,4,6,2,5,1,3):
            assert h[v]+sum(v in first[i]for i in prior)<=3
            prior.append(v)
if second:
    # Check infeasibility even when ignoring every lower bound and every
    # terminal condition after the last departure of a member of U.
    from functools import lru_cache
    events=list(enumerate(T))+[(u,t)for u in H for t in rows[u]]
    @lru_cache(None)
    def go(mask,g):
        if mask==65535:return True
        for k,(u,t) in enumerate(events):
            if mask>>k&1:continue
            if any(v in U and not (mask>>v&1) and
                   h[v]+sum(v in a for i,(w,a) in enumerate(events) if mask>>i&1)>=3
                   for v in t):continue
            gg=tuple(0 if u==v else g[v-7]+(v in t)for v in H)
            if max(gg)<=3 and go(mask|1<<k,gg):return True
        return False
    assert not go(0,tuple(h[7:]))
    print('No extension even after relaxing all lower bounds. States',go.cache_info().currsize)
games=check(d['changed']+d['completion'],[])
assert games==d['games']
# In the unit metric each away fixture requires a unit move, plus one return per run.
assert sum(9+len(t)for t in rows)==120
print('With the same trips and a changed prefix, all 90 games pass. Unit metric cost 120 equals ILB.')
