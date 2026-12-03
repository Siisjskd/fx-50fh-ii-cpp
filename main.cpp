#define UNICODE
#define _UNICODE
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <gdiplus.h>
#include <cmath>
#include <cwchar>
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cstdint>
#include <complex>
#include "formulas.h"
#include "regression.h"
#include "lcd-render.h"
#include "fraction.h"
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
using namespace Gdiplus;

// Native Windows prototype. Coordinates follow the original face artwork.
struct Key { int x,y,w,h; const wchar_t* id; };
std::vector<Key> keys;
std::wstring input, result=L"0", message;
size_t inputCursor=0;
bool showingResult=false;
struct HistoryEntry {std::wstring expression, result;std::complex<double> complexValue{};bool imagPart=false;bool fractionAvailable=false, fractionShown=false, improper=false;Rational fraction{0,1};};
std::vector<HistoryEntry> history;
int historyIndex=-1;
HistoryEntry historyReturn;
bool historyReturnWasResult=false;
size_t historyReturnCursor=0;
bool shift=false, degree=true;
bool alpha=false;
bool hyperbolic=false;
bool fractionResultAvailable=false, fractionResultShown=false, fractionImproper=false;
Rational lastFraction{0,1};
enum class Pending { None, Recall, Store };
Pending pending=Pending::None;
double answer=0;
double memory=0;
double variables[6]={};
int variableIndex(const std::wstring& key){
  if(key==L"NEG")return 0; if(key==L"DMS")return 1; if(key==L"HYP")return 2;
  if(key==L"SIN")return 3; if(key==L")")return 4; if(key==L",")return 5;
  return -1;
}
std::vector<double> samples;
std::vector<std::pair<double,double>> pairs;
enum class Menu { None, Mode, Setup, Sum, Var, Constants, Logic, RegType, RegRoot, RegVar, RegMinMax };
Menu menu=Menu::None;
int menuPage=0;
bool statMode=false;
bool regMode=false;
bool baseMode=false;
bool complexMode=false, showImag=false;
std::complex<double> complexAnswer(0,0);
std::complex<double> displayedComplex(0,0);
int currentBase=10;
Image* face=nullptr;
int formulaStage=0, formulaIndex=0, formulaVar=0;
std::wstring formulaDigits;
std::vector<double> formulaValues;
FormulaResult formulaResult{};
bool formulaSecond=false, formulaLook=false;
const wchar_t* constantNames[]={L"mp",L"mn",L"me",L"mmu",L"a0",L"h",L"muN",L"muB",L"hbar",L"alpha",L"re",L"lc",L"gp",L"lcp",L"lcn",L"Rinf",L"u",L"mup",L"mue",L"mun",L"mumu",L"F",L"e",L"NA",L"k",L"Vm",L"R",L"C0",L"C1",L"C2",L"sigma",L"eps0",L"mu0",L"phi0",L"g",L"G0",L"Z0",L"t",L"G",L"atm"};
const double constantValues[]={1.672621777e-27,1.674927351e-27,9.10938291e-31,1.883531475e-28,5.2917721092e-11,6.62606957e-34,5.05078353e-27,9.27400968e-24,1.054571726e-34,0.0072973525698,2.8179403267e-15,2.4263102389e-12,267522200.5,1.32140985623e-15,1.3195909068e-15,10973731.568539,1.660538921e-27,1.410606743e-26,-9.2847643e-24,-9.6623647e-27,-4.49044807e-26,96485.3365,1.602176565e-19,6.02214129e23,1.3806488e-23,0.022413968,8.3144621,299792458,3.74177153e-16,0.01438777,5.670373e-8,8.854187817e-12,1.2566370614e-6,2.067833758e-15,9.80665,7.7480917346e-5,376.730313461,273.15,6.67384e-11,101325};

double checkedCalculatorValue(double value){
  if(!std::isfinite(value)||std::abs(value)>=1e100)throw std::runtime_error("math range");
  return value!=0 && std::abs(value)<1e-99?0:value;
}

