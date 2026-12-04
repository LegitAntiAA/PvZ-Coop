#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include <utility>
namespace LawnFusion {
// Actual MaLiangCanvasData256. Color32 words are RGBA little-endian, texture
// rows bottom-to-top. The local editor is presentation, not a simulation clock.
struct SourcePaintPoint210_41 {float x=0,y=0;};
struct SourcePaintCanvas210_41 {
 static constexpr int resolution=256;static constexpr uint32_t white=0xffffffffu;
 std::vector<uint32_t> pixels=std::vector<uint32_t>(65536,white);
 std::vector<std::vector<uint32_t>> undo,redo;std::vector<uint32_t> shapeBase;
 uint32_t color=0xff2a3327u,revision=0;int radius=3;bool eraser=false,painting=false,hasPrevious=false;SourcePaintPoint210_41 previous;
 static bool Inside(SourcePaintPoint210_41 p){return std::isfinite(p.x)&&std::isfinite(p.y)&&p.x>=0&&p.x<=1&&p.y>=0&&p.y<=1;}
 static SourcePaintPoint210_41 Pixel(SourcePaintPoint210_41 p){return {(std::clamp)(p.x,0.f,1.f)*255.f,(std::clamp)(p.y,0.f,1.f)*255.f};}
 static unsigned Index(SourcePaintPoint210_41 p){p=Pixel(p);return unsigned(std::nearbyint(p.y))*256+unsigned(std::nearbyint(p.x));}
 void Remember(){undo.push_back(pixels);if(undo.size()>24)undo.erase(undo.begin());redo.clear();}
 void End(){painting=hasPrevious=false;shapeBase.clear();}
 void Line(SourcePaintPoint210_41 a,SourcePaintPoint210_41 b){const int r=(std::clamp)(radius,1,16);const float dx=b.x-a.x,dy=b.y-a.y;
  const int count=(std::max)(1,int(std::ceil(std::sqrt(dx*dx+dy*dy)/(std::max)(1.f,float(r)*.5f))));const uint32_t ink=eraser?white:color;
  for(int n=0;n<=count;++n){const float t=float(n)/float(count),x=a.x+t*dx,y=a.y+t*dy;
   const int x0=(std::max)(0,int(std::floor(x-r))),x1=(std::min)(255,int(std::ceil(x+r))),y0=(std::max)(0,int(std::floor(y-r))),y1=(std::min)(255,int(std::ceil(y+r)));
   for(int yy=y0;yy<=y1;++yy)for(int xx=x0;xx<=x1;++xx){const float ex=float(xx)-x,ey=float(yy)-y;if(ex*ex+ey*ey<=float(r*r))pixels[unsigned(yy)*256+unsigned(xx)]=ink;}
  }
 }
 void Begin(SourcePaintPoint210_41 p){if(painting)return;Remember();painting=true;hasPrevious=false;if(!Inside(p))return;p=Pixel(p);Line(p,p);previous=p;hasPrevious=true;++revision;}
 void Paint(SourcePaintPoint210_41 p){if(!painting)return;if(!Inside(p)){hasPrevious=false;return;}p=Pixel(p);Line(hasPrevious?previous:p,p);previous=p;hasPrevious=true;++revision;}
 void BeginShape(){End();Remember();shapeBase=pixels;}
 void Ellipse(SourcePaintPoint210_41 a,SourcePaintPoint210_41 b){const float cx=(a.x+b.x)*.5f,cy=(a.y+b.y)*.5f,rx=std::abs(b.x-a.x)*.5f,ry=std::abs(b.y-a.y)*.5f;
  if(rx<.5f||ry<.5f){Line(a,b);return;}const int r=(std::clamp)(radius,1,16);const int count=(std::max)(12,int(std::ceil((std::max)(rx,ry)*6.2831855f/(std::max)(1.f,float(r)*.5f))));
  SourcePaintPoint210_41 first{cx+rx,cy},last=first;for(int n=1;n<=count;++n){const float angle=float(n)/float(count)*6.2831855f;const SourcePaintPoint210_41 next=n==count?first:SourcePaintPoint210_41{cx+std::cos(angle)*rx,cy+std::sin(angle)*ry};Line(last,next);last=next;}
 }
 void PreviewShape(SourcePaintPoint210_41 a,SourcePaintPoint210_41 b,int tool){if(shapeBase.size()!=65536)return;pixels=shapeBase;a=Pixel(a);b=Pixel(b);
  if(tool==3){Line(a,{b.x,a.y});Line({b.x,a.y},b);Line(b,{a.x,b.y});Line({a.x,b.y},a);}else if(tool==6)Ellipse(a,b);else Line(a,b);++revision;
 }
 uint32_t Sample(SourcePaintPoint210_41 p)const{return pixels[Index(p)];}
 void Fill(SourcePaintPoint210_41 p){End();const unsigned first=Index(p);const uint32_t old=pixels[first];if(old==color)return;Remember();pixels[first]=color;std::vector<unsigned>queue{first};size_t cursor=0;
  const auto visit=[&](unsigned i){if(pixels[i]==old){pixels[i]=color;queue.push_back(i);}};
  while(cursor<queue.size()){const unsigned i=queue[cursor++],x=i%256;if(x)visit(i-1);if(x<255)visit(i+1);if(i>=256)visit(i-256);if(i<65536-256)visit(i+256);}++revision;
 }
 void Clear(){End();Remember();std::fill(pixels.begin(),pixels.end(),white);++revision;}
 void Undo(){End();if(undo.empty())return;redo.push_back(std::move(pixels));pixels=std::move(undo.back());undo.pop_back();++revision;}
 void Redo(){End();if(redo.empty())return;undo.push_back(std::move(pixels));pixels=std::move(redo.back());redo.pop_back();++revision;}
 std::vector<uint32_t> SpritePixels()const{auto out=pixels;for(auto&c:out)if((c&0xffffffu)==0xffffffu)c=0;return out;}
};
// Lossless transport representation, not a gameplay resolution or pool filter.
// Each run is positive U16 length + RGBA U32. Exactly65536 decoded pixels.
inline std::vector<uint8_t> EncodeSourcePaintRle210_41(const std::vector<uint32_t>&pixels){std::vector<uint8_t>out;if(pixels.size()!=65536)return out;
 for(size_t i=0;i<pixels.size();){const uint32_t color=pixels[i];size_t end=i+1;while(end<pixels.size()&&end-i<65535&&pixels[end]==color)++end;const uint16_t length=uint16_t(end-i);out.push_back(uint8_t(length));out.push_back(uint8_t(length>>8));for(unsigned n=0;n<4;++n)out.push_back(uint8_t(color>>(n*8)));i=end;}return out;
}
inline bool DecodeSourcePaintRle210_41(const std::vector<uint8_t>&bytes,std::vector<uint32_t>&out){if(bytes.empty()||bytes.size()>393216||bytes.size()%6)return false;std::vector<uint32_t>pixels;pixels.reserve(65536);
 for(size_t i=0;i<bytes.size();i+=6){const uint16_t length=uint16_t(bytes[i])|(uint16_t(bytes[i+1])<<8);const uint32_t color=uint32_t(bytes[i+2])|(uint32_t(bytes[i+3])<<8)|(uint32_t(bytes[i+4])<<16)|(uint32_t(bytes[i+5])<<24);
  if(!length||pixels.size()+length>65536||(color&0xffffffu)==0xffffffu)return false;pixels.insert(pixels.end(),length,color);
 }if(pixels.size()!=65536)return false;out=std::move(pixels);return true;
}
}
