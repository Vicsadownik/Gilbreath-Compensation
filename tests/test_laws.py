"""Independent integer arithmetic tests, no AG and no external dependencies."""
from itertools import product

def coverage(r):
    s=0
    for a in reversed(r):
        if a>s+1: return False
        s+=a
    return True

def step(r,k):
    x=[k]
    for a in r: x.append(abs(x[-1]-a))
    return x

def check(r,k):
    s=sum(r); x=step(r,k); f=x[-1]; n=len(r)
    w=sum(i*a for i,a in enumerate(r)); delta=sum(x)-s
    if coverage(r):
        assert f==max(k-s,(k+s)%2)
        assert (f>=2)==(delta>=2*(n+1)+w)
        if f<=1: assert delta<=n+1+w
        else: assert delta==(n+1)*(k-s)+w
    return f==max(k-s,(k+s)%2)

def main():
    rows=inputs=0
    for n in range(6):
        for r in product(range(5),repeat=n):
            good=True
            for k in range(sum(r)+4):
                good=check(r,k) and good; inputs+=1
            assert good==coverage(r)
            rows+=1
    p=[True]*10001; p[0]=p[1]=False
    for i in range(2,101):
        if p[i]:
            for j in range(i*i,len(p),i): p[j]=False
    r=[]; last=3; count=0
    for q in range(5,len(p),2):
        if p[q]:
            assert coverage(r)
            k=(q-last)//2; assert check(r,k)
            r=step(r,k); assert coverage(r) and r[-1]<=1
            last=q; count+=1
    print(f'{rows} arbitrary rows; {inputs} input cases; {count} consecutive-prime transitions; zero discrepancies.')
if __name__=='__main__': main()
