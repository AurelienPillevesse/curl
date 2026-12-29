#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#ifndef VARIANT
#define VARIANT 0
#endif
#define PFX_(a,b) a##b
#define PFX(a,b) PFX_(a,b)
#if VARIANT==0
#define SFX _initial
#elif VARIANT==1
#define SFX _current
#else
#define SFX _fixed
#endif
extern const unsigned char Curl_touppermap[256];
static inline char raw_toupper(char in){return (char)Curl_touppermap[(unsigned char)in];}
static inline bool Curl_strnequal_inline(const char *first,const char *second,size_t max){
  while(max && *first){
    if((*first != *second) && (raw_toupper(*first) != raw_toupper(*second))) return false;
    max--; first++; second++;
  }
  if(max==0) return true;
  return raw_toupper(*first)==raw_toupper(*second);
}
int PFX(curl_strnequal,SFX)(const char*,const char*,size_t);
#if VARIANT==0
#define HD(hd,len,n) (((len)>=sizeof(n)-1) && PFX(curl_strnequal,SFX)(n,hd,sizeof(n)-1))
#else
#define HD(hd,len,n) (((len)>=sizeof(n)-1) && ((hd)[sizeof(n)-2]==':') && Curl_strnequal_inline(n,hd,sizeof(n)-1))
#endif
int PFX(dispatch,SFX)(const char *hd,size_t len){
  switch(hd[0]){
  case 'c': case 'C':
    if(HD(hd,len,"Content-Length:")) return 1;
    if(HD(hd,len,"Content-Encoding:")) return 2;
    if(HD(hd,len,"Connection:")) return 3;
    if(HD(hd,len,"Content-Range:")) return 4;
    break;
  case 'l': case 'L': if(HD(hd,len,"Location:")) return 5; break;
  case 'p': case 'P': if(HD(hd,len,"Proxy-Connection:")) return 6; break;
  case 'r': case 'R': if(HD(hd,len,"Retry-After:")) return 7; break;
  case 's': case 'S':
    if(HD(hd,len,"Set-Cookie:")) return 8;
    if(HD(hd,len,"Strict-Transport-Security:")) return 9;
    break;
  case 't': case 'T':
    if(HD(hd,len,"Transfer-Encoding:")) return 10;
    if(HD(hd,len,"Trailer:")) return 11;
    break;
  }
  return 0;
}