struct Parser {
  const std::wstring& s; size_t p=0; bool deg;
  void space(){ while(p<s.size() && iswspace(s[p])) ++p; }
  bool eat(wchar_t c){space(); if(p<s.size() && s[p]==c){++p;return true;} return false;}
  double expression(){double v=term(); for(;;){if(eat(L'+')) v=checkedCalculatorValue(v+term()); else if(eat(L'-')) v=checkedCalculatorValue(v-term()); else return v;}}
  double term(){double v=permutation(); for(;;){if(eat(L'*')) v=checkedCalculatorValue(v*permutation()); else if(eat(L'/')) {double d=permutation(); if(d==0) throw std::runtime_error("division"); v=checkedCalculatorValue(v/d);} else {space(); if(p<s.size() && (s[p]==L'(' || iswalpha(s[p]))) v=checkedCalculatorValue(v*permutation()); else return v;}}}
  double permutation(){double n=unary(); for(;;){bool perm=eat(L'\uE000'); if(!perm && !eat(L'\uE001'))return n; double r=unary(); if(n<0||r<0||floor(n)!=n||floor(r)!=r||r>n||n>69)throw std::runtime_error("math"); double v=1; for(int j=0;j<(int)r;j++){v*=n-j; if(!perm)v/=(j+1);} n=v;}}
  double power(){double v=checkedCalculatorValue(atom()); for(;;){if(eat(L'~')){if(v==0)throw std::runtime_error("math"); v=checkedCalculatorValue(1/v);} else if(eat(L'!')){if(v<0 || v>69 || floor(v)!=v)throw std::runtime_error("math"); v=checkedCalculatorValue(tgamma(v+1));} else if(eat(L'%'))v=checkedCalculatorValue(v/100); else break;} if(eat(L'^')) v=checkedCalculatorValue(std::pow(v,unary())); return v;}
  double unary(){if(eat(L'-')) return -unary(); if(eat(L'+')) return unary(); return fraction();}
  double fraction(){double a=power();if(!eat(L'\u2310'))return a;double b=power();if(!eat(L'\u2310')){if(b==0)throw std::runtime_error("division");return checkedCalculatorValue(a/b);}double c=power();if(c==0)throw std::runtime_error("division");return checkedCalculatorValue(a+(a<0?-1:1)*b/c);}
  double atom(){
    space(); if(eat(L'(')){double v=expression(); if(!eat(L')')) throw std::runtime_error("parenthesis"); return v;}
    if(p<s.size() && (iswdigit(s[p]) || s[p]==L'.')) {const wchar_t* start=s.c_str()+p; wchar_t* end=nullptr; double v=wcstod(start,&end); if(end==start) throw std::runtime_error("number"); p+=end-start; return checkedCalculatorValue(v);}
    size_t start=p; while(p<s.size() && iswalpha(s[p])) ++p;
    std::wstring name=s.substr(start,p-start);
    if(name==L"Ans") return answer;
    if(name==L"pi") return 3.14159265358979323846;
    if(name==L"M") return memory;
    if(name.size()==1){const std::wstring names=L"ABCDXY"; auto index=names.find(name[0]); if(index!=std::wstring::npos)return variables[index];}
    if(name.empty() || !eat(L'(')) throw std::runtime_error("syntax");
    double v=expression(); if(!eat(L')')) throw std::runtime_error("parenthesis");
    double rad=deg?v*3.14159265358979323846/180:v;
    if(name==L"sin") return sin(rad); if(name==L"cos") return cos(rad); if(name==L"tan") return tan(rad);
    double scale=deg?180/3.14159265358979323846:1;
    if(name==L"asin") return asin(v)*scale; if(name==L"acos") return acos(v)*scale; if(name==L"atan") return atan(v)*scale;
    if(name==L"sinh") return sinh(v); if(name==L"cosh") return cosh(v); if(name==L"tanh") return tanh(v);
    if(name==L"asinh") return asinh(v); if(name==L"acosh") return acosh(v); if(name==L"atanh") return atanh(v);
    if(name==L"exp") return exp(v); if(name==L"powten") return pow(10,v); if(name==L"cbrt") return cbrt(v);
    if(name==L"fact"){if(v<0 || v>170 || floor(v)!=v) throw std::runtime_error("math"); return tgamma(v+1);}
    if(name==L"sqrt") return sqrt(v); if(name==L"log") return log10(v); if(name==L"ln") return log(v);
    throw std::runtime_error("function");
  }
  double evaluate(){double v=expression(); space(); if(p!=s.size()) throw std::runtime_error("syntax"); return checkedCalculatorValue(v);}
};

struct BaseParser {
  const std::wstring& s; size_t p=0; int base;
  void space(){while(p<s.size() && iswspace(s[p]))++p;}
  bool eat(wchar_t c){space(); if(p<s.size() && s[p]==c){++p;return true;} return false;}
  int bits() const {return base==2?10:base==8?30:32;}
  int64_t wrap(uint64_t n){uint64_t limit=uint64_t(1)<<bits();n&=limit-1;return n>=(limit>>1)?int64_t(n)-int64_t(limit):int64_t(n);}
  int64_t checked(int64_t n){int b=bits(); if(n<-(int64_t(1)<<(b-1)) || n>((int64_t(1)<<(b-1))-1))throw std::runtime_error("range"); return n;}
  int64_t logicOr(){int64_t v=logicAnd();for(;;){if(eat(L'\uE011'))v=wrap(uint64_t(v)|uint64_t(logicAnd()));else if(eat(L'\uE012'))v=wrap(uint64_t(v)^uint64_t(logicAnd()));else if(eat(L'\uE013'))v=wrap(~(uint64_t(v)^uint64_t(logicAnd())));else return v;}}
  int64_t logicAnd(){int64_t v=expression();while(eat(L'\uE010'))v=wrap(uint64_t(v)&uint64_t(expression()));return v;}
  int64_t expression(){int64_t v=term(); for(;;){if(eat(L'+'))v=checked(v+term()); else if(eat(L'-'))v=checked(v-term()); else return v;}}
  int64_t term(){int64_t v=atom(); for(;;){if(eat(L'*'))v=checked(v*atom()); else if(eat(L'/')){auto d=atom(); if(!d || v%d)throw std::runtime_error("division"); v=checked(v/d);} else return v;}}
  int64_t atom(){
    if(eat(L'-'))return checked(-atom());
    if(eat(L'\uE014')){if(!eat(L'('))throw std::runtime_error("syntax");auto v=logicOr();if(!eat(L')'))throw std::runtime_error("parenthesis");return wrap(~uint64_t(v));}
    if(eat(L'\uE015')){if(!eat(L'('))throw std::runtime_error("syntax");auto v=logicOr();if(!eat(L')'))throw std::runtime_error("parenthesis");return wrap(uint64_t(-v));}
    if(eat(L'(')){auto v=logicOr(); if(!eat(L')'))throw std::runtime_error("parenthesis"); return v;}
    space();if(s.compare(p,3,L"Ans")==0){p+=3;return checked((int64_t)answer);}
    space(); uint64_t n=0; bool any=false; int b=bits(); uint64_t limit=uint64_t(1)<<b;
    while(p<s.size()) {wchar_t ch=towupper(s[p]); int digit=ch>=L'0'&&ch<=L'9'?ch-L'0':ch>=L'A'&&ch<=L'F'?ch-L'A'+10:-1; if(digit<0 || digit>=base)break; any=true; if(n>(limit-1-digit)/base)throw std::runtime_error("range"); n=n*base+digit; ++p;}
    if(!any || (base==10 && n>0x7fffffffULL))throw std::runtime_error("syntax");
    return base!=10 && n>=(limit>>1)?int64_t(n)-int64_t(limit):int64_t(n);
  }
  int64_t evaluate(){auto n=logicOr(); space(); if(p!=s.size())throw std::runtime_error("syntax"); return checked(n);}
};

