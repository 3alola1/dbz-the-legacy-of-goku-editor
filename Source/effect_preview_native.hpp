#pragma once
#include "debugger_native.hpp"
namespace fury::cinema {
inline Bytes effectPreviewROM(ROM& game,int map,int asset,int x,int y,int facing,int preset){
 need(preset>=0&&preset<=4,"Choose an effect preset from 0 to 4.");auto p=Project::create();p.room=map;p.playerX=x;p.playerY=y;p.playerDirection=std::clamp(facing,0,3);p.playerAsset=playableSlot(game,asset)>=0?asset:115;
 int actor=0;if(asset!=p.playerAsset){Clip c;c.id=p.nextId++;c.kind=Kind::Character;c.actor=c.asset=asset;c.x=x+24;c.y=y;c.direction=p.playerDirection;p.clips.push_back(c);actor=asset;}
 Clip c;c.id=p.nextId++;c.kind=Kind::Effect;c.actor=actor;c.asset=asset;c.start=120;c.duration=240;c.value=preset;p.clips.push_back(c);story::Book book(game.bytes);auto scene=p.compile(game,int(book.resources.size()));auto bytes=book.save({{scene.id,scene}});story::Book saved(bytes);set32(bytes,0x5dec,BASE+saved.resources.at(scene.id));return bytes;
}
}
