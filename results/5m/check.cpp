#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std; using I=int64_t;
struct Stats { I n=0,even=0,odd=0,coverbad=0,formula_bad=0,invariant_bad=0,dec=0,eq=0,inc=0,ops=0; };
int main(int argc,char**argv){
 int limit=argc>1?stoi(argv[1]):5000000; if(limit<3||limit>20000000)return 3;
 auto start=chrono::steady_clock::now();
 vector<bool> prime(limit+1,true);prime[0]=prime[1]=false;
 for(int p=2;p<=limit/p;p++)if(prime[p])for(int j=p*p;j<=limit;j+=p)prime[j]=false;
 vector<int> ps;for(int p=3;p<=limit;p+=2)if(prime[p])ps.push_back(p);
 int maxgap=0;for(size_t i=1;i<ps.size();i++)maxgap=max(maxgap,(ps[i]-ps[i-1])/2);
 if(2*I(maxgap)*I(ps.size()+1)>INT32_MAX)return 4;
 vector<int> r;r.reserve(ps.size());int S=0,last=3,bound=min(1000000,limit); bool covered=true; Stats b,t;
 ofstream csv("results.csv");csv<<"limit,last_prime,n,diagonals,even_inputs,odd_inputs,coverage_fail,actual_formula_fail,invariant_fail,decline,equal,grow,abs_updates,elapsed_s"<<endl;
 auto record=[&](){b.n++;b.even+=I(S)/2+1;b.odd+=I(S)+1-(I(S)/2+1);b.coverbad+=!covered;};
 auto write=[&](int limit,const Stats& a){csv<<limit<<','<<last<<','<<r.size()<<','<<a.n<<','<<a.even<<','<<a.odd<<','<<a.coverbad<<','<<a.formula_bad<<','<<a.invariant_bad<<','<<a.dec<<','<<a.eq<<','<<a.inc<<','<<a.ops<<','<<fixed<<setprecision(3)<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<endl;};
 auto save=[&](){ I tail=S;bool ok=true;for(int a:r){tail-=a;if(a>tail+1)ok=false;}if(tail!=0||ok!=covered)exit(5);
 ofstream f("checkpoint_"+to_string(bound)+".txt");f<<"# p n S coverage\n"<<last<<' '<<r.size()<<' '<<S<<' '<<covered<<'\n';for(int a:r)f<<a<<' ';f<<'\n';f.close();if(!f)exit(6);
 write(bound,b);t.n+=b.n;t.even+=b.even;t.odd+=b.odd;t.coverbad+=b.coverbad;t.formula_bad+=b.formula_bad;t.invariant_bad+=b.invariant_bad;t.dec+=b.dec;t.eq+=b.eq;t.inc+=b.inc;t.ops+=b.ops;b={};};
 record();for(size_t j=1;j<ps.size();j++){
 if(ps[j]>bound){save();bound=min(limit,bound+1000000);}
 int k=(ps[j]-last)/2,x=k,ns=k,largest=2*k;size_t n=r.size();
 // In-place update: read old r[i], overwrite with x_i, compute x_{i+1}.
 // Coverage iff prefix_before_i + 2*r_i <= S+1 for every element.
 for(size_t i=0;i<n;i++){int a=r[i];r[i]=x;x=abs(x-a);ns+=x;largest=max(largest,ns+x);}r.push_back(x);
 b.ops+=n;b.formula_bad+=x!=max(k-S,(k+S)%2);b.invariant_bad+=x>1;b.dec+=ns<S;b.eq+=ns==S;b.inc+=ns>S;
 S=ns;covered=largest<=S+1;last=ps[j];record();
 }
 save();write(-1,t);return t.coverbad||t.formula_bad||t.invariant_bad?2:0;
}
