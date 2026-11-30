#pragma once
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

struct FormulaSpec { const wchar_t* name; const wchar_t* vars; const wchar_t* result; const wchar_t* look; };
const FormulaSpec formulaSpecs[]={
 {L"Quadratic",L"abc",L"x1",L"ax2+bx+c=0"},{L"Cosine",L"bcT",L"a",L"a=sqrt(b2+c2-2bc cosT)"},
 {L"Heron",L"abc",L"S",L"S=sqrt(s(s-a)(s-b)(s-c))"},{L"Normal P",L"x",L"P",L"P(x)"},{L"Normal Q",L"x",L"Q",L"Q(x)"},
 {L"Coulomb",L"Qqr",L"F",L"F=Qq/(4 pi e0 r2)"},{L"Resistance",L"rlS",L"R",L"R=rl/S"},
 {L"Magnetic",L"IBlT",L"F",L"F=IBl sinT"},{L"RC Circuit",L"VCRt",L"v",L"v=V exp(-t/CR)"},
 {L"VoltageGain",L"Ee",L"G",L"G=20log(e/E)"},{L"LRC Series",L"RfLC",L"Z",L"Z=sqrt(R2+(wL-1/wC)2)"},
 {L"LRC Parallel",L"RfLC",L"Z",L"Z=1/sqrt(1/R2+(wC-1/wL)2)"},{L"Oscillation",L"LC",L"f",L"f=1/(2pi sqrt(LC))"},
 {L"DropDistance",L"vt",L"s",L"s=vt+gt2/2"},{L"Pendulum",L"l",L"t",L"t=2pi sqrt(l/g)"},
 {L"SpringPend",L"mk",L"t",L"t=2pi sqrt(m/k)"},{L"Doppler",L"fvus",L"f",L"f=f(v-u)/(v-s)"},
 {L"IdealGas",L"nTV",L"P",L"P=nRT/V"},{L"Centrifugal",L"mvr",L"F",L"F=mv2/r"},
 {L"ElasticEnergy",L"Kx",L"u",L"u=Kx2/2"},{L"Bernoulli",L"vzrp",L"c",L"c=v2/2+p/r+gz"},
 {L"StadiaHeight",L"KClT",L"h",L"h=Kl sin2T/2+C sinT"},{L"StadiaDist",L"KClT",L"s",L"s=Kl cos2T+C cosT"}
};
struct FormulaResult {double first;double second;bool hasSecond;};
FormulaResult calculateFormula(int id,const std::vector<double>& v,bool deg){
 const double pi=3.14159265358979323846,g=9.80665,epsilon=8.854187817e-12;
 auto require=[](bool ok){if(!ok)throw std::runtime_error("math");};
 auto angle=[&](double a){return deg?a*pi/180:a;};
 auto positive=[&](){for(double x:v)require(x>0);};
 double a=v[0],b=v.size()>1?v[1]:0,c=v.size()>2?v[2]:0,d=v.size()>3?v[3]:0,z=0;
 switch(id){
 case 1:{require(a!=0);double disc=b*b-4*a*c;require(disc>=0);return {(-b+sqrt(disc))/(2*a),(-b-sqrt(disc))/(2*a),true};}
 case 2:require(a>0&&b>0&&c>0&&c<=180);z=sqrt(a*a+b*b-2*a*b*cos(angle(c)));break;
 case 3:{require(a+b>c&&b+c>a&&c+a>b);double s=(a+b+c)/2;z=sqrt(s*(s-a)*(s-b)*(s-c));break;}
 case 4:case 5:{require(a>=0&&a<1e50);double t=1/(1+0.2316419*a),power=t,sum=0;const double p[]={0.319381530,-0.356563782,1.781477937,-1.821255978,1.330274429};for(double k:p){sum+=k*power;power*=t;} z=1-exp(-a*a/2)/sqrt(2*pi)*sum;if(id==5)z-=0.5;break;}
 case 6:require(c>0);z=a*b/(4*pi*epsilon*c*c);break;
 case 7:positive();z=a*b/c;break;
 case 8:require(c>0&&fabs(d)<=90);z=a*b*c*sin(angle(d));break;
 case 9:require(b>0&&c>0&&d>0);z=a*exp(-d/(b*c));break;
 case 10:require(a!=0&&b/a>0);z=20*log10(b/a);break;
 case 11:{positive();double w=2*pi*b;z=hypot(a,w*c-1/(w*d));break;}
 case 12:{positive();double w=2*pi*b;z=1/hypot(1/a,w*d-1/(w*c));break;}
 case 13:positive();z=1/(2*pi*sqrt(a*b));break;
 case 14:require(b>0);z=a*b+g*b*b/2;break;
 case 15:positive();z=2*pi*sqrt(a/g);break;
 case 16:positive();z=2*pi*sqrt(a/b);break;
 case 17:require(a>0&&b!=d&&(b-c)/(b-d)>0);z=a*(b-c)/(b-d);break;
 case 18:positive();z=a*8.314472*b/c;break;
 case 19:positive();z=a*b*b/c;break;
 case 20:positive();z=a*b*b/2;break;
 case 21:positive();z=a*a/2+d/c+g*b;break;
 case 22:require(c>0&&d>0&&d<90);z=a*c*sin(2*angle(d))/2+b*sin(angle(d));break;
 case 23:require(c>0&&d>0&&d<90);z=a*c*pow(cos(angle(d)),2)+b*cos(angle(d));break;
 default:throw std::runtime_error("formula");
 }
 require(std::isfinite(z)&&fabs(z)<1e100);return {z,0,false};
}
