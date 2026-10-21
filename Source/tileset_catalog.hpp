#pragma once
#include "map_groups.hpp"
namespace fury::editing {
struct CatalogPiece{const char* category;const char* file;const char* name;int map;Box area;std::array<bool,4> layers;bool object;};
inline const std::vector<CatalogPiece>& catalogPieces(){static const std::vector<CatalogPiece> pieces={
 {"Trees","palm-tall","Trees | Tall palm",102,{488,368,48,88},{true,false,true,false},true},
 {"Trees","palm-slender","Trees | Slender palm",102,{648,416,48,88},{true,false,true,false},true},
 {"Trees","palm-short","Trees | Short palm",102,{800,400,48,80},{true,false,true,false},true},
 {"Trees","evergreen","Trees | Lookout evergreen",116,{192,136,40,80},{false,true,false,false},true},
 {"Houses","capsule-red","Houses | Red capsule house",102,{536,440,104,104},{true,true,true,false},true},
 {"Houses","capsule-lavender","Houses | Lavender capsule house",102,{704,440,104,104},{true,true,true,false},true},
 {"Houses","village-thatch","Houses | Village thatched house",359,{416,120,136,112},{true,true,true,true},true},
 {"Buildings","z-mart","Buildings | Z-Mart shop",102,{184,176,192,144},{true,true,true,false},true},
 {"Buildings","blue-shop","Buildings | Blue-roof shop",102,{8,168,176,152},{true,true,true,false},true},
 {"Buildings","small-office","Buildings | Small city office",102,{472,168,120,152},{true,true,true,false},true},
 {"Buildings","village-well","Buildings | Village well",359,{280,240,88,96},{true,true,true,false},true},
 {"Grounds","city-grass","Grounds | City grass - 32 px",102,{480,552,32,32},{false,false,false,true},false},
 {"Grounds","city-pavement","Grounds | White city pavement - 32 px",102,{792,200,32,32},{false,false,false,true},false},
 {"Grounds","city-road","Grounds | Blue city road - 32 px",102,{168,352,32,32},{false,false,false,true},false},
 {"Grounds","forest-grass","Grounds | Forest grass - 32 px",143,{64,48,32,32},{false,false,false,true},false},
 {"Grounds","forest-dirt","Grounds | Forest dirt - 32 px",152,{40,48,32,32},{false,false,false,true},false},
 {"Grounds","lookout-floor","Grounds | Lookout blue floor - 32 px",116,{296,512,32,32},{false,false,true,false},false},
 {"Grounds","house-floor","Grounds | Warm indoor floor - 32 px",48,{144,304,32,32},{false,false,false,true},false}
 };return pieces;}
inline Image stampArt(const Stamp& stamp,ROM& game){Image result(stamp.w,stamp.h);std::vector<const Grid*> order;for(auto& g:stamp.grids)order.push_back(&g);std::sort(order.begin(),order.end(),[](auto a,auto b){return a->layer>b->layer;});for(auto g:order)for(int y=0;y<g->h;y++)for(int x=0;x<g->w;x++){auto cell=g->cells[y*g->w+x];if(cell==0xffffffff)continue;auto& pixels=stamp.tilePixels.at(cell&65535);int flags=(cell>>16)&3072;for(int py=0;py<8;py++)for(int px=0;px<8;px++){int color=pixels[(flags&2048?7-py:py)*8+(flags&1024?7-px:px)];int dx=g->x+x*8+px,dy=g->y+y*8+py;if(!color||dx<0||dy<0||dx>=result.w||dy>=result.h)continue;auto& c=game.palette[color];std::copy(c.begin(),c.end(),result.rgba.begin()+(dy*result.w+dx)*4);}}for(auto& p:stamp.props)result.blit(game.propImage(p.objectId),p.x,p.y);return result;}
inline Stamp catalogStamp(ROM& game,const CatalogPiece& piece){auto doc=game.open(piece.map);auto stamp=capture(game,doc,piece.area,{},true,piece.layers);stamp.name=piece.name;
 if(piece.object){
 // Some objects share a base layer with grass or adjacent palace walls.
 // Keep their native pixels inside the actual object footprint before grouping.
 std::map<int,Bytes> filtered;int nextId=0xc000;for(auto& grid:stamp.grids)for(int yy=0;yy<grid.h;yy++)for(int xx=0;xx<grid.w;xx++){auto& cell=grid.cells[yy*grid.w+xx];if(cell==0xffffffff)continue;auto original=stamp.tilePixels.at(cell&65535);int flags=(cell>>16)&3072;Bytes pixels(64);for(int y=0;y<8;y++)for(int x=0;x<8;x++){int dx=grid.x+xx*8+x,dy=grid.y+yy*8+y;int color=original[(flags&2048?7-y:y)*8+(flags&1024?7-x:x)];auto c=game.palette[color];bool green=c[1]>c[0]*1.05&&c[1]>c[2]*1.1,tree=green||(c[0]>c[2]*1.4&&c[1]>c[2]*1.3&&c[0]>c[1]*.9);bool keep=true;if(std::string(piece.file)=="village-thatch"&&grid.layer==3)keep=dx>=8&&dx<120&&dy>=40&&dy<104;if(std::string(piece.file)=="evergreen")keep=tree;if(std::string(piece.file)=="capsule-lavender"&&green)keep=false;pixels[y*8+x]=keep?uint8_t(color):0;}int id=nextId++;filtered[id]=pixels;cell=id;}stamp.tilePixels=std::move(filtered);
 auto art=stampArt(stamp,game);std::vector<int> component(art.w*art.h,-1);std::vector<int> sizes;for(int p=0;p<art.w*art.h;p++){if(component[p]>=0||!art.rgba[p*4+3])continue;int id=int(sizes.size()),size=0;std::vector<int> pending{p};component[p]=id;while(!pending.empty()){int q=pending.back();pending.pop_back();size++;for(int next:{q-1,q+1,q-art.w,q+art.w}){if(next<0||next>=art.w*art.h||abs(next%art.w-q%art.w)+abs(next/art.w-q/art.w)!=1||component[next]>=0||!art.rgba[next*4+3])continue;component[next]=id;pending.push_back(next);}}sizes.push_back(size);}need(!sizes.empty(),"Catalog object has no visible graphics.");int largest=int(std::max_element(sizes.begin(),sizes.end())-sizes.begin());std::map<Bytes,int> cache;std::map<int,Bytes> rebuilt;
 for(auto& g:stamp.grids)for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){auto& cell=g.cells[y*g.w+x];if(cell==0xffffffff)continue;auto original=stamp.tilePixels.at(cell&65535);int flags=(cell>>16)&3072;Bytes pixels(64);for(int py=0;py<8;py++)for(int px=0;px<8;px++){int dx=g.x+x*8+px,dy=g.y+y*8+py;if(dx>=0&&dy>=0&&dx<art.w&&dy<art.h&&component[dy*art.w+dx]==largest)pixels[py*8+px]=original[(flags&2048?7-py:py)*8+(flags&1024?7-px:px)];}if(std::none_of(pixels.begin(),pixels.end(),[](auto c){return c!=0;})){cell=0xffffffff;continue;}auto found=cache.find(pixels);int id;if(found!=cache.end())id=found->second;else{id=0xf000+int(cache.size());need(id<=65535,"Catalog graphics exceeded native tile IDs.");cache[pixels]=id;rebuilt[id]=pixels;}cell=uint32_t(id);}
 stamp.tilePixels=std::move(rebuilt);
 }else for(auto& mask:stamp.masks)std::fill(mask.begin(),mask.end(),uint8_t(1));
 stamp.grids.erase(std::remove_if(stamp.grids.begin(),stamp.grids.end(),[](auto& g){return std::all_of(g.cells.begin(),g.cells.end(),[](auto c){return c==0xffffffff;});}),stamp.grids.end());need(!stamp.grids.empty(),"Catalog piece has no tile layer.");return stamp;
}
}
