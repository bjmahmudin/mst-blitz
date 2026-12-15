import sys
def main():
    data=sys.stdin.buffer.read()
    try:
        import numpy as np
        d=np.fromstring(data,dtype=np.int64,sep=' ')
        if d.size<2:return
        n,m=int(d[0]),int(d[1])
        e=d[2:2+3*m].reshape(-1,3)
        order=np.argsort(e[:,2],kind='stable')
        us=e[order,0].tolist();vs=e[order,1].tolist();ws=e[order,2].tolist()
    except ImportError:
        d=list(map(int,data.split()))
        if not d:return
        n,m=d[0],d[1]
        it=iter(d[2:2+3*m])
        edges=sorted((w,u,v) for u,v,w in zip(it,it,it))
        ws=[e[0] for e in edges];us=[e[1] for e in edges];vs=[e[2] for e in edges]
    parent=list(range(n));rank=bytearray(n)
    total=0;used=0
    for w,u,v in zip(ws,us,vs):
        ru=u
        while parent[ru]!=ru:
            parent[ru]=parent[parent[ru]];ru=parent[ru]
        rv=v
        while parent[rv]!=rv:
            parent[rv]=parent[parent[rv]];rv=parent[rv]
        if ru!=rv:
            if rank[ru]<rank[rv]:ru,rv=rv,ru
            parent[rv]=ru
            if rank[ru]==rank[rv]:rank[ru]+=1
            total+=w;used+=1
            if used==n-1:break
    sys.stdout.write(str(total if used==n-1 else -1))
main()
