#pragma once
#include <vector>
#include <utility>
#include <cmath>
#include <stdexcept>
#include <limits>

struct LinearRegression {
  double meanX, meanY, sigmaX, sigmaY, sampleX, sampleY, a, b, r;
};

LinearRegression linearRegression(const std::vector<std::pair<double,double>>& data) {
  if(data.empty()) throw std::runtime_error("insufficient data");
  double x=0,y=0; for(const auto& p:data){x+=p.first;y+=p.second;}
  const double n=(double)data.size(), mx=x/n,my=y/n;
  double xx=0,yy=0,xy=0;
  for(const auto& p:data){double dx=p.first-mx,dy=p.second-my;xx+=dx*dx;yy+=dy*dy;xy+=dx*dy;}
  double nan=std::numeric_limits<double>::quiet_NaN();
  double b=xx>0?xy/xx:nan;
  return {mx,my,std::sqrt(xx/n),std::sqrt(yy/n),n>1?std::sqrt(xx/(n-1)):nan,n>1?std::sqrt(yy/(n-1)):nan,my-b*mx,b,(xx>0&&yy>0)?xy/std::sqrt(xx*yy):nan};
}
