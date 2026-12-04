#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <vector>
#include <stdexcept>
#include <filesystem>
#include <string>
#include <climits>
#include "kernels.hpp"
using namespace std; using U=uint64_t; using I=int64_t;
struct State {
 U p=3,n=0,S=0,cap=0; vector<int> h,nh; vector<U> b,o;
 size_t stored() const {return cap?min(n,cap):n;}
 int get(size_t i) const {return i<h.size()?h[i]:int((b[i/64]>>(i%64))&1);}
 void resize(size_t m){size_t w=(m+63)/64; b.resize(w);o.resize(w);}
 void save(const string &path){if(path=="-")return;ofstream f(path+".tmp",ios::binary);U hh=h.size();uint8_t yes=1;f.write(cap?"GIP1":"GIL1",4);for(U v:{p,n,S,hh})f.write((char*)&v,8);f.write((char*)&yes,1);if(cap)f.write((char*)&cap,8);for(int a:h){uint32_t v=a;f.write((char*)&v,4);}for(size_t i=h.size();i<stored();i+=8){uint8_t v=0;for(size_t j=0;j<8&&i+j<stored();j++)v|=get(i+j)<<j;f.write((char*)&v,1);}f.close();if(!f)throw runtime_error("checkpoint write");filesystem::rename(path+".tmp",path);}
 void load(const string &path){ifstream f(path,ios::binary);char magic[4];U hh,ss,oldcap=0;uint8_t ok;f.read(magic,4);for(U* v:{&p,&n,&ss,&hh})f.read((char*)v,8);f.read((char*)&ok,1);string m(magic,4);if(m=="GIP1")f.read((char*)&oldcap,8);else if(m!="GIL1")throw runtime_error("bad magic");if(!f||ok!=1||(oldcap&&oldcap!=cap)||hh>n||(cap&&hh>cap))throw runtime_error("bad checkpoint");size_t oldn=oldcap?min(n,oldcap):n;resize(stored());h.resize(hh);for(int &a:h){uint32_t v;f.read((char*)&v,4);if(v>INT_MAX)throw runtime_error("bad element");a=v;}for(size_t i=hh;i<oldn;i+=8){uint8_t v=0;f.read((char*)&v,1);for(size_t j=0;j<8&&i+j<stored();j++)if((v>>j)&1)b[(i+j)/64]|=U(1)<<((i+j)%64);}if(!f||f.peek()!=EOF)throw runtime_error("bad checkpoint length");U mx=0;S=0;for(size_t i=0;i<stored();i++){U v=get(i);if(v>1)mx=max(mx,S+2*v);S+=v;}if(mx>S+1||((!cap||oldcap||n<=cap)&&S!=ss)||(!h.empty()&&h.back()<=1)||(!cap&&n&&get(n-1)>1))throw runtime_error("checkpoint validation");}
 void step(U q){if(q<=p||(q-p)%2||(q-p)/2>INT_MAX)throw runtime_error("bad gap");int k=(q-p)/2,x=k;size_t m=stored(),newm=cap?min(n+1,cap):n+1;resize(newm);U ns=0,largest=0;size_t i=0,hh=0;nh.clear();
  auto emit=[&](size_t j,int v,bool keep){U mask=U(1)<<(j%64);auto &w=o[j/64];if(v&1)w|=mask;else w&=~mask;if(keep){nh.push_back(v);if(v>1)hh=j+1;}if(v>1)largest=max(largest,ns+2*U(v));ns+=v;};
  for(;i<m&&(i<h.size()||x>1||i%64);i++){int a=get(i);emit(i,x,true);x=abs(x-a);}
  size_t words=(m-i)/64;if(words){auto r=bin512(b.data()+i/64,o.data()+i/64,words,x);ns+=r.sum;x=r.carry;i+=words*64;}
  for(;i<m;i++){int a=get(i);emit(i,x,true);x=abs(x-a);}
  if(newm>m)emit(m,x,true);
  // In prefix mode a binary carry at the cutoff certifies every omitted output is binary,
  // because every omitted input was binary. For an explicit row, x is the actual residual.
  if(x>1)throw runtime_error("nonbinary residual/cutoff");
  if(largest>ns+1)throw runtime_error("coverage not certified");
  if(U(k)>S+1)throw runtime_error("gap bound not certified");
  if(n==m && (!cap||n<cap) && x!=max(I(k)-I(S),I((U(k)+S)&1)))throw runtime_error("formula discrepancy");
  nh.resize(hh);h.swap(nh);b.swap(o);S=ns;p=q;n++;
 }
};
int main(int argc,char**argv){State s;string save="latest.gil";try{if(argc<2){cerr<<"usage: minimal LIMIT [PREFIX_BITS=0] [RESUME=-] [SAVE=latest.gil] [REPORT_EVERY=10000000]\n";return 3;}U limit=stoull(argv[1]);s.cap=argc>2?stoull(argv[2]):0;string resume=argc>3?argv[3]:"-";save=argc>4?argv[4]:"latest.gil";U interval=argc>5?stoull(argv[5]):10000000;if(limit<3||limit>1000000000000000ULL||!interval||(s.cap&&s.cap%64))return 3;auto t=chrono::steady_clock::now();if(resume!="-")s.load(resume);if(s.p>limit)return 3;U start=s.n;auto report=[&](bool final){double sec=chrono::duration<double>(chrono::steady_clock::now()-t).count();cout<<(final?"FINAL":"PROGRESS")<<","<<s.p<<","<<s.n<<","<<s.n-start<<","<<s.stored()<<","<<s.S<<","<<fixed<<setprecision(6)<<sec<<",0\n"<<flush;s.save(save);};cout<<"mode="<<(s.cap?"prefix_certificate":"full_diagonal")<<",cap="<<s.cap<<",start_prime="<<s.p<<"\nkind,prime,n,checked,stored,sum_or_lower_bound,seconds,errors\n"<<flush;
 U root=sqrtl((long double)limit);while((root+1)<=limit/(root+1))root++;while(root>limit/root)root--;vector<bool> is(root+1,true);vector<uint32_t> base;for(U i=3;i<=root;i+=2)if(is[i]){base.push_back(i);if(i<=root/i)for(U j=i*i;j<=root;j+=2*i)is[j]=false;}
 const U B=1<<20;vector<uint8_t> mark(B);U next=(s.p/interval+1)*interval;for(U lo=s.p+2;lo<=limit;){U cnt=min(B,(limit-lo)/2+1),hi=lo+2*(cnt-1);fill(mark.begin(),mark.begin()+cnt,0);for(U p:base){if(p>hi/p)break;U a=max(p*p,((lo+p-1)/p)*p);if(!(a&1))a+=p;for(U j=(a-lo)/2;j<cnt;j+=p)mark[j]=1;}for(U j=0;j<cnt;j++)if(!mark[j]){U q=lo+2*j;if(q>next){report(false);while(q>next)next+=interval;}s.step(q);}lo=hi+2;}report(true);return 0;
 }catch(const exception &e){cerr<<"STOP last certified prime="<<s.p<<" n="<<s.n<<": "<<e.what()<<"\n";return 2;}}
