import sys
input=sys.stdin.readline
t=int(input())
for _ in range(t):
    n,k,x=map(int,input().split())
    a=list(map(int,input().split()))
    b=list(map(int,input().split()))
    a=[-1]+a
    b=[-1]+b
    LOG=20
    dp=[[-1]*(LOG) for _ in range(n+1)]
    for i in range(1,n+1):
        dp[i][0]=a[i]
    for j in range(1,LOG):
        for i in range(1,n+1):
            if dp[i][j-1]!=-1:
                dp[i][j]=dp[dp[i][j-1]][j-1]
    def jump(x,steps):
        for bit in range(LOG):
            if steps&(1<<bit):
                if x==-1:
                    return -1
                x=dp[x][bit]
                if x==-1:
                    return -1
        return x
    curr=x
    escaped=False
    for i in range(1,k+1):
        steps=k-i+1
        y=jump(curr,steps)
        if y==-1:
            print("YES")
            escaped=True
            break
        curr=b[y]
    if not escaped:
        print("NO")
