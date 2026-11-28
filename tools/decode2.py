import os
import sys,re,collections
us=lambda u:u*26.35
events=[]  # (t, bits)
frames=[];cur=[];ct=None
def flush():
    global cur,ct
    if cur and ct is not None: frames.append((ct,cur))
    cur=[]
for l in open(sys.argv[1],encoding='utf-8',errors='replace'):
    l=re.sub(r'\x1b\[[0-9;]*m','',l)
    m=re.match(r'T([\d.]+) ',l); t=float(m.group(1)) if m else None
    if 'pronto:231' in l: flush(); ct=t
    m=re.search(r'pronto:239\]: (.*)',l)
    if m: cur+=[int(x,16) for x in m.group(1).split()]
flush()
for t,fr in frames:
    d=[us(x) for x in fr[4:-1]]
    if len(d)<40: continue
    for ph in (0,1):
        bits='';ok=True
        for i in range(ph,len(d)-1,2):
            a,b=d[i],d[i+1]
            if 200<a<480 and 560<b<860: bits+='0'
            elif 560<a<860 and 200<b<480: bits+='1'
            else: ok=False;break
        if ok and len(bits)>=24: events.append((t,bits)); break
# group by gap > 1.5s
groups=[];
for t,b in events:
    if groups and t-groups[-1][-1][0]<1.5: groups[-1].append((t,b))
    else: groups.append([(t,b)])
t0=events[0][0] if events else 0
for i,g in enumerate(groups,1):
    c=collections.Counter(b for _,b in g)
    print(f"#{i} t={g[0][0]-t0:5.1f}s frames={len(g)} :", ' | '.join(f"{n}x {b}" for b,n in c.most_common(3)))
