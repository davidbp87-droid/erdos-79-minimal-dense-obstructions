import itertools,sys
def girth(v,edges):
    adj={i:set() for i in range(v)}
    for a,b in edges: adj[a].add(b);adj[b].add(a)
    best=99
    for s in range(v):
        dist={s:0};par={s:-1};q=[s]
        for u in q:
            for w in adj[u]:
                if w not in dist: dist[w]=dist[u]+1;par[w]=u;q.append(w)
                elif par[u]!=w and par[w]!=u: best=min(best,dist[u]+dist[w]+1)
    return best
def is_obstruction(v,edges):
    if len(edges)!=2*v-2: return False
    deg=[0]*v
    for a,b in edges: deg[a]+=1;deg[b]+=1
    if min(deg)<3: return False
    es=set(edges)
    for mask in range(1<<v):
        s=bin(mask).count('1')
        if 2<=s<v:
            inside=sum(1 for a,b in es if mask>>a&1 and mask>>b&1)
            if inside>2*s-3: return False
    return True
def count(v):
    edges=[(i,j) for i in range(v) for j in range(i+1,v)]
    cnt=0;g={}
    for comb in itertools.combinations(edges,2*v-2):
        if is_obstruction(v,list(comb)):
            cnt+=1;gg=girth(v,list(comb));g[gg]=g.get(gg,0)+1
    return cnt,g
expected={4:(1,{3:1}),5:(15,{3:15}),6:(537,{3:537}),7:(30275,{3:30240,4:35})}
for v in range(4,8):
    got=count(v);print(v,got);assert got==expected[v],(v,got)
# negative controls
K4=[(i,j) for i in range(4) for j in range(i+1,4)]
assert is_obstruction(4,K4)
assert not is_obstruction(4,K4[:-1])          # too few edges
assert not is_obstruction(5,K4+[(0,4),(1,4),(2,4)])  # dense K4 subset / wrong count check below
dense=[(0,1),(0,2),(0,3),(1,2),(1,3),(2,3),(0,4),(1,4)]  # v=5,e=8 but K4 on 0..3
assert not is_obstruction(5,dense)
assert girth(4,K4)==3
print("VERIFY PASS (v<=7 independent; v=8 by two C enumerators in run.sh)")
