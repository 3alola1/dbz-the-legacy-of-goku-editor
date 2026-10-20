#pragma once
#include "cinema_native.hpp"
#include "cinema_player.hpp"
namespace fury::debug {
inline Bytes previewROM(ROM& game,int map,int asset,int x,int y,int direction,int music=-1,int state=0){need(map>=0&&map<int(game.maps.size()),"Choose a destination map.");need(asset>=10&&asset<10+game.spriteCount&&cinema::playableSlot(game,asset)>=0,"Choose a playable appearance.");story::Book book(game.bytes);auto project=cinema::Project::create();project.title="Debugger preview";project.room=map;project.roomState=state;project.playerAsset=asset;project.playerX=x;project.playerY=y;project.playerDirection=direction;if(music>=0){cinema::Clip c;c.id=project.nextId++;c.kind=cinema::Kind::Music;c.value=music;project.clips.push_back(c);}auto scene=project.compile(game,int(book.resources.size()));auto output=book.save({{scene.id,scene}});story::Book check(output);set32(output,0x5dec,BASE+check.resources.at(scene.id));return output;}
inline const std::vector<std::pair<int,int>>& bootSequence(){static const std::vector<std::pair<int,int>> seq={{1360,0},{1,8},{60,0},{1,256},{90,0},{1,256},{180,0},{1,256}};return seq;}
}
