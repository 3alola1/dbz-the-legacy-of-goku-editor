#pragma once
#include <set>
#include "cinema_players.hpp"
#include "ingame_debugger_code.hpp"
namespace fury::ingame {
inline uint32_t patchBase(const Bytes& bytes){
 if(bytes.size()<0x49914)return 0;
 uint32_t target=BASE+0x498f0+get32(bytes,0x498f4);
 uint32_t relative=get32(Bytes(std::begin(code),std::end(code)),16)-codeBase;
 if(target<=BASE+relative)return 0;
 uint32_t at=target-BASE-relative-1;
 if(uint64_t(at)+sizeof(code)>bytes.size()||std::string((const char*)bytes.data()+at,8)!="BFDEBUG1")return 0;
 return at;
}
inline Bytes install(const ROM& game){
 Bytes out=game.bytes;uint32_t base=patchBase(out);Bytes originalCode(std::begin(code),std::end(code));
 auto originalTarget=[&](int slot){return BASE+0x498f0+get32(out,0x498f0+slot);};
 need(base||(originalTarget(4)==0x080147b9&&originalTarget(0x20)==0x08014ac9),"This game's Options menu already has an incompatible patch.");
 uint32_t fingerprint=2166136261u;auto hash=[&](uint8_t v){fingerprint=(fingerprint^v)*16777619u;};
 for(int n=0;n<game.formCount*24;n++)hash(game.bytes.at(game.formTable+n));
 for(auto& m:game.maps){hash(uint8_t(game.deletedMap(m.id)));for(int n=0;n<3;n++)hash(game.bytes.at(m.at+n));for(auto c:m.name)hash(uint8_t(c));for(auto root:m.roots)for(int n=48;n<52;n++)hash(game.bytes.at(root+n));}
 if(base){auto cfg=get32(out,base+36)-BASE;if(get32(out,cfg+16)==fingerprint)return out;}
 else{
  while(out.size()%4)out.push_back(0);base=uint32_t(out.size());need(uint64_t(base)+sizeof(code)+200000<0x2000000,"No space remains for the in-game debugger.");
  out.insert(out.end(),std::begin(code),std::end(code));int32_t delta=int32_t(BASE+base-codeBase);
  for(auto at:codeRelocations)set32(out,base+at,get32(out,base+at)+delta);
  auto init=get32(out,base+16),input=get32(out,base+20);
  set32(out,0x498f4,init+1-(BASE+0x498f0));set32(out,0x49910,input+1-(BASE+0x498f0));
  // Text speed -> Debugger -> Credits / Sleep. Existing horizontal links remain.
  need(get16(out,0x14960)==0x2103&&get16(out,0x149d0)==0x1c2b,"Unknown Options navigation layout.");
  set16(out,0x14960,0x2105);set16(out,0x14996,0x2305);set16(out,0x149d0,0x2305);
  auto vt=get32(out,base+32)-BASE;for(int n=0;n<24;n+=4)set32(out,vt+n,get32(out,base+44)+1-(BASE+vt));
  // Init/destructor use the no-op function; drawing and polling are custom.
  set32(out,vt+12,get32(out,base+24)+1-(BASE+vt));set32(out,vt+20,get32(out,base+28)+1-(BASE+vt));
 }
 auto append=[&](const Bytes& data){while(out.size()%4)out.push_back(0);uint32_t at=uint32_t(out.size());out.insert(out.end(),data.begin(),data.end());return BASE+at;};
 auto text=[&](std::string value){Bytes data;size_t glyphs=0;for(unsigned char c:value){if(c<32||c>=127)continue;if(glyphs++==36)break;data.push_back(c);data.push_back(0);}data.push_back(0);data.push_back(0);return append(data);};
 Bytes characters(8);set32(characters,0,text("Character: Keep current"));set16(characters,4,65535);set16(characters,6,65535);std::set<int> seen;
 for(int n=0;n<game.formCount;n++){int asset=get16(game.bytes,game.formTable+n*24+14);if(!seen.insert(asset).second||asset<10||asset>=10+game.spriteCount)continue;int slot=cinema::playableSlot(game,asset);if(slot<0)continue;auto name=game.spriteName(asset);auto prefix=name.find("LoG II | ");if(prefix==0)name="L2 "+name.substr(9);size_t at=characters.size();characters.resize(at+8);set32(characters,at,text("Char: "+name));set16(characters,at+4,slot);set16(characters,at+6,asset);}
 Bytes maps;for(auto& m:game.maps){if(game.deletedMap(m.id))continue;auto name=m.name;auto begin=name.find(" | ");if(begin!=std::string::npos){begin=name.find(" | ",begin+3);if(begin!=std::string::npos)name=name.substr(begin+3);}auto end=name.find(" | Room ");if(end!=std::string::npos)name.resize(end);size_t at=maps.size();maps.resize(at+16);set32(maps,at,text(std::to_string(m.id)+" | "+(game.legacyMap(m.id)?"L2 ":"")+name));set16(maps,at+4,m.area|(m.room<<8));set16(maps,at+6,m.roots.size());Bytes positions(m.roots.size()*4);for(size_t n=0;n<m.roots.size();n++)std::copy_n(game.bytes.begin()+m.roots[n]+48,4,positions.begin()+n*4);set32(maps,at+8,append(positions));set32(maps,at+12,m.id);}
 auto cfg=get32(out,base+36)-BASE;set32(out,cfg,append(characters));set32(out,cfg+4,characters.size()/8);set32(out,cfg+8,append(maps));set32(out,cfg+12,maps.size()/16);set32(out,cfg+16,fingerprint);set32(out,cfg+24,get32(game.bytes,0x3cc));set32(out,cfg+28,get32(game.bytes,0x2bf0));
 need(out.size()<=0x2000000,"The game exceeds the GBA's 32 MB ROM limit.");return out;
}
}
