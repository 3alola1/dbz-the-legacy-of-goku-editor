#pragma once
#include "cinema_native.hpp"
namespace fury::cinema {
inline Project dragonBallScene(){
 Project p=Project::create();p.title="Goku, Hercule and the Dragon Balls";p.room=85;p.playerAsset=115;p.playerX=112;p.playerY=168;p.playerDirection=3;
 auto add=[&](Kind kind,int start,int duration)->Clip&{Clip c;c.id=p.nextId++;c.kind=kind;c.start=start;c.duration=duration;p.clips.push_back(c);return p.clips.back();};
 auto cast=[&](int time,int actor,int asset,int x,int y,int facing,bool existing=false){auto& c=add(Kind::Character,time,1);c.actor=actor;c.asset=asset;c.x=x;c.y=y;c.direction=facing;c.existing=existing;};
 auto walk=[&](int time,int actor,int x,int y,int duration){auto& c=add(Kind::Move,time,duration);c.actor=actor;c.x=x;c.y=y;c.direction=-1;};
 auto say=[&](int time,int speaker,const char16_t* text){auto& c=add(Kind::Dialogue,time,240);c.speaker=speaker;c.text=text;};
 cast(0,1,138,208,168,2);walk(60,0,160,168,60);
 say(180,57,u"Hercule! Can you help me find the Dragon Balls?");
 say(420,76,u"Of course! The world champion is always ready to help!");
 say(660,57,u"Let's ask Dende at Kami's Lookout. He will know where to start.");
 auto& fade=add(Kind::Fade,900,30);fade.value=0;fade.fadeHold=true;
 auto& room=add(Kind::Room,930,1);room.value=116;room.x=312;room.y=400;
 cast(930,1,138,344,400,1);cast(930,2,77,312,328,0,true);
 walk(990,0,312,368,60);walk(1080,1,344,368,60);
 say(1200,25,u"Welcome, Goku and Hercule. The seven Dragon Balls are scattered across the world.");
 say(1440,57,u"We want to gather them so we can help everyone. Where should we look?");
 say(1680,25,u"Ask Bulma for the Dragon Radar. It will guide you. Bring all seven together, then call Shenron.");
 say(1920,76,u"You find the Dragon Balls, Goku. I'll prepare my heroic speech!");
 say(2160,57,u"Ha ha! Thanks, Hercule. Let's get going!");
 say(2400,25,u"Good luck, Goku. We are counting on you.");
 p.validate();return p;
}
}