struct ComplexParser {
  using C=std::complex<double>;
  static C checked(C value){return C(checkedCalculatorValue(value.real()),checkedCalculatorValue(value.imag()));}
  const std::wstring& s; size_t p=0;
  void space(){while(p<s.size() && iswspace(s[p]))++p;}
  bool eat(wchar_t c){space(); if(p<s.size() && s[p]==c){++p;return true;}return false;}
  C expression(){C v=term(); for(;;){if(eat(L'+'))v=checked(v+term());else if(eat(L'-'))v=checked(v-term());else return v;}}
  C term(){C v=unary(); for(;;){if(eat(L'*'))v=checked(v*unary());else if(eat(L'/')){C d=unary();if(std::abs(d)==0)throw std::runtime_error("math");v=checked(v/d);}else{space();if(p<s.size() && (s[p]==L'('||iswalpha(s[p])))v=checked(v*unary());else return v;}}}
  C unary(){if(eat(L'-'))return -unary();if(eat(L'+'))return unary();return power();}
  C power(){C v=checked(atom());for(;;){if(eat(L'~')){if(std::abs(v)==0)throw std::runtime_error("math");v=checked(C(1)/v);}else if(eat(L'%'))v=checked(v/100.0);else break;} if(eat(L'^'))v=checked(std::pow(v,unary()));return v;}
  C atom(){
    if(eat(L'(')){C v=expression();if(!eat(L')'))throw std::runtime_error("syntax");return v;}
    space();if(p<s.size() && (iswdigit(s[p])||s[p]==L'.')){const wchar_t* start=s.c_str()+p;wchar_t* end=nullptr;double v=wcstod(start,&end);if(end==start)throw std::runtime_error("syntax");p+=end-start;return C(v);}
    size_t start=p;while(p<s.size()&&iswalpha(s[p]))++p;std::wstring name=s.substr(start,p-start);
    if(name==L"i")return C(0,1);if(name==L"Ans")return complexAnswer;if(name==L"pi")return C(3.14159265358979323846);if(name==L"M")return C(memory);
    if(name.size()==1){auto index=std::wstring(L"ABCDXY").find(name[0]);if(index!=std::wstring::npos)return C(variables[index]);}
    if(name.empty()||!eat(L'('))throw std::runtime_error("syntax");C v=expression();if(!eat(L')'))throw std::runtime_error("syntax");
    if(name==L"sqrt"){if(v.imag()==0)v.imag(0);return std::sqrt(v);}if(name==L"abs")return C(std::abs(v));if(name==L"conj")return std::conj(v);if(name==L"arg")return C(std::arg(v)*(degree?180/3.14159265358979323846:1));throw std::runtime_error("function");
  }
  C evaluate(){C v=expression();space();if(p!=s.size())throw std::runtime_error("syntax");return checked(v);}
};

std::wstring formatBase(int64_t value,int base){
  int bits=base==2?10:base==8?30:32;
  if(value<-(int64_t(1)<<(bits-1)) || value>((int64_t(1)<<(bits-1))-1))throw std::runtime_error("range");
  if(base==10)return std::to_wstring(value);
  uint64_t n=value<0?uint64_t((int64_t(1)<<bits)+value):uint64_t(value); std::wstring out;
  do {out.insert(out.begin(),L"0123456789ABCDEF"[n%base]); n/=base;}while(n);
  return out;
}

