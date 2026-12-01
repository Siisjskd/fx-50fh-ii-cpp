#pragma once
#include "lcd-font.h"

// Logical coordinates match the calculator faceplate, not screen pixels.
void drawDotMatrix(Gdiplus::Graphics& g,const std::wstring& text,float x,float y,int cursor){
  Gdiplus::SolidBrush ink(Gdiplus::Color(255,37,44,40));
  const float pitch=33.0f,dotW=5.0f,dotH=6.8f;
  for(size_t i=0;i<text.size() && i<16;++i){
    const uint8_t* rows=lcdGlyph(text[i]);
    for(int row=0;row<7;++row)for(int col=0;col<5;++col)
      if(rows[row]&(1<<(4-col)))g.FillRectangle(&ink,x+i*pitch+col*dotW,y+row*dotH,dotW,dotH);
    if(text[i]==L'\u221a' && i+1<text.size() && text[i+1]==L'('){
      int depth=0;size_t end=text.size();for(size_t j=i+1;j<text.size();++j){if(text[j]==L'(')++depth;else if(text[j]==L')'&&--depth==0){end=j+1;break;}}
      g.FillRectangle(&ink,x+i*pitch+4*dotW,y-3.0f,std::min(16.0f,(float)end)*pitch-i*pitch-4*dotW,3.0f);
    }
  }
  if(cursor>=0 && cursor<16)g.FillRectangle(&ink,x+cursor*pitch,y+51.0f,25.0f,3.5f);
}

bool drawSegmentResult(Gdiplus::Graphics& g,const std::wstring& text,float right,float y,float maxWidth,float height){
  if(text.empty())return true;
  int cells=0,points=0;
  for(wchar_t c:text){if(c==L'.'){++points;continue;}if((c>=L'0'&&c<=L'9')||(c>=L'A'&&c<=L'F')||c==L'e'||c==L'-'||c==L'+'||c==L'\u2310')++cells;else return false;}
  if(!cells)return false;
  const float scale=std::min(1.0f,maxWidth/(cells*43.0f+points*5.0f));
  float h=height*scale,w=34.0f*scale,t=6.0f*scale,gap=1.3f*scale,pitch=43.0f*scale;
  float x=right-(cells*43.0f+points*5.0f)*scale;
  Gdiplus::SolidBrush ink(Gdiplus::Color(255,37,44,40));
  auto segment=[&](float x0,float y0,float x1,float y1,bool horizontal){
    Gdiplus::PointF p[6];
    if(horizontal){float cy=(y0+y1)/2;p[0]={x0+t/2,y0};p[1]={x1-t/2,y0};p[2]={x1,cy};p[3]={x1-t/2,y1};p[4]={x0+t/2,y1};p[5]={x0,cy};}
    else{float cx=(x0+x1)/2;p[0]={cx,y0};p[1]={x1,y0+t/2};p[2]={x1,y1-t/2};p[3]={cx,y1};p[4]={x0,y1-t/2};p[5]={x0,y0+t/2};}
    g.FillPolygon(&ink,p,6);
  };
  for(wchar_t c:text){
    if(c==L'.'){g.FillEllipse(&ink,x-3*scale,y+h-6*scale,5*scale,5*scale);x+=5*scale;continue;}
    if(c==L'\u2310'){g.FillRectangle(&ink,x,y+h*0.34f,w,t);g.FillRectangle(&ink,x,y+h*0.34f,t,h*0.35f);x+=pitch;continue;}
    int mask=0;static const int digits[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
    if(c>=L'0'&&c<=L'9')mask=digits[c-L'0'];else if(c==L'-')mask=0x40;else if(c==L'+')mask=0x40;else if(c==L'e'||c==L'E')mask=0x79;else if(c==L'A')mask=0x77;else if(c==L'B')mask=0x7c;else if(c==L'C')mask=0x39;else if(c==L'D')mask=0x5e;else if(c==L'F')mask=0x71;
    if(mask&1)segment(x+t/2,y,x+w-t/2,y+t,true);
    if(mask&2)segment(x+w-t,y+t/2+gap,x+w,y+h/2-gap,false);
    if(mask&4)segment(x+w-t,y+h/2+gap,x+w,y+h-t/2-gap,false);
    if(mask&8)segment(x+t/2,y+h-t,x+w-t/2,y+h,true);
    if(mask&16)segment(x,y+h/2+gap,x+t,y+h-t/2-gap,false);
    if(mask&32)segment(x,y+t/2+gap,x+t,y+h/2-gap,false);
    if(mask&64)segment(x+t/2,y+h/2-t/2,x+w-t/2,y+h/2+t/2,true);
    if(c==L'+')g.FillRectangle(&ink,x+w/2-t/2,y+h/2-t*1.5f,t,t*3);
    x+=pitch;
  }
  return true;
}
