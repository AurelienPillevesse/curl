#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
const unsigned char Curl_touppermap[256] = {
#define R(a) a,a+1,a+2,a+3,a+4,a+5,a+6,a+7,a+8,a+9,a+10,a+11,a+12,a+13,a+14,a+15
  R(0),R(16),R(32),R(48),64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,
  80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,65,66,67,68,69,70,71,
  72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,123,124,125,126,
  127,R(128),R(144),R(160),R(176),R(192),R(208),R(224),R(240)
};
int dispatch_initial(const char*,size_t),dispatch_current(const char*,size_t),dispatch_fixed(const char*,size_t);
int curl_strnequal_initial(const char*,const char*,size_t),curl_strnequal_current(const char*,const char*,size_t),curl_strnequal_fixed(const char*,const char*,size_t);
typedef int (*disp_fn)(const char*,size_t);
typedef int (*eq_fn)(const char*,const char*,size_t);
static disp_fn disps[3]={dispatch_initial,dispatch_current,dispatch_fixed};
static eq_fn eqs[3]={curl_strnequal_initial,curl_strnequal_current,curl_strnequal_fixed};
static const char *names[3]={"initial","current","fixed"};
static const char *canonical[]={"Date: Mon, 28 Dec 2026 10:00:00 GMT","Server: nginx","Content-Type: text/html; charset=utf-8","Content-Length: 12345","Cache-Control: max-age=3600","Expires: Mon, 28 Dec 2026 11:00:00 GMT","ETag: \"abc123\"","Vary: Accept-Encoding","Accept-Ranges: bytes","Connection: keep-alive","Set-Cookie: session=xyz; Path=/; HttpOnly","Strict-Transport-Security: max-age=31536000","X-Frame-Options: SAMEORIGIN","Content-Encoding: gzip"};
static const char *lowercase[]={"date: Mon, 28 Dec 2026 10:00:00 GMT","server: nginx","content-type: text/html; charset=utf-8","content-length: 12345","cache-control: max-age=3600","expires: Mon, 28 Dec 2026 11:00:00 GMT","etag: \"abc123\"","vary: Accept-Encoding","accept-ranges: bytes","connection: keep-alive","set-cookie: session=xyz; Path=/; HttpOnly","strict-transport-security: max-age=31536000","x-frame-options: SAMEORIGIN","content-encoding: gzip"};
static const char *control[]={"Date: Mon, 28 Dec 2026 10:00:00 GMT"};
#define N(a)(sizeof(a)/sizeof(a[0]))
static double now_ns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec*1e9+ts.tv_nsec;}
static int cmpd(const void*a,const void*b){double x=*(const double*)a,y=*(const double*)b;return (x>y)-(x<y);}
static long run_disp(disp_fn fn,const char**set,size_t n,int iters){long s=0;size_t lens[16];for(size_t j=0;j<n;j++)lens[j]=strlen(set[j]);for(int i=0;i<iters;i++)for(size_t j=0;j<n;j++)s+=fn(set[j],lens[j]);return s;}
/* public curl_strnequal workload: pairs, n = strlen(first) like header-name checks */
static const char *pairs[][2]={{"Content-Length:","Content-Length: 12345"},{"content-length:","Content-Length: 12345"},{"Content-Type:","Content-Length: 12345"},{"Set-Cookie:","Set-Cookie: a=b"},{"Transfer-Encoding:","Transfer-Encoding: chunked"},{"Connection:","Connection: keep-alive"},{"Strict-Transport-Security:","Strict-Transport-Security: max-age=1"},{"Cache-Control:","Content-Length: 12345"}};
static long run_eq(eq_fn fn,int iters){long s=0;for(int i=0;i<iters;i++)for(size_t j=0;j<N(pairs);j++)s+=fn(pairs[j][0],pairs[j][1],strlen(pairs[j][0]));return s;}
#define ROUNDS 15
static void bench_disp(const char*name,const char**set,size_t n){
  double t[3][ROUNDS]; long sums[3]={0,0,0}; int iters=(n==1)?3000000:300000;
  for(int v=0;v<3;v++) run_disp(disps[v],set,n,2000);
  for(int r=0;r<ROUNDS;r++) for(int k=0;k<3;k++){int v=(k+r)%3;double t0=now_ns();sums[v]+=run_disp(disps[v],set,n,iters);t[v][r]=(now_ns()-t0)/iters;}
  double med[3]; for(int v=0;v<3;v++){qsort(t[v],ROUNDS,sizeof(double),cmpd);med[v]=t[v][ROUNDS/2];}
  printf("%-26s initial %8.1f  current %8.1f (%+.1f%%)  fixed %8.1f (%+.1f%% vs initial, %+.1f%% vs current) ns/set sums %ld/%ld/%ld\n",name,med[0],med[1],100*(med[1]-med[0])/med[0],med[2],100*(med[2]-med[0])/med[0],100*(med[2]-med[1])/med[1],sums[0],sums[1],sums[2]);
}
static void bench_eq(void){
  double t[3][ROUNDS]; long sums[3]={0,0,0}; int iters=1000000;
  for(int v=0;v<3;v++) run_eq(eqs[v],2000);
  for(int r=0;r<ROUNDS;r++) for(int k=0;k<3;k++){int v=(k+r)%3;double t0=now_ns();sums[v]+=run_eq(eqs[v],iters);t[v][r]=(now_ns()-t0)/(iters*(double)N(pairs));}
  double med[3]; for(int v=0;v<3;v++){qsort(t[v],ROUNDS,sizeof(double),cmpd);med[v]=t[v][ROUNDS/2];}
  printf("%-26s initial %8.1f  current %8.1f (%+.1f%%)  fixed %8.1f (%+.1f%% vs initial, %+.1f%% vs current) ns/call sums %ld/%ld/%ld\n","curl_strnequal public",med[0],med[1],100*(med[1]-med[0])/med[0],med[2],100*(med[2]-med[0])/med[0],100*(med[2]-med[1])/med[1],sums[0],sums[1],sums[2]);
}
int main(void){
  /* equivalence: dispatch cases + generated strnequal */
  const char *cases[]={"Content-Length: 5","content-length: 5","CONTENT-LENGTH: 5","Content-Lengt","Content-LengthX: 5","Set-Cookie: a=b","set-cookie: a=b","Trailer: x","trailer: x","C","","Connection: close","connection: close","Content-Type: a:b","Content-Type: ab:cd","Content-Type: abc:def","Cache-Control: x","Content-Range: bytes 0-1/2","Strict-Transport-Security: max-age=1","Set-Cookie2: a=b","Transfer-Encoding: chunked","transfer-encoding: chunked","Proxy-Connection: keep-alive","Location: http://x/","Retry-After: 5","Content-Encoding: gzip","Content-Length:","Content-Length","Content-Length::","cOnTeNt-LeNgTh: 5"};
  for(size_t i=0;i<N(cases);i++){int a=disps[0](cases[i],strlen(cases[i]));for(int v=1;v<3;v++)if(disps[v](cases[i],strlen(cases[i]))!=a){printf("DISPATCH MISMATCH %s\n",cases[i]);return 1;}}
  /* deterministic generated pairs incl NULL, empty, high bytes, all n */
  unsigned rng=12345; long checked=0;
  const char alpha[]="aAbBcC:-zZ09\x80\xff";
  for(int iter=0;iter<200000;iter++){
    char a[24],b[24]; rng=rng*1103515245+12345; int la=(rng>>16)%20; rng=rng*1103515245+12345; int lb=(rng>>16)%20;
    for(int i=0;i<la;i++){rng=rng*1103515245+12345;a[i]=alpha[(rng>>16)%(sizeof(alpha)-1)];} a[la]=0;
    for(int i=0;i<lb;i++){rng=rng*1103515245+12345;b[i]=alpha[(rng>>16)%(sizeof(alpha)-1)];} b[lb]=0;
    if(iter%3==0) memcpy(b,a,la+1);
    for(size_t n=0;n<=22;n+= (n<3?1:7)){int x=eqs[0](a,b,n);for(int v=1;v<3;v++)if(eqs[v](a,b,n)!=x){printf("EQ MISMATCH a=%s b=%s n=%zu\n",a,b,n);return 1;} checked++;}
  }
  for(size_t n=0;n<3;n++)for(int v=0;v<3;v++){if(eqs[v](NULL,NULL,n)!=eqs[0](NULL,NULL,n)||eqs[v]("a",NULL,n)!=0||eqs[v](NULL,"a",n)!=0){printf("NULL MISMATCH\n");return 1;}}
  printf("equivalence ok: %zu dispatch cases, %ld generated strnequal checks, NULL cases\n",N(cases),checked);
  bench_disp("canonical 14 headers",canonical,N(canonical));
  bench_disp("lowercase 14 headers",lowercase,N(lowercase));
  bench_disp("control Date only",control,N(control));
  bench_eq();
  (void)names;
  return 0;
}