void makeKeys(){
  auto add=[](int x,int y,int w,int h,const wchar_t* id){keys.push_back({x,y,w,h,id});};
  add(126,641,92,73,L"SHIFT"); add(232,648,90,73,L"ALPHA"); add(555,645,92,72,L"MODE"); add(660,630,92,72,L"ON");
  add(376,629,136,64,L"UP"); add(376,739,136,64,L"DOWN");
  add(342,684,68,64,L"LEFT"); add(478,684,68,64,L"RIGHT");
  add(124,768,94,64,L"PROG"); add(230,768,94,64,L"FMLA"); add(557,767,96,64,L"RECIP"); add(662,767,96,64,L"CUBE");
  const wchar_t* functions[][6]={{L"ABC",L"SQRT",L"SQR",L"POW",L"LOG",L"LN"},{L"NEG",L"DMS",L"HYP",L"SIN",L"COS",L"TAN"},{L"RCL",L"ENG",L"(",L")",L",",L"MPLUS"}};
  int xs[]={131,236,341,446,550,655}, ys[]={863,951,1052};
  for(int r=0;r<3;r++) for(int c=0;c<6;c++) add(xs[c],ys[r],94,64,functions[r][c]);
  const wchar_t* nums[][5]={{L"7",L"8",L"9",L"DEL",L"AC"},{L"4",L"5",L"6",L"*",L"/"},{L"1",L"2",L"3",L"+",L"-"},{L"0",L".",L"EXP",L"ANS",L"EXE"}};
  int nx[]={132,258,384,511,637}, ny[]={1148,1263,1372,1491};
  for(int r=0;r<4;r++) for(int c=0;c<5;c++) add(nx[c],ny[r],112,88,nums[r][c]);
}
std::wstring format(double n){
  if(n==0)n=0;
  std::wostringstream o;
  const double magnitude=std::abs(n);
  if(magnitude!=0 && (magnitude<1e-10 || magnitude>=1e10)) o<<std::scientific<<std::setprecision(10)<<n;
  else if(std::trunc(n)==n) o<<std::fixed<<std::setprecision(0)<<n;
  else o<<std::fixed<<std::setprecision(10)<<n;
  std::wstring text=o.str();
  size_t exponent=text.find(L'e'), end=exponent==std::wstring::npos?text.size():exponent;
  size_t dot=text.find(L'.');
  if(dot!=std::wstring::npos && dot<end){while(end>dot+1 && text[end-1]==L'0'){text.erase(end-1,1);--end;}if(end==dot+1)text.erase(dot,1);}
  return text;
}
std::wstring fractionDecimal(double n){
  if(n!=0 && std::abs(n)<0.01){std::wostringstream out;out<<std::scientific<<std::setprecision(9)<<n;return out.str();}
  return format(n);
}
// For expressions the exact parser cannot represent (such as Ans or sqrt),
// accept a simple fraction only when it agrees closely with the result.
bool approximateFraction(double value,Rational& out){
  if(!std::isfinite(value)||std::abs(value)>=1e10)return false;
  double x=std::abs(value), original=x;
  int64_t p0=0,p1=1,q0=1,q1=0;
  for(int i=0;i<32;++i){
    double whole=std::floor(x);if(whole>1e9)break;
    int64_t a=(int64_t)whole;
    if((p1 && a>(INT64_MAX-p0)/p1)||(q1 && a>(1000000000-q0)/q1))break;
    int64_t p=a*p1+p0,q=a*q1+q0;if(q<=0||q>1000000000)break;
    Rational candidate=reduceRational(value<0?-p:p,q);
    if(std::abs((double)p/q-original)<=std::abs(value)*1e-12 && !fractionText(candidate).empty()){out=candidate;return true;}
    p0=p1;p1=p;q0=q1;q1=q;double rest=x-whole;if(rest<1e-15)break;x=1.0/rest;
  }
  return false;
}
std::wstring formatFractionResult(const std::wstring& expression,double value){
  fractionResultAvailable=false;fractionResultShown=false;fractionImproper=false;
  const bool usedFraction=expression.find(L'\u2310')!=std::wstring::npos;
  try{
    RationalParser parser{expression};Rational exact=parser.evaluate();
    double rationalValue=(double)exact.n/exact.d;
    if((value==0 && rationalValue!=0)||(value!=0 && std::abs(rationalValue-value)>std::abs(value)*1e-13))return usedFraction?fractionDecimal(value):format(value);
    std::wstring text=fractionText(exact);if(text.empty()||text.size()>10)throw std::overflow_error("fraction display");
    lastFraction=exact;fractionResultAvailable=true;fractionResultShown=usedFraction&&exact.d!=1;return usedFraction?text:format(value);
  }catch(const std::exception&){}
  Rational approximate{};
  if(approximateFraction(value,approximate)){lastFraction=approximate;fractionResultAvailable=true;}
  return usedFraction?fractionDecimal(value):format(value);
}
std::wstring displayInput(const std::wstring& source){
  std::wstring text=source;
  const std::pair<std::wstring,std::wstring> substitutions[]={
    {L"sqrt(",L"\u221a("},{L"cbrt(",L"\u221b("},{L"powten(",L"10^("},
    {L"exp(",L"e^("},{L"pi",L"\u03c0"},{L"~",L"\u207b\u00b9"},
    {L"\uE000",L"nPr"},{L"\uE001",L"nCr"},{L"*",L"\u00d7"},{L"/",L"\u00f7"}
    ,{L"\uE010",L" and "},{L"\uE011",L" or "},{L"\uE012",L" xor "},{L"\uE013",L" xnor "},{L"\uE014",L"Not"},{L"\uE015",L"Neg"}
  };
  for(const auto& entry:substitutions){size_t pos=0; while((pos=text.find(entry.first,pos))!=std::wstring::npos){text.replace(pos,entry.first.size(),entry.second);pos+=entry.second.size();}}
  return text;
}
size_t tokenLength(const std::wstring& text,size_t pos){
  const std::wstring tokens[]={L"powten(",L"asinh(",L"acosh(",L"atanh(",L"sqrt(",L"cbrt(",L"sinh(",L"cosh(",L"tanh(",L"asin(",L"acos(",L"atan(",L"conj(",L"sin(",L"cos(",L"tan(",L"log(",L"exp(",L"arg(",L"abs(",L"ln(",L"Ans",L"pi",L"^(",L"^2",L"^3"};
  for(const auto& token:tokens)if(text.compare(pos,token.size(),token)==0)return token.size();
  return 1;
}
size_t previousToken(size_t pos){size_t previous=0;for(size_t i=0;i<pos;){previous=i;size_t next=i+tokenLength(input,i);if(next>=pos)return previous;i=next;}return 0;}
void clearInput(){input.clear();inputCursor=0;showingResult=false;historyIndex=-1;fractionResultAvailable=false;fractionResultShown=false;}
void insertText(const std::wstring& text){
  if(showingResult && !formulaStage){
    bool takesLeft=!text.empty() && (text==L"+"||text==L"-"||text==L"*"||text==L"/"||text==L"^("||text==L"^2"||text==L"^3"||text==L"~"||text==L"!"||text==L"%");
    input=takesLeft?L"Ans":L"";inputCursor=input.size();showingResult=false;fractionResultAvailable=false;fractionResultShown=false;
  }
  inputCursor=std::min(inputCursor,input.size());input.insert(inputCursor,text);inputCursor+=text.size();historyIndex=-1;
}
void insertText(wchar_t c){insertText(std::wstring(1,c));}
void rememberResult(){
  if(statMode||regMode)return;
  if(history.empty()||history.back().expression!=input||history.back().result!=result)history.push_back({input,result,displayedComplex,showImag,fractionResultAvailable,fractionResultShown,fractionImproper,lastFraction});
  if(history.size()>30)history.erase(history.begin());historyIndex=-1;showingResult=true;inputCursor=input.size();
}
void replayKey(const std::wstring& key){
  if(key==L"LEFT"||key==L"RIGHT"){
    if(showingResult){showingResult=false;inputCursor=key==L"LEFT"?input.size():0;historyIndex=-1;return;}
    inputCursor=std::min(inputCursor,input.size());
    if(key==L"LEFT" && inputCursor>0)inputCursor=previousToken(inputCursor);
    if(key==L"RIGHT" && inputCursor<input.size())inputCursor=std::min(input.size(),inputCursor+tokenLength(input,inputCursor));
    return;
  }
  if(statMode||regMode||history.empty())return;
  if(key==L"UP"){
    if(historyIndex<0){historyReturn={input,result,displayedComplex,showImag,fractionResultAvailable,fractionResultShown,fractionImproper,lastFraction};historyReturnWasResult=showingResult;historyReturnCursor=inputCursor;historyIndex=(int)history.size()-1-(showingResult?1:0);if(historyIndex<0)return;}
    else if(historyIndex>0)--historyIndex;
  }else if(key==L"DOWN"){
    if(historyIndex<0)return;
    if(historyIndex+1<(int)history.size()-(historyReturnWasResult?1:0))++historyIndex;
    else{input=historyReturn.expression;result=historyReturn.result;displayedComplex=historyReturn.complexValue;showImag=historyReturn.imagPart;fractionResultAvailable=historyReturn.fractionAvailable;fractionResultShown=historyReturn.fractionShown;fractionImproper=historyReturn.improper;lastFraction=historyReturn.fraction;showingResult=historyReturnWasResult;inputCursor=std::min(historyReturnCursor,input.size());historyIndex=-1;return;}
  }
  if(historyIndex>=0){const auto& h=history[historyIndex];input=h.expression;result=h.result;displayedComplex=h.complexValue;showImag=h.imagPart;fractionResultAvailable=h.fractionAvailable;fractionResultShown=h.fractionShown;fractionImproper=h.improper;lastFraction=h.fraction;inputCursor=input.size();showingResult=true;}
}
// Consolas' radical glyph resembles a bare tick at this size. Draw the
// vinculum separately over the argument, ending at its matching parenthesis.
void drawRadicalBars(Graphics& g, const std::wstring& text, Font& font, StringFormat& format, float x, float y){
  auto width=[&](size_t count){if(count==0)return 0.0f;RectF bounds;g.MeasureString(text.c_str(),(INT)count,&font,PointF(x,y),&format,&bounds);return bounds.Width;};
  Pen bar(Color(255,34,40,43),2.5f);
  for(size_t i=0;i+1<text.size();++i){
    if(text[i]!=L'\u221a' || text[i+1]!=L'(')continue;
    int depth=0;size_t end=text.size();
    for(size_t j=i+1;j<text.size();++j){if(text[j]==L'(')++depth;else if(text[j]==L')' && --depth==0){end=j+1;break;}}
    float start=x+width(i+1)-4.0f, stop=x+width(end);
    g.DrawLine(&bar,start-8.0f,y+14.0f,start,y+5.0f);
    g.DrawLine(&bar,start,y+5.0f,std::min(stop,x+550.0f),y+5.0f);
  }
}
void deleteInputToken(){
  if(showingResult){showingResult=false;inputCursor=input.size();return;}
  inputCursor=std::min(inputCursor,input.size());if(inputCursor>0){size_t start=previousToken(inputCursor);input.erase(start,inputCursor-start);inputCursor=start;historyIndex=-1;}
}
std::wstring completedExpression(const std::wstring& source){
  int balance=0;
  for(wchar_t c:source){if(c==L'(') ++balance; else if(c==L')' && --balance<0) throw std::runtime_error("parenthesis");}
  return source+std::wstring(balance,L')');
}
void press(const std::wstring& k){
  message.clear();
  if(formulaStage && k==L"AC"){formulaStage=0;shift=false;clearInput();result=L"0";return;}
  if(formulaStage==1){
    if(k==L"UP" || k==L"DOWN"){formulaIndex=(formulaIndex+(k==L"UP"?22:1))%23;formulaDigits.clear();return;}
    if(k.size()==1 && iswdigit(k[0])){formulaDigits+=k;if(formulaDigits.size()==2){int n=std::stoi(formulaDigits);formulaDigits.clear();if(n>=1&&n<=23)formulaIndex=n-1;else message=L"Syntax ERROR";}return;}
    if(k==L"EXE"){formulaStage=2;formulaVar=0;formulaValues.clear();clearInput();result=L"0";return;}
    return;
  }
  if(formulaStage==3){
    if(k==L"UP"||k==L"DOWN"){if(formulaResult.hasSecond)formulaSecond=!formulaSecond;return;}
    if(k==L"EXE"){formulaStage=2;formulaVar=0;formulaValues.clear();formulaSecond=false;clearInput();return;}
    return;
  }
  if(formulaStage==2 && k==L"EXE"){
    if(formulaLook){formulaLook=false;return;}
    try{double value=0;if(!input.empty()){std::wstring complete=completedExpression(input);Parser parser{complete,0,degree};value=parser.evaluate();}formulaValues.push_back(value);clearInput();++formulaVar;
      if(formulaVar==(int)wcslen(formulaSpecs[formulaIndex].vars)){formulaResult=calculateFormula(formulaIndex+1,formulaValues,degree);answer=formulaResult.first;result=format(answer);formulaSecond=false;formulaStage=3;}
    }catch(...){message=L"Math ERROR";formulaValues.clear();formulaVar=0;clearInput();}
    return;
  }
  if(pending!=Pending::None){
    int index=variableIndex(k);
    if(k==L"MPLUS" || index>=0){
      if(pending==Pending::Store){try{double v=answer; if(!input.empty()){std::wstring complete=completedExpression(input); Parser parser{complete,0,degree}; v=parser.evaluate();} if(index>=0)variables[index]=v; else memory=v; result=format(v);}catch(...){result=L"Error";}}
      else insertText(index>=0?std::wstring(1,L"ABCDXY"[index]):L"M");
    }
    pending=Pending::None; return;
  }
  if(menu!=Menu::None){
    if(k==L"AC" || k==L"ON"){menu=Menu::None; return;}
    if(k==L"LEFT" || k==L"RIGHT"){if(menu==Menu::Constants)menuPage=(menuPage+(k==L"RIGHT"?1:9))%10; else if(menu==Menu::RegVar)menuPage=(menuPage+(k==L"RIGHT"?1:2))%3;else if(menu==Menu::Mode || menu==Menu::Var || menu==Menu::Logic || menu==Menu::RegType || menu==Menu::RegMinMax || (menu==Menu::Sum&&regMode)) menuPage=1-menuPage; return;}
    if(k.size()!=1 || k[0]<L'1' || k[0]>L'6') return;
    int n=k[0]-L'0'; Menu selected=menu; menu=Menu::None;
    if(selected==Menu::Mode){
      if(n>=1 && n<=5){bool next=n==4; if(next!=statMode || (n==5)!=regMode){samples.clear();pairs.clear();} statMode=next; regMode=n==5;baseMode=n==3; complexMode=n==2; showImag=false; currentBase=10; clearInput();history.clear(); result=L"0";if(regMode){menu=Menu::RegType;menuPage=0;}}
      else message=L"Not implemented";
    } else if(selected==Menu::Setup){if(n==1 || n==2)degree=n==1; else message=L"Not implemented";}
    else if(selected==Menu::Constants){if(n<=4){std::wostringstream value; value<<std::setprecision(15)<<constantValues[menuPage*4+n-1]; insertText(L"("+value.str()+L")");}}
    else if(selected==Menu::Logic){if(n<=3){const wchar_t ops[2][3]={{L'\uE010',L'\uE011',L'\uE013'},{L'\uE012',L'\uE014',L'\uE015'}};insertText(ops[menuPage][n-1]);if(menuPage==1 && n>=2)insertText(L'(');} }
    else if(selected==Menu::RegType){if(menuPage==0&&n==1){clearInput();result=L"0";}else{message=L"Lin only";menu=Menu::RegType;}}
    else if(selected==Menu::RegRoot){if(n==1){menu=Menu::RegVar;menuPage=0;}else if(n==2){menu=Menu::RegMinMax;menuPage=0;}else if(n==3){menu=Menu::RegType;menuPage=0;}}
    else if(selected==Menu::RegVar){
      try{if(n>3)return;auto s=linearRegression(pairs);double values[3][3]={{s.meanX,s.sigmaX,s.sampleX},{s.meanY,s.sigmaY,s.sampleY},{s.a,s.b,s.r}};double value=values[menuPage][n-1];if(!std::isfinite(value))throw std::runtime_error("math");std::wostringstream out;out<<std::setprecision(15)<<value;insertText(L"("+out.str()+L")");}catch(...){message=L"Math ERROR";}
    }
    else if(selected==Menu::RegMinMax){if(pairs.empty()||n>2){message=L"No data";return;}double v=menuPage?pairs[0].second:pairs[0].first;for(const auto& p:pairs){double w=menuPage?p.second:p.first;v=n==1?std::min(v,w):std::max(v,w);}insertText(L"("+format(v)+L")");}
    else {
      if(selected==Menu::Sum && regMode){if(pairs.empty() || n>3){message=L"No data";return;}double v=0;for(const auto& p:pairs){if(menuPage==0)v+=n==1?p.first*p.first:n==2?p.first:1;else v+=n==1?p.second*p.second:n==2?p.second:p.first*p.second;}insertText(L"("+format(v)+L")");return;}
      double value=0; if(samples.empty()){message=L"No data"; return;}
      double sum=0, sq=0; for(double x:samples){sum+=x; sq+=x*x;}
      if(selected==Menu::Sum){if(n==1)value=sq; else if(n==2)value=sum; else if(n==3)value=(double)samples.size(); else return;}
      else if(menuPage==1){if(n==1)value=*std::min_element(samples.begin(),samples.end()); else if(n==2)value=*std::max_element(samples.begin(),samples.end()); else return;}
      else {if(n==1)value=sum/samples.size(); else if(n==2 || n==3){if(n==3 && samples.size()<2){message=L"Math ERROR"; return;} double ss=0; for(double x:samples)ss+=(x-sum/samples.size())*(x-sum/samples.size()); value=sqrt(ss/(samples.size()-(n==3?1:0)));} else return;}
      insertText(L"("+format(value)+L")");
    }
    return;
  }
  if(k==L"SHIFT"){shift=!shift; alpha=false; return;}
  if(k==L"ALPHA"){alpha=!alpha; shift=false; return;}
  bool sh=shift, al=alpha; shift=false; alpha=false;
  if(al){int index=variableIndex(k); if(index>=0)insertText(L"ABCDXY"[index]); else if(k==L"MPLUS") insertText(L"M"); else message=L"Not implemented"; return;}
  if(k==L"RCL"){pending=sh?Pending::Store:Pending::Recall; return;}
  if(k==L"HYP" && !sh && !baseMode){hyperbolic=true; return;}
  if(k==L"MODE"){menu=sh?Menu::Setup:Menu::Mode; menuPage=0; return;}
  if(k==L"FMLA" && !sh && !formulaStage){formulaStage=1;formulaIndex=0;formulaDigits.clear();formulaLook=false;clearInput();result=L"0";return;}
  if(k==L"FMLA" && sh && formulaStage==2){formulaLook=!formulaLook;return;}
  if(sh && k==L"7"){menu=Menu::Constants; menuPage=0; return;}
  if(sh && (statMode||regMode) && (k==L"1" || k==L"2")){menu=k==L"1"?Menu::Sum:regMode?Menu::RegRoot:Menu::Var; menuPage=0; return;}
  if(k==L"ABC"){
    if(showingResult && fractionResultAvailable){
      if(sh){bool next=!fractionImproper;std::wstring value=fractionText(lastFraction,next);if(!value.empty()){fractionImproper=next;fractionResultShown=true;result=value;}}
      else if(fractionResultShown){fractionResultShown=false;result=format(answer);}
      else {std::wstring value=fractionText(lastFraction,fractionImproper);if(!value.empty()){fractionResultShown=true;result=value;}}
    }else if(!showingResult && !sh && !baseMode && !complexMode){insertText(L'\u2310');}
    else message=L"Not implemented";
    return;
  }
  if(complexMode && sh && k==L"EXE"){showImag=!showImag;result=format(showImag?displayedComplex.imag():displayedComplex.real());return;}
  if(complexMode && !sh && k==L"ENG"){insertText(L"i");return;}
  if(complexMode && sh && (k==L"(" || k==L")" || k==L",")){insertText(k==L"("?L"arg(":k==L")"?L"abs(":L"conj(");return;}
  if(sh && !baseMode && !complexMode && (k==L"*" || k==L"/")){insertText(k==L"*"?L'\uE000':L'\uE001');return;}
  if(sh && k!=L"EXP" && k!=L"SIN" && k!=L"COS" && k!=L"TAN" && k!=L"LOG" && k!=L"LN" && k!=L"CUBE" && k!=L"RECIP" && k!=L"MPLUS" && k!=L"("){message=L"Not implemented"; return;}
  if(k==L"AC" || k==L"ON"){clearInput(); result=L"0"; return;}
  if(!formulaStage && (k==L"LEFT"||k==L"RIGHT"||k==L"UP"||k==L"DOWN")){replayKey(k);return;}
  if(k==L"DEL"){deleteInputToken(); return;}
  if(baseMode && !sh){
    if(k==L"RECIP"){menu=Menu::Logic;menuPage=0;return;}
    int next=k==L"SQR"?10:k==L"POW"?16:k==L"LOG"?2:k==L"LN"?8:0;
    if(next){try{if(!input.empty()){std::wstring complete=completedExpression(input); BaseParser parser{complete,0,currentBase}; answer=(double)parser.evaluate(); clearInput();} result=formatBase((int64_t)answer,next); currentBase=next;}catch(...){result=L"Math ERROR";} return;}
    if(currentBase==16){const wchar_t* hexKey[]={L"NEG",L"DMS",L"HYP",L"SIN",L"COS",L"TAN"}; for(int i=0;i<6;i++)if(k==hexKey[i]){insertText(wchar_t(L'A'+i));return;}}
    if(k.size()==1 && iswdigit(k[0]) && k[0]-L'0'>=currentBase)return;
    if(k==L".")return;
  }
  if(k==L"EXE"){if(input.empty())return;try{std::wstring complete=completedExpression(input); if(baseMode){BaseParser parser{complete,0,currentBase}; answer=(double)parser.evaluate(); result=formatBase((int64_t)answer,currentBase);} else if(complexMode){ComplexParser parser{complete,0}; complexAnswer=parser.evaluate(); if(std::abs(complexAnswer.real())<1e-14*std::abs(complexAnswer))complexAnswer.real(0);if(std::abs(complexAnswer.imag())<1e-14*std::abs(complexAnswer))complexAnswer.imag(0);displayedComplex=complexAnswer;answer=complexAnswer.real();showImag=false;result=format(answer);} else {Parser parser{complete,0,degree}; answer=parser.evaluate(); result=formatFractionResult(complete,answer);}rememberResult();}catch(...){result=L"Error";} return;}
  if(k==L"MPLUS"){
    if(regMode){try{size_t comma=input.find(L',');if(comma==std::wstring::npos || input.find(L',',comma+1)!=std::wstring::npos)throw std::runtime_error("syntax");std::wstring x=completedExpression(input.substr(0,comma)),y=completedExpression(input.substr(comma+1));Parser xp{x,0,degree},yp{y,0,degree};std::pair<double,double> value{xp.evaluate(),yp.evaluate()};if(sh){auto it=std::find(pairs.rbegin(),pairs.rend(),value);if(it!=pairs.rend())pairs.erase(std::next(it).base());}else{if(pairs.size()>=40)throw std::runtime_error("full");pairs.push_back(value);}result=L"n="+std::to_wstring(pairs.size());clearInput();}catch(...){result=L"Error";}return;}
    try{double v=answer; if(!showingResult && !input.empty()){std::wstring complete=completedExpression(input); Parser parser{complete,0,degree}; v=parser.evaluate();}
      if(statMode){if(sh){auto it=std::find(samples.rbegin(),samples.rend(),v); if(it!=samples.rend())samples.erase(std::next(it).base());} else samples.push_back(v); result=L"n="+std::to_wstring(samples.size()); clearInput();}
      else {double next=checkedCalculatorValue(memory+(sh?-v:v));memory=next;answer=v;result=format(v);showingResult=true;inputCursor=input.size();historyIndex=-1;fractionResultAvailable=false;fractionResultShown=false;}
    }catch(...){result=L"Error";} return;
  }
  if(sh && k==L"("){insertText(L"%"); return;}
  if(regMode && k==L","){insertText(L",");return;}
  if(k.size()==1 && (iswdigit(k[0]) || k==L"." || k==L"+" || k==L"-" || k==L"*" || k==L"/" || k==L"(" || k==L")")){insertText(k); return;}
  if(k==L"ANS") insertText(L"Ans");
  else if(k==L"EXP" && sh) insertText(L"pi");
  else if(k==L"EXP") insertText(L"e");
  else if(k==L"NEG") insertText(L"-");
  else if(k==L"POW") insertText(L"^(");
  else if(k==L"SQR") insertText(L"^2");
  else if(k==L"CUBE") insertText(sh?L"cbrt(":L"^3");
  else if(k==L"RECIP"){if(input.empty()&&!showingResult)insertText(L"Ans"); insertText(sh?L"!":L"~");}
  else if(k==L"SIN" || k==L"COS" || k==L"TAN"){
    std::wstring fn=k==L"SIN"?L"sin":k==L"COS"?L"cos":L"tan";
    if(hyperbolic)fn+=L"h"; if(sh)fn=L"a"+fn; hyperbolic=false; insertText(fn+L"(");
  }
  else if(k==L"SQRT") insertText(L"sqrt(");
  else if(k==L"LOG") insertText(sh?L"powten(":L"log(");
  else if(k==L"LN") insertText(sh?L"exp(":L"ln(");
  else message=L"Not implemented";
}

