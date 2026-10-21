#pragma once
#include "tile_stream_code.hpp"
namespace fury::streaming {
constexpr uint32_t magic=0x53544642;
inline bool wrapper(const Bytes& b,uint32_t at){return at+36<=b.size()&&get32(b,at+4)==magic;}
inline std::vector<int> plan(const Document& d,std::array<bool,896>& reserved){
 reserved.fill(false);reserved[0]=true;for(auto& [id,pixels]:d.animatedTiles){need(id<896,"An original animation overlaps the screen-map buffers.");reserved[id]=true;}
 for(auto& l:d.layers)if(l.handler!=0x8008087)for(auto& c:l.chunks)for(int n=0;n<1024;n++){int id=c.bpt==2?tileIndex(get16(c.data,n*2)):c.data[n];need(id<896,"Paging requires a normal text layer for extended tiles.");reserved[id]=true;}
 std::vector<int> budgets(4);for(auto& l:d.layers){if(l.handler!=0x8008087||l.chunks.empty())continue;need(l.chunks[0].bpt==2,"A normal text layer must have 16-bit cells.");int w=l.cols*32,h=l.rows*32;std::vector<int> cells(w*h);for(int y=0;y<h;y++)for(int x=0;x<w;x++){auto& c=l.chunks[(y/32)*l.cols+x/32];cells[y*w+x]=tileIndex(get16(c.data,((y%32)*32+x%32)*2));need(cells[y*w+x]<d.tileCount||d.animatedTiles.count(cells[y*w+x]),"Map references a missing extended tile.");}
 // Exact maximum for a 31 by 21 hardware viewport, including sub-tile scrolling.
 for(int y=-20;y<h;y++){std::vector<int> counts(16384);int distinct=0;auto column=[&](int x,int delta){if(x<0||x>=w)return;for(int yy=std::max(0,y);yy<std::min(h,y+21);yy++){int id=cells[yy*w+x];if(id<896&&reserved[id])continue;int before=counts[id];counts[id]+=delta;if(!before&&counts[id])distinct++;else if(before&&!counts[id])distinct--;}};for(int x=0;x<31;x++)column(x,1);budgets[l.index]=std::max(budgets[l.index],distinct);for(int x=1;x<w;x++){column(x-1,-1);column(x+30,1);budgets[l.index]=std::max(budgets[l.index],distinct);}}
 }
 int available=int(std::count(reserved.begin(),reserved.end(),false)),needed=0;for(auto n:budgets)needed+=n;
 need(needed<=available,"This view uses more distinct tiles at once than GBA video memory can display. Room paging supports more total tiles; reduce overlapping detail across layers in this view.");return budgets;
}
template<class Append,class Pack>inline void write(Bytes& out,Bytes& root,const Document& d,Append append,Pack pack){
 std::array<bool,896> reserved;auto budgets=plan(d,reserved);Bytes blob(std::begin(code),std::end(code));uint32_t at=uint32_t(out.size());while(at%4)at++;int32_t delta=int32_t(BASE+at-codeBase);for(auto p:relocations)set32(blob,p,get32(blob,p)+delta);
 auto vt=get32(blob,24)-BASE-at;for(int n:{0,3,4,5})set32(blob,vt+n*4,get32(blob,vt+n*4)-delta);uint32_t runtime=append(blob);uint32_t factory=get32(out,runtime+12);
 Bytes config(132);set32(config,0,magic);set32(config,4,1);set32(config,8,d.tileCount);set32(config,12,BASE+append(d.tiles));Bytes deltas(d.tileCount*2);for(int n=0;n<d.tileCount;n++)set16(deltas,n*2,uint16_t(d.tileRefs[n]-(n?d.tileRefs[n-1]+1:0)));set32(config,16,BASE+append(pack(deltas)));for(int n=0;n<896;n++)if(reserved[n])config[20+n/8]|=1<<(n%8);uint32_t cfg=BASE+append(config);int free=0;
 for(auto& l:d.layers){if(l.handler!=0x8008087||l.chunks.empty())continue;Bytes grid(l.cols*l.rows*2048);for(int y=0;y<l.rows*32;y++)for(int x=0;x<l.cols*32;x++){auto& c=l.chunks[(y/32)*l.cols+x/32];set16(grid,(y*l.cols*32+x)*2,get16(c.data,((y%32)*32+x%32)*2));}Bytes slots(budgets[l.index]*2);for(int n=0;n<budgets[l.index];n++){while(free<896&&reserved[free])free++;need(free<896,"Invalid graphics cache allocation.");set16(slots,n*2,free++);}Bytes wrapped(36);set32(wrapped,0,factory);set32(wrapped,4,magic);auto original=get32(root,20+l.index*4)-BASE;if(wrapper(out,original))original=get32(out,original+8)-BASE;set32(wrapped,8,BASE+original);set32(wrapped,12,cfg);set32(wrapped,16,BASE+append(grid));set16(wrapped,20,l.cols*32);set16(wrapped,22,l.rows*32);set16(wrapped,24,budgets[l.index]);set32(wrapped,28,BASE+append(slots));set32(root,20+l.index*4,BASE+append(wrapped));}
}
}
