#pragma once
#include <immintrin.h>
#include <cstdint>
#include <algorithm>
#include <omp.h>
struct BinResult { uint64_t sum; int carry; };
inline BinResult bin64(const uint64_t* a,uint64_t* b,size_t n,int x){
 uint64_t sum=0; for(size_t i=0;i<n;++i){uint64_t y=(uint64_t)_mm_cvtsi128_si64(_mm_clmulepi64_si128(_mm_set_epi64x(0,a[i]),_mm_set_epi64x(0,-1),0)); if(x)y=~y; uint64_t v=(y<<1)|uint64_t(x);b[i]=v;sum+=__builtin_popcountll(v);x=y>>63;}return {sum,x};}
inline unsigned prefix_mask(unsigned p){p^=p<<1;p^=p<<2;p^=p<<4;return p;}
inline BinResult bin256(const uint64_t* a,uint64_t* b,size_t n,int x){
 size_t i=0;uint64_t sum=0; __m256i sums=_mm256_setzero_si256(),one=_mm256_set1_epi64x(1),ones=_mm256_set1_epi64x(-1);
 for(;i+4<=n;i+=4){auto v=_mm256_loadu_si256((const __m256i*)(a+i));auto l=_mm256_clmulepi64_epi128(v,ones,0x00);auto h=_mm256_clmulepi64_epi128(v,ones,0x11);auto y=_mm256_blend_epi32(l,_mm256_slli_si256(h,8),0xcc);unsigned p=prefix_mask(_mm256_movemask_pd(_mm256_castsi256_pd(y)));unsigned m=((p<<1) ^ (x?15u:0u))&15u;x=((p>>3)&1)^x;
 auto carry=_mm256_maskz_set1_epi64(m,1);y=_mm256_mask_xor_epi64(y,m,y,ones);auto out=_mm256_or_si256(_mm256_slli_epi64(y,1),carry);_mm256_storeu_si256((__m256i*)(b+i),out);sums=_mm256_add_epi64(sums,_mm256_popcnt_epi64(out));}
 alignas(32) uint64_t z[4];_mm256_store_si256((__m256i*)z,sums);for(auto t:z)sum+=t;auto r=bin64(a+i,b+i,n-i,x);return {sum+r.sum,r.carry};}
inline BinResult bin512(const uint64_t* a,uint64_t* b,size_t n,int x){
 size_t i=0;uint64_t sum=0; __m512i sums=_mm512_setzero_si512(),ones=_mm512_set1_epi64(-1);
 for(;i+8<=n;i+=8){auto v=_mm512_loadu_si512(a+i);auto l=_mm512_clmulepi64_epi128(v,ones,0x00);auto h=_mm512_clmulepi64_epi128(v,ones,0x11);auto y=_mm512_mask_blend_epi64(0xaa,l,_mm512_bslli_epi128(h,8));unsigned p=prefix_mask(_mm512_movepi64_mask(y));unsigned m=((p<<1) ^ (x?255u:0u))&255u;x=((p>>7)&1)^x;
 auto carry=_mm512_maskz_set1_epi64(m,1);y=_mm512_mask_xor_epi64(y,m,y,ones);auto out=_mm512_or_si512(_mm512_slli_epi64(y,1),carry);_mm512_storeu_si512(b+i,out);sums=_mm512_add_epi64(sums,_mm512_popcnt_epi64(out));}
 sum=_mm512_reduce_add_epi64(sums);auto r=bin64(a+i,b+i,n-i,x);return {sum+r.sum,r.carry};}
inline BinResult bin_parallel(const uint64_t* a,uint64_t* b,size_t n,int x,int threads){
 if(n<4096||threads==1)return bin512(a,b,n,x);
 // Each chunk gets the exact incoming parity. XOR-reduce inputs of preceding chunks.
 size_t pos[65];int carry[65];pos[0]=0;carry[0]=x;
 for(int t=0;t<threads;++t){pos[t+1]=n*(t+1)/threads;uint64_t parity=0; for(size_t j=pos[t];j<pos[t+1];++j)parity^=a[j];carry[t+1]=carry[t]^__builtin_parityll(parity);}
 uint64_t sum=0;
 #pragma omp parallel for num_threads(threads) reduction(+:sum) schedule(static)
 for(int t=0;t<threads;++t){auto r=bin512(a+pos[t],b+pos[t],pos[t+1]-pos[t],carry[t]);sum+=r.sum;}
 return {sum,carry[threads]};}
