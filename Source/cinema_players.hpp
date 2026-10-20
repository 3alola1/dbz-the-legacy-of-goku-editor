#pragma once
#include "fury_native.hpp"
namespace fury::cinema {
inline std::array<int,9> playableDefaults(const ROM& game){std::array<int,9> assets{};auto table=game.ptr(0x4534);for(int slot=0;slot<9;slot++){int form=game.bytes.at(table+slot*18+10);need(form<game.formCount,"Invalid default playable form.");int asset=get16(game.bytes,game.formTable+form*24+14);assets[slot]=asset>=10&&asset<10+game.spriteCount?asset:-1;}return assets;}
inline int playableSlot(const ROM& game,int asset){for(int form=0;form<game.formCount;form++){size_t at=game.formTable+form*24;if(get16(game.bytes,at+14)!=asset)continue;int family=get16(game.bytes,at+2);return family>=0x9e&&family<=0xa5?family-0x9e:8;}return -1;}
inline int referenceAsset(int reference,int activeSlot,const std::map<int,int>& slots){if(reference>=10)return reference;int slot=reference==0?activeSlot:reference>0&&reference<9?reference-1:-1;auto it=slots.find(slot);return it==slots.end()?-1:it->second;}
}