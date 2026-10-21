#pragma once
#include "game_libraries.hpp"
namespace fury::library {
struct Landing{int trigger=0,map=-1,x1=0,y1=0,x2=0,y2=0;uint32_t record=0,condition=0,scriptAt=0;size_t argumentAt=0,callAt=0;int function=0;std::vector<int32_t> args;std::string title;};
inline Bytes replaceArguments(const Bytes& code,bool legacy,const std::map<size_t,std::pair<size_t,std::vector<int32_t>>>& edits){
 std::vector<story::Instruction> ins;for(size_t p=0;p<code.size();){auto i=instruction(code,p,legacy);ins.push_back(i);p=i.end;}
 for(auto& i:ins)if(i.target>=0)for(auto&[begin,e]:edits)need(!(size_t(i.target)>begin&&size_t(i.target)<e.first),"A branch enters this argument list. Edit the original script instead.");
 Bytes out;std::map<size_t,size_t> positions;struct Fix{size_t op;int target,kind;};std::vector<Fix> fixes;
 for(size_t n=0;n<ins.size();n++){auto i=ins[n];positions[i.at]=out.size();auto found=edits.find(i.at);if(found!=edits.end()){out.push_back(29);out.push_back(uint8_t(found->second.second.size()));for(auto v:found->second.second)story::pushVar(out,v);while(n+1<ins.size()&&ins[n+1].at<found->second.first)++n;continue;}
  if(i.target>=0)fixes.push_back({out.size(),i.target,i.op});out.insert(out.end(),code.begin()+i.at,code.begin()+i.end);
 }
 positions[code.size()]=out.size();for(auto& f:fixes){need(positions.count(f.target),"A branch target was removed by the edit.");int target=int(positions[f.target]);if(legacy){int d=f.kind==28?int(f.op)+2-target:target-int(f.op)-2;need(d>=-128&&d<=127,"The edited LoG II branch exceeds its signed-byte range.");out[f.op+1]=uint8_t(d);}else{int d=f.kind==28?int(f.op)+1-target:target-int(f.op)-1;need(d>=0&&d<=65535,"The edited branch exceeds its native range.");out[f.op+1]=uint8_t(d>>8);out[f.op+2]=uint8_t(d);}}
 need(script(out,0,legacy)==out,"Edited flight script does not retain valid control flow.");return out;
}
inline Bytes repairLegacyFlightBackground(const Bytes& merged,const Bytes& originalLegacy){
 ROM game(merged);if(!game.legacyImported)return merged;auto& m=game.maps.at(game.legacyMapStart+176);auto root=m.roots.at(0),layer=game.ptr(root+28);if(get32(merged,layer)!=0x8007a41)return merged;
 SourceGame source(originalLegacy,false);need(source.legacy,"Choose the original LoG II source game.");auto originalLayer=pointer(source.bytes,source.maps.at(176).root+28);need(get32(source.bytes,originalLayer)==0x8012705,"Unknown LoG II flying-world layer format.");int cols=source.bytes[originalLayer+4],rows=source.bytes[originalLayer+5];need(cols==16&&rows==13,"Unexpected flying-world layer dimensions.");auto header=slice(source.bytes,originalLayer,8+cols*rows*4);set32(header,0,0x80088bd);Bytes out=merged;for(int i=0;i<cols*rows;i++){auto data=resource(source.bytes,pointer(source.bytes,originalLayer+8+i*4));Bytes container(8);set32(container,4,data.size());container.insert(container.end(),data.begin(),data.end());set32(header,8+i*4,BASE+append(out,container));}set32(out,root+28,BASE+append(out,header));ROM repaired(out);need(repaired.open(game.legacyMapStart+176).layers[2].chunks.size()==208,"The LoG II world background did not reopen.");return out;
}
inline Image flightTerrain(const SourceGame& game){
 auto& b=game.bytes;auto root=game.maps.at(game.legacy?176:19).root,layer=pointer(b,root+28);auto handler=get32(b,layer);need(handler==uint32_t(game.legacy?0x8012705:0x80088bd),"The source flying-world terrain format is not supported.");int cols=b[layer+4],rows=b[layer+5];need(cols>0&&rows>0&&cols*rows<=256,"Invalid flying-world tile grid.");auto deltas=resource(b,pointer(b,root+72));std::vector<Bytes> tiles;std::map<int,Bytes> banks;uint16_t tile=0;auto table=pointer(b,root+76);for(size_t n=0;n<deltas.size()/2;n++){tile=uint16_t(get16(deltas,n*2)+(n?tile+1:0));int bank=tile>>8;if(!banks.count(bank))banks[bank]=resource(b,pointer(b,table+bank*4));tiles.push_back(slice(banks[bank],(tile&255)*64,64));}
 std::array<std::array<uint8_t,4>,256> colors{};auto pal=game.legacy?0x1da4c8:0x5632c;for(int n=0;n<256;n++){auto c=get16(b,pal+n*2);for(int k=0;k<3;k++)colors[n][k]=uint8_t((((c>>(k*5))&31)*255+15)/31);colors[n][3]=255;}
 Image im(cols*256,rows*256);for(int cy=0;cy<rows;cy++)for(int cx=0;cx<cols;cx++){auto cells=resource(b,pointer(b,layer+8+(cy*cols+cx)*4));need(cells.size()==1024,"Unsupported flying-world chunk encoding.");for(int ty=0;ty<32;ty++)for(int tx=0;tx<32;tx++){int id=cells[ty*32+tx];for(int py=0;py<8;py++)for(int px=0;px<8;px++){int color=id<int(tiles.size())?tiles[id][py*8+px]:0;auto& c=colors[color];auto dest=(size_t(cy*256+ty*8+py)*im.w+cx*256+tx*8+px)*4;std::copy(c.begin(),c.end(),im.rgba.begin()+dest);}}}return im;
}
class WorldTravel {public:
 const SourceGame& game;int worldMap=0;std::vector<Landing> landings;std::vector<std::string> notes;
 explicit WorldTravel(const SourceGame& source):game(source){worldMap=game.legacy?176:19;auto& m=game.maps.at(worldMap);auto a=m.at,ls=pointer(game.bytes,a+16);for(int n=0;n<game.bytes[a+3];n++){
  auto slot=ls+n*8,at=pointer(game.bytes,slot+4);auto fn=get32(game.bytes,at);if(fn!=(game.legacy?0x800c2c3:0x8007387))continue;
  try{auto payload=pointer(game.bytes,at+16);auto code=script(game.bytes,payload,game.legacy);std::vector<int32_t> values;size_t begin=0;
   for(size_t p=0;p<code.size();){auto i=instruction(code,p,game.legacy);p=i.end;
    if(i.op==0||i.op==1||i.op==29){if(values.empty())begin=i.at;values.insert(values.end(),i.args.begin(),i.args.end());continue;}
    if(i.op==6&&!values.empty()){values.back()=-values.back();continue;}
    if(i.op==2&&((game.legacy&&i.args[0]==0x26)||(!game.legacy&&(i.args[0]==0x77||i.args[0]==0x76)))&&values.size()==5){Landing l;l.trigger=n;l.record=at;l.condition=get32(game.bytes,slot);l.scriptAt=payload;l.argumentAt=begin;l.callAt=i.at;l.function=i.args[0];l.args=values;l.map=game.mapId(values[0],values[1]);l.x1=int16_t(get16(game.bytes,at+8));l.y1=int16_t(get16(game.bytes,at+10));l.x2=int16_t(get16(game.bytes,at+12));l.y2=int16_t(get16(game.bytes,at+14));l.title=l.map>=0?game.maps[l.map].name:"Unresolved destination";landings.push_back(l);}
    values.clear();
   }
  }catch(const std::exception&e){notes.push_back("Trigger "+std::to_string(n)+": "+e.what());}
 }}
 Bytes edit(int index,int destination,int state,int x,int y)const{
  auto& l=landings.at(index);need(destination>=0&&destination<int(game.maps.size()),"Choose a destination from this game's map list.");auto& m=game.maps[destination];need(state>=0&&state<=game.bytes[m.at+2],"Entry state is outside the destination map's states.");need(x>=-32768&&x<=32767&&y>=-32768&&y<=32767,"Arrival coordinates exceed the game's signed 16-bit range.");
  if(l.args==std::vector<int32_t>{m.area,m.room,state,x,y})return game.bytes;
  auto code=script(game.bytes,l.scriptAt,game.legacy);std::map<size_t,std::pair<size_t,std::vector<int32_t>>> edits;edits[l.argumentAt]={l.callAt,{m.area,m.room,state,x,y}};
  // Simple retail landings move the camera and actor after loading the room.
  // Translate that choreography with the spawn. Conditional shared tails stay intact.
  bool branches=false;for(size_t p=0;p<code.size();){auto i=instruction(code,p,game.legacy);p=i.end;branches|=i.target>=0;}
  if(!game.legacy&&!branches){int dx=x-l.args[3],dy=y-l.args[4];std::vector<int32_t> args;size_t begin=0;for(size_t p=0;p<code.size();){auto i=instruction(code,p,false);p=i.end;if(i.op==0||i.op==1||i.op==29){if(args.empty())begin=i.at;args.insert(args.end(),i.args.begin(),i.args.end());continue;}if(i.op==6&&!args.empty()){args.back()=-args.back();continue;}if(i.op==2&&i.at>l.callAt){if(i.args[0]==0x6b&&args.size()==3){args[0]+=dx;args[1]+=dy;edits[begin]={i.at,args};}if(i.args[0]==0x45&&args.size()==4&&args[0]==0){args[1]+=dx;args[2]+=dy;edits[begin]={i.at,args};}}args.clear();}}
  auto updated=replaceArguments(code,game.legacy,edits);Bytes out=game.bytes;auto address=append(out,updated);set32(out,l.record+16,BASE+address);return out;
 }
};
}