LRESULT CALLBACK windowProc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
  switch(msg){
  case WM_LBUTTONDOWN:{RECT r; GetClientRect(h,&r); float scale=std::min(r.right/881.f,r.bottom/1785.f); float ox=(r.right-881*scale)/2, oy=(r.bottom-1785*scale)/2; int x=(int)((GET_X_LPARAM(lp)-ox)/scale), y=(int)((GET_Y_LPARAM(lp)-oy)/scale); for(auto& k:keys) if(x>=k.x&&x<k.x+k.w&&y>=k.y&&y<k.y+k.h){press(k.id); InvalidateRect(h,nullptr,FALSE); break;} return 0;}
  case WM_KEYDOWN:{const wchar_t* id=wp==VK_LEFT?L"LEFT":wp==VK_RIGHT?L"RIGHT":wp==VK_UP?L"UP":wp==VK_DOWN?L"DOWN":nullptr;if(id){press(id);InvalidateRect(h,nullptr,FALSE);return 0;}break;}
  case WM_CHAR:{wchar_t c=(wchar_t)wp; if(c==13)press(L"EXE"); else if(c==8)press(L"DEL"); else if(c==27)press(L"AC"); else if(wcschr(L"0123456789.+-*/()",c))press(std::wstring(1,c)); InvalidateRect(h,nullptr,FALSE); return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_PAINT:{PAINTSTRUCT ps; HDC dc=BeginPaint(h,&ps); RECT r; GetClientRect(h,&r); if(r.right<=0 || r.bottom<=0){EndPaint(h,&ps); return 0;} HDC buffer=CreateCompatibleDC(dc); HBITMAP bitmap=CreateCompatibleBitmap(dc,r.right,r.bottom); HGDIOBJ previous=SelectObject(buffer,bitmap); {
    Graphics g(buffer); g.Clear(Color(255,233,234,236)); g.SetInterpolationMode(InterpolationModeHighQualityBicubic); float s=std::min(r.right/881.f,r.bottom/1785.f); float ox=(r.right-881*s)/2,oy=(r.bottom-1785*s)/2; g.TranslateTransform(ox,oy); g.ScaleTransform(s,s); if(face && face->GetLastStatus()==Ok)g.DrawImage(face,0,0,881,1785);
    LinearGradientBrush bg(PointF(145,288),PointF(145,533),Color(255,210,217,202),Color(255,184,194,180)); SolidBrush ink(Color(255,37,44,40)); g.FillRectangle(&bg,145,288,588,245);
    FontFamily family(L"Consolas"); Font statusFont(&family,24), top(&family,43), big(&family,67); StringFormat left; left.SetTrimming(StringTrimmingNone); StringFormat right; right.SetAlignment(StringAlignmentFar); right.SetTrimming(StringTrimmingNone); right.SetFormatFlags(StringFormatFlagsNoWrap);
    std::wstring status=(shift?L"S ":alpha?L"A ":L"")+std::wstring(regMode?L"REG ":statMode?L"SD ":baseMode?L"BASE ":complexMode?L"CMPLX ":L"")+(baseMode?(currentBase==16?L"HEX":currentBase==2?L"BIN":currentBase==8?L"OCT":L"DEC"):(degree?L"D":L"R"))+(memory!=0?L" M":L"")+(complexMode&&showImag?L" i":L""); g.DrawString(status.c_str(),-1,&statusFont,PointF(158,299),&ink);
    std::wstring upper=displayInput(input), shown=message.empty()?result:message;
    if(formulaStage==1){upper=std::to_wstring(formulaIndex+1)+L":"+formulaSpecs[formulaIndex].name;shown=formulaDigits.empty()?L"EXE":formulaDigits;}
    else if(formulaStage==2){upper=formulaLook?formulaSpecs[formulaIndex].look:std::wstring(1,formulaSpecs[formulaIndex].vars[formulaVar])+L"? "+displayInput(input);shown=message;}
    else if(formulaStage==3){upper=formulaSecond?L"x2":formulaSpecs[formulaIndex].result;shown=format(formulaSecond?formulaResult.second:formulaResult.first);}
    else if(menu!=Menu::None){if(menu==Menu::Mode){upper=menuPage?L"SD  REG  PRGM":L"COMP CMPLX BASE"; shown=menuPage?L"4   5   6":L"1   2   3";} else if(menu==Menu::Setup){upper=L"Deg  Rad  Gra";shown=L"1   2   3";} else if(menu==Menu::RegType){upper=menuPage?L"Inv Quad AB-Exp":L"Lin Log Exp Pwr";shown=menuPage?L"1  2  3":L"1  2  3  4";} else if(menu==Menu::RegRoot){upper=L"VAR MINMAX TYPE";shown=L"1   2   3";} else if(menu==Menu::RegVar){upper=menuPage==0?L"xMean xSigma sx":menuPage==1?L"yMean ySigma sy":L"a    b    r";shown=L"1   2   3";} else if(menu==Menu::RegMinMax){upper=menuPage?L"minY maxY":L"minX maxX";shown=L"1   2";} else if(menu==Menu::Sum){upper=regMode&&menuPage?L"sumY2 sumY sumXY":L"sumX2 sumX n";shown=L"1   2   3";} else if(menu==Menu::Constants){upper=L""; for(int i=0;i<4;i++){if(i)upper+=L" "; upper+=constantNames[menuPage*4+i];} shown=L"1  2  3  4";} else if(menu==Menu::Logic){upper=menuPage?L"xor Not Neg":L"and or xnor"; shown=L"1   2   3";} else {upper=menuPage?L"minX maxX":L"mean  sigma  s"; shown=menuPage?L"1   2":L"1   2   3";}}
    int visibleCursor=-1;size_t start=0;
    if(!formulaStage && menu==Menu::None && !showingResult){size_t cursor=displayInput(input.substr(0,std::min(inputCursor,input.size()))).size();if(upper.size()>16)start=std::min(cursor>15?cursor-15:0,upper.size()-16);visibleCursor=(int)(cursor-start);}
    else if(upper.size()>16 && menu==Menu::None && !formulaStage)start=upper.size()-16;
    if(upper.size()>16)upper=upper.substr(start,16);
    drawDotMatrix(g,upper,165,344,visibleCursor);
    if(!drawSegmentResult(g,shown,705,422,545,77)){
      RectF measured; g.MeasureString(shown.c_str(),-1,&big,PointF(0,0),&right,&measured);
      float resultSize=measured.Width>535?67.0f*535.0f/measured.Width:67.0f;
      Font resultFont(&family,resultSize); g.DrawString(shown.c_str(),-1,&resultFont,RectF(160,420,545,86),&right,&ink);
    }
    } BitBlt(dc,0,0,r.right,r.bottom,buffer,0,0,SRCCOPY); SelectObject(buffer,previous); DeleteObject(bitmap); DeleteDC(buffer); EndPaint(h,&ps); return 0;}
  case WM_DESTROY:PostQuitMessage(0);return 0;
  } return DefWindowProc(h,msg,wp,lp);
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR,int show){
  GdiplusStartupInput gi; ULONG_PTR token; GdiplusStartup(&token,&gi,nullptr);
  wchar_t path[MAX_PATH]; GetModuleFileNameW(nullptr,path,MAX_PATH); std::wstring dir(path); dir=dir.substr(0,dir.find_last_of(L"\\/")); face=Image::FromFile((dir+L"\\face.png").c_str()); makeKeys();
  WNDCLASSEXW wc{}; wc.cbSize=sizeof(wc); wc.lpfnWndProc=windowProc; wc.hInstance=instance; wc.lpszClassName=L"NativeCalculator"; wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
  wc.hIcon=(HICON)LoadImageW(instance,MAKEINTRESOURCEW(101),IMAGE_ICON,GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),LR_DEFAULTCOLOR);
  wc.hIconSm=(HICON)LoadImageW(instance,MAKEINTRESOURCEW(101),IMAGE_ICON,GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),LR_DEFAULTCOLOR);
  RegisterClassExW(&wc);
  HWND h=CreateWindowW(wc.lpszClassName,L"FX-50FH II — C++ prototype",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,440,860,nullptr,nullptr,instance,nullptr); ShowWindow(h,show); MSG m; while(GetMessage(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);} delete face; GdiplusShutdown(token); return 0;
}
