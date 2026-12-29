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
#define PFX_(a,b) a##b
#define PFX(a,b) PFX_(a,b)
#if VARIANT==0
#define SFX _initial
#elif VARIANT==1
#define SFX _current
#else
#define SFX _fixed
#endif
int PFX(dispatch,SFX)(const char*,size_t);
int PFX(curl_strnequal,SFX)(const char*,const char*,size_t);
static const char *canonical[]={"Date: Mon, 28 Dec 2026 10:00:00 GMT","Server: nginx","Content-Type: text/html; charset=utf-8","Content-Length: 12345","Cache-Control: max-age=3600","Expires: Mon, 28 Dec 2026 11:00:00 GMT","ETag: \"abc123\"","Vary: Accept-Encoding","Accept-Ranges: bytes","Connection: keep-alive","Set-Cookie: session=xyz; Path=/; HttpOnly","Strict-Transport-Security: max-age=31536000","X-Frame-Options: SAMEORIGIN","Content-Encoding: gzip"};
static const char *lowercase[]={"date: Mon, 28 Dec 2026 10:00:00 GMT","server: nginx","content-type: text/html; charset=utf-8","content-length: 12345","cache-control: max-age=3600","expires: Mon, 28 Dec 2026 11:00:00 GMT","etag: \"abc123\"","vary: Accept-Encoding","accept-ranges: bytes","connection: keep-alive","set-cookie: session=xyz; Path=/; HttpOnly","strict-transport-security: max-age=31536000","x-frame-options: SAMEORIGIN","content-encoding: gzip"};
static const char *control[]={"Date: Mon, 28 Dec 2026 10:00:00 GMT"};
static const char *pairs[][2]={{"Content-Length:","Content-Length: 12345"},{"content-length:","Content-Length: 12345"},{"Content-Type:","Content-Length: 12345"},{"Set-Cookie:","Set-Cookie: a=b"},{"Transfer-Encoding:","Transfer-Encoding: chunked"},{"Connection:","Connection: keep-alive"},{"Strict-Transport-Security:","Strict-Transport-Security: max-age=1"},{"Cache-Control:","Content-Length: 12345"}};
#define N(a)(sizeof(a)/sizeof(a[0]))
static double now_ns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec*1e9+ts.tv_nsec;}
int main(int argc,char**argv){
  int which=atoi(argv[1]); long s=0; double t0;
  if(which<3){const char**set=which==0?canonical:which==1?lowercase:control;size_t n=which==2?1:14;int iters=which==2?3000000:300000;size_t lens[16];for(size_t j=0;j<n;j++)lens[j]=strlen(set[j]);
    for(int i=0;i<2000;i++)for(size_t j=0;j<n;j++)s+=PFX(dispatch,SFX)(set[j],lens[j]);
    t0=now_ns();for(int i=0;i<iters;i++)for(size_t j=0;j<n;j++)s+=PFX(dispatch,SFX)(set[j],lens[j]);printf("%.2f %ld\n",(now_ns()-t0)/iters,s);}
  else{int iters=1000000;size_t lens[8];for(size_t j=0;j<8;j++)lens[j]=strlen(pairs[j][0]);
    for(int i=0;i<2000;i++)for(size_t j=0;j<8;j++)s+=PFX(curl_strnequal,SFX)(pairs[j][0],pairs[j][1],lens[j]);
    t0=now_ns();for(int i=0;i<iters;i++)for(size_t j=0;j<8;j++)s+=PFX(curl_strnequal,SFX)(pairs[j][0],pairs[j][1],lens[j]);printf("%.2f %ld\n",(now_ns()-t0)/(iters*8.0),s);}
  return 0;
}
