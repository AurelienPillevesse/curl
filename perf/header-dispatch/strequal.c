#include <stddef.h>
#include <stdbool.h>
#include <string.h>
/* VARIANT: 0=initial(master) 1=current PR 2=current+anti-dup */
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
#if VARIANT==2
int PFX(curl_strnequal,SFX)(const char *s1,const char *s2,size_t n){
  if(s1 && s2) return Curl_strnequal_inline(s1,s2,n);
  return NULL==s1 && NULL==s2 && n;
}
#else
static int ncasecompare(const char *first,const char *second,size_t max){
  while(max && *first){
    if(raw_toupper(*first)!=raw_toupper(*second)) return 0;
    max--; first++; second++;
  }
  if(max==0) return 1;
  return raw_toupper(*first)==raw_toupper(*second);
}
int PFX(curl_strnequal,SFX)(const char *s1,const char *s2,size_t n){
  if(s1 && s2) return ncasecompare(s1,s2,n);
  return NULL==s1 && NULL==s2 && n;
}
#endif
