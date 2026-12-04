#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <vector>
#include <immintrin.h>
#include <cassert>
#include <string>
#include <filesystem>
#include "kernels.hpp"
using namespace std; using I=int64_t;
struct Stats { I n=0,even=0,odd=0,coverbad=0,formula_bad=0,invariant_bad=0,dec=0,eq=0,inc=0,ops=0; };
int main(int argc,char**argv){
 int limit=argc>1?stoi(argv[1]):5000000; if(limit<3||limit>500000000)return 3;
 int mode=argc>2?stoi(argv[2]):512; int threads=argc>3?stoi(argv[3]):1; int interval=argc>4?stoi(argv[4]):1000000; string resume=argc>5?argv[5]:""; if(threads<1||threads>64||interval<1000||(mode!=64&&mode!=256&&mode!=512))return 3;
 auto start=chrono::steady_clock::now();
 vector<bool> prime(limit+1,true);prime[0]=prime[1]=false;
 for(int p=2;p<=limit/p;p++)if(prime[p])for(int j=p*p;j<=limit;j+=p)prime[j]=false;
 vector<int> ps;for(int p=3;p<=limit;p+=2)if(prime[p])ps.push_back(p);
 
 
 vector<int> head, nexthead; size_t n=0;
 vector<uint64_t> bits((ps.size()+63)/64), out(bits.size());
 auto get=[&](size_t i)->int{return i<head.size()?head[i]:(bits[i/64]>>(i%64))&1;};
#ifdef VERIFY_EACH
 vector<int> ref;
#endif
 I S=0; int last=3,bound=min(interval,limit); bool covered=true; Stats b,t; size_t startj=1;
 if(!resume.empty()){
#ifdef VERIFY_EACH
  return 7; // independent scalar reference must start at 3
#endif
  ifstream f(resume,ios::binary);char magic[4];uint64_t pp,nn,ss,hh;uint8_t cc;f.read(magic,4);f.read((char*)&pp,8);f.read((char*)&nn,8);f.read((char*)&ss,8);f.read((char*)&hh,8);f.read((char*)&cc,1);
  if(!f||string(magic,4)!="GIL1"||hh>nn||nn>=ps.size()||pp!=uint64_t(ps[nn])||cc>1)return 7;
  n=nn;last=pp;S=ss;covered=cc;head.resize(hh);for(auto& a:head){uint32_t q;f.read((char*)&q,4);if(q>INT32_MAX)return 7;a=q;}
  for(size_t i=hh;i<n;i+=8){uint8_t v=0;f.read((char*)&v,1);for(size_t j=0;j<8&&i+j<n;++j)if((v>>j)&1)bits[(i+j)/64]|=uint64_t(1)<<((i+j)%64);}
  if(!f||f.peek()!=EOF)return 7; I tail=S;bool ok=true;for(size_t i=0;i<n;++i){int v=get(i);tail-=v;if(v>tail+1)ok=false;}if(tail!=0||ok!=covered||(!head.empty()&&head.back()<=1))return 7;
  startj=n+1;bound=min(limit,((last/interval)+1)*interval);if(startj>=ps.size())return 7;
 }
 ofstream csv("results.csv");csv<<"limit,last_prime,n,diagonals,even_inputs,odd_inputs,coverage_fail,actual_formula_fail,invariant_fail,decline,equal,grow,abs_updates,elapsed_s"<<endl;
 auto record=[&](){b.n++;b.even+=I(S)/2+1;b.odd+=I(S)+1-(I(S)/2+1);b.coverbad+=!covered;};
 auto write=[&](int limit,const Stats& a){csv<<limit<<','<<last<<','<<n<<','<<a.n<<','<<a.even<<','<<a.odd<<','<<a.coverbad<<','<<a.formula_bad<<','<<a.invariant_bad<<','<<a.dec<<','<<a.eq<<','<<a.inc<<','<<a.ops<<','<<fixed<<setprecision(3)<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<endl;};
 auto save=[&](){ I tail=S;bool ok=true;for(size_t i=0;i<n;i++){int a=get(i);tail-=a;if(a>tail+1)ok=false;}if(tail!=0||ok!=covered)exit(5);
 string path="checkpoint_"+to_string(bound)+".gil";ofstream f(path+".tmp",ios::binary);uint64_t pp=last,nn=n,ss=S,hh=head.size();uint8_t cc=covered;f.write("GIL1",4);f.write((char*)&pp,8);f.write((char*)&nn,8);f.write((char*)&ss,8);f.write((char*)&hh,8);f.write((char*)&cc,1);for(int a:head){uint32_t v=a;f.write((char*)&v,4);}for(size_t i=hh;i<n;i+=8){uint8_t v=0;for(size_t j=0;j<8&&i+j<n;++j)v|=get(i+j)<<j;f.write((char*)&v,1);}f.close();if(!f)exit(6);filesystem::rename(path+".tmp",path);
 write(bound,b);t.n+=b.n;t.even+=b.even;t.odd+=b.odd;t.coverbad+=b.coverbad;t.formula_bad+=b.formula_bad;t.invariant_bad+=b.invariant_bad;t.dec+=b.dec;t.eq+=b.eq;t.inc+=b.inc;t.ops+=b.ops;b={};};
 if(resume.empty())record();for(size_t j=startj;j<ps.size();j++){
 if(ps[j]>bound){save();bound=min(limit,bound+interval);}
 int k=(ps[j]-last)/2,x=k; I ns=0,largest=0; size_t i=0, nh=0;
 nexthead.clear();
 auto emit=[&](size_t idx,int v,bool keep){
   uint64_t mask=uint64_t(1)<<(idx%64); auto &w=out[idx/64];
   if(v&1) w|=mask; else w&=~mask;
   if(keep){nexthead.push_back(v);if(v>1)nh=idx+1;}
   largest=max(largest,ns+2*I(v)); ns+=v;
 };
 // Exact scalar recurrence until both the incoming state and all remaining old values are binary.
 for(;i<n && (i<head.size() || x>1);++i){int a=get(i);emit(i,x,true);x=abs(x-a);}
 // For binary values absolute difference is XOR. Prefix XOR of 64 input bits is a carryless multiply by all ones.
 // Process partial binary words exactly, without per-bit recurrence.
 auto partial=[&](size_t len){
   size_t off=i%64; uint64_t mask=len==64?~uint64_t(0):(uint64_t(1)<<len)-1;
   uint64_t a=(bits[i/64]>>off)&mask;
   uint64_t y=(uint64_t)_mm_cvtsi128_si64(_mm_clmulepi64_si128(_mm_set_epi64x(0,a),_mm_set_epi64x(0,-1),0));
   if(x)y=~y;
   uint64_t v=((y<<1)|uint64_t(x))&mask;uint64_t &w=out[i/64];w=(w&~(mask<<off))|(v<<off);
   ns+=__builtin_popcountll(v);x=(y>>(len-1))&1;i+=len;
 };
 if(i<n && i%64)partial(min(n-i,64-i%64));
 size_t words=(n-i)/64;
 if(words){auto r=threads>1?bin_parallel(bits.data()+i/64,out.data()+i/64,words,x,threads):mode==512?bin512(bits.data()+i/64,out.data()+i/64,words,x):mode==256?bin256(bits.data()+i/64,out.data()+i/64,words,x):bin64(bits.data()+i/64,out.data()+i/64,words,x);ns+=r.sum;x=r.carry;i+=words*64;}
 if(i<n)partial(n-i);
 // If the scalar stage consumed the entire diagonal, the final element can still be nonbinary.
 if(x>1){assert(nexthead.size()==n);emit(n,x,true);}else emit(n,x,false);
 nexthead.resize(nh); head.swap(nexthead); bits.swap(out);
 b.ops+=n;b.formula_bad+=x!=max(k-S,(k+S)%2);b.invariant_bad+=x>1;b.dec+=ns<S;b.eq+=ns==S;b.inc+=ns>S;
 ++n;
#ifdef VERIFY_EACH
 int v=k; for(auto &a:ref){int old=a;a=v;v=abs(v-old);}ref.push_back(v);
 I refsum=0;for(size_t z=0;z<n;z++){assert(get(z)==ref[z]);refsum+=ref[z];}assert(refsum==ns);
 I reftail=refsum;bool refcover=true;for(int a:ref){reftail-=a;if(a>reftail+1)refcover=false;}assert(refcover==(largest<=ns+1));
#endif
 S=ns;covered=largest<=S+1;last=ps[j];record();
 }
 save();write(-1,t);return t.coverbad||t.formula_bad||t.invariant_bad?2:0;
}
