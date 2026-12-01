#pragma once
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <cwctype>

// Exact, bounded rational arithmetic. Overflow is reported to the caller so
// it can show a decimal rather than inventing an approximate fraction.
struct Rational { int64_t n; int64_t d; };
inline int64_t rationalAbs(int64_t v){if(v==INT64_MIN)throw std::overflow_error("fraction");return v<0?-v:v;}
inline int64_t rationalMulInt(int64_t a,int64_t b){
  if(a==INT64_MIN||b==INT64_MIN)throw std::overflow_error("fraction");
  if(a && rationalAbs(b)>INT64_MAX/rationalAbs(a))throw std::overflow_error("fraction");
  return a*b;
}
inline int64_t rationalAddInt(int64_t a,int64_t b){
  if((b>0&&a>INT64_MAX-b)||(b<0&&a<INT64_MIN-b))throw std::overflow_error("fraction");
  int64_t v=a+b;if(v==INT64_MIN)throw std::overflow_error("fraction");return v;
}
inline Rational reduceRational(int64_t n,int64_t d){
  if(!d)throw std::runtime_error("division by zero");
  if(d==INT64_MIN||n==INT64_MIN)throw std::overflow_error("fraction");
  if(d<0){n=-n;d=-d;} int64_t g=std::gcd(rationalAbs(n),d);return {n/g,d/g};
}
inline Rational rationalAdd(Rational a,Rational b){
  int64_t g=std::gcd(a.d,b.d),left=b.d/g,right=a.d/g;
  return reduceRational(rationalAddInt(rationalMulInt(a.n,left),rationalMulInt(b.n,right)),rationalMulInt(a.d,left));
}
inline Rational rationalMultiply(Rational a,Rational b){
  int64_t g1=std::gcd(rationalAbs(a.n),b.d),g2=std::gcd(rationalAbs(b.n),a.d);
  return reduceRational(rationalMulInt(a.n/g1,b.n/g2),rationalMulInt(a.d/g2,b.d/g1));
}
struct RationalParser {
  const std::wstring& s; size_t p=0;
  void space(){while(p<s.size()&&iswspace(s[p]))++p;}
  bool eat(wchar_t c){space();if(p<s.size()&&s[p]==c){++p;return true;}return false;}
  Rational expression(){auto v=term();for(;;){if(eat(L'+'))v=rationalAdd(v,term());else if(eat(L'-')){auto b=term();b.n=-b.n;v=rationalAdd(v,b);}else return v;}}
  Rational term(){auto v=unary();for(;;){if(eat(L'*'))v=rationalMultiply(v,unary());else if(eat(L'/')){auto b=unary();v=rationalMultiply(v,reduceRational(b.d,b.n));}else{space();if(p<s.size()&&s[p]==L'(')v=rationalMultiply(v,unary());else return v;}}}
  Rational unary(){if(eat(L'-')){auto v=unary();v.n=-v.n;return v;}if(eat(L'+'))return unary();return fraction();}
  Rational fraction(){auto a=atom();if(!eat(L'\u2310'))return a;auto b=atom();if(!eat(L'\u2310'))return rationalMultiply(a,reduceRational(b.d,b.n));auto c=atom();auto part=rationalMultiply(b,reduceRational(c.d,c.n));return rationalAdd(a,part);}
  Rational atom(){
    if(eat(L'(')){auto v=expression();if(!eat(L')'))throw std::runtime_error("parenthesis");return v;}
    space();if(p>=s.size()||(!iswdigit(s[p])&&s[p]!=L'.'))throw std::runtime_error("not an exact decimal");
    int64_t n=0,den=1;bool decimal=false,any=false;
    while(p<s.size()){
      if(s[p]==L'.'&&!decimal){decimal=true;++p;continue;}
      if(!iswdigit(s[p]))break;
      int digit=s[p++]-L'0';any=true;if(n>(INT64_MAX-digit)/10)throw std::overflow_error("fraction");n=n*10+digit;
      if(decimal){if(den>INT64_MAX/10)throw std::overflow_error("fraction");den*=10;}
    }
    if(!any)throw std::runtime_error("number");return reduceRational(n,den);
  }
  Rational evaluate(){auto v=expression();space();if(p!=s.size())throw std::runtime_error("not rational");return v;}
};
inline std::wstring fractionText(Rational v,bool improper=false){
  if(v.d==1)return std::to_wstring(v.n);
  const bool neg=v.n<0;int64_t n=rationalAbs(v.n),whole=n/v.d,rem=n%v.d;
  std::wstring text=neg?L"-":L"";
  if(!improper&&whole)text+=std::to_wstring(whole)+L"\u2310"+std::to_wstring(rem)+L"\u2310"+std::to_wstring(v.d);
  else text+=std::to_wstring(n)+L"\u2310"+std::to_wstring(v.d);
  return text.size()<=10?text:L"";
}
