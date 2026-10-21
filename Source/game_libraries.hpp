#pragma once
#include "story_native.hpp"
namespace fury::library {
inline uint32_t pointer(const Bytes& b,size_t at){auto v=get32(b,at);need(v>=BASE&&uint64_t(v-BASE)<b.size(),"Library pointer is outside its source game.");return v-BASE;}
inline Bytes resource(const Bytes& b,uint32_t at){auto kind=get32(b,at),size=get32(b,at+4);need(kind<=2&&size>0&&size<=65536,"Invalid source-game resource.");auto data=kind?story::jc(b,at+8,kind,size):slice(b,at+8,size);need(data.size()==size,"Source-game resource has the wrong size.");return data;}
inline uint32_t append(Bytes& b,const Bytes& data){while(b.size()%4)b.push_back(0);need(b.size()+data.size()<=33554432,"This edit would exceed the GBA's 32 MB ROM space.");auto at=uint32_t(b.size());b.insert(b.end(),data.begin(),data.end());return at;}
inline std::string ascii(const Bytes& b,size_t at,size_t limit=4096){std::string s;for(size_t i=0;i<limit;i++){need(at+i<b.size(),"Source text outside ROM.");if(!b[at+i])return s;s+=char(b[at+i]);}throw std::runtime_error("Source text has no terminator.");}
inline story::Instruction instruction(const Bytes& b,size_t at,bool legacy){
 if(!legacy)return story::instruction(b,at);need(at<b.size(),"LoG II script ended unexpectedly.");story::Instruction i;i.at=at;i.op=b[at];need(i.op<=29,"Unknown LoG II instruction; original bytes preserved.");size_t p=at+1;auto byte=[&](){need(p<b.size(),"Truncated LoG II instruction.");return int(b[p++]);};
 if(i.op==0)i.args.push_back(byte());else if(i.op==1)i.args.push_back(story::var(b,p));else if(i.op==2||i.op==3||(i.op>=21&&i.op<=26))i.args.push_back(byte());else if(i.op==18||i.op==19||i.op==28){int d=int8_t(byte());i.target=int(p)+(i.op==28?-d:d);}else if(i.op==29){int n=byte();while(n--)i.args.push_back(story::var(b,p));}i.end=p;return i;
}
inline Bytes script(const Bytes& b,uint32_t at,bool legacy){if(!legacy)return story::rawScript(b,at);auto input=slice(b,at,std::min<size_t>(65536,b.size()-at));std::queue<size_t> pending;std::set<size_t> seen;size_t end=0;pending.push(0);while(!pending.empty()){auto p=pending.front();pending.pop();while(!seen.count(p)){auto i=instruction(input,p,true);seen.insert(p);end=std::max(end,i.end);if(i.target>=0){need(size_t(i.target)<input.size(),"LoG II script branch is outside the resource.");pending.push(i.target);}if(i.op==17||i.op==18)break;p=i.end;need(seen.size()<32768,"LoG II script flow exceeds the decoder limit.");}}return slice(input,0,end);}
inline std::string scriptText(const Bytes& code,bool legacy){std::ostringstream out;for(size_t p=0;p<code.size();){auto i=instruction(code,p,legacy);p=i.end;out<<"L"<<i.at<<": ";if(i.op==2){out<<(legacy?"LEGACY_CALL_":"CALL_")<<std::hex<<i.args[0]<<std::dec;}else{out<<story::opName(i.op);if(i.target>=0)out<<" L"<<i.target;else for(auto a:i.args)out<<" "<<a;}out<<"\n";}return out.str();}
inline std::string legacyTitle(const Bytes& bytes,uint32_t id){
 auto name=[&](uint32_t value){if(value>=uint32_t(titleCount(bytes,true)))return std::string();auto text=titleText(bytes,value,true);return text.find_first_not_of("* ")==std::string::npos?std::string():text;};if(id<uint32_t(titleCount(bytes,true)))return name(id);if(id<BASE||id-BASE>=bytes.size())return "Untitled area";
 try{auto code=script(bytes,id-BASE,true);std::set<std::string> titles;story::Instruction previous;for(size_t p=0;p<code.size();){auto current=instruction(code,p,true);p=current.end;if(current.op==17&&(previous.op==0||previous.op==1||previous.op==29)&&!previous.args.empty()){auto title=name(previous.args.back());if(!title.empty())titles.insert(title);}previous=current;}std::string result;for(auto& title:titles){if(!result.empty())result+=" / ";result+=title;}if(!result.empty())return result;}catch(...){}return "Story-dependent area title";
}
struct Map{int id,area,room;uint32_t at,root;std::string name;};
struct Reference{int map=-1,actor=-1;uint32_t sequence=0,condition=0,record=0;std::string kind;};
struct Line{uint32_t slot=0,descriptor=0;uint16_t next=0;int mode=0,speaker=0;bool end=false,editable=false;std::string text,note;Bytes code;};
struct Conversation{uint32_t address=0;std::vector<Line> lines;std::vector<Reference> refs;};
class SourceGame {public:
 Bytes bytes;bool legacy=false;MapMetadata mapMeta;std::vector<Map> maps;std::map<uint32_t,Conversation> dialogues;std::vector<Reference> references;std::array<std::array<uint8_t,4>,256> palette{};
 explicit SourceGame(Bytes b,bool indexDialogues=true):bytes(std::move(b)){
  need(bytes.size()>=8388608&&bytes.size()<=33554432,"Choose a complete unzipped USA game ROM.");auto code=std::string((char*)bytes.data()+0xac,4);legacy=code=="ALFE";need(legacy||code=="BG3E","Only Buu's Fury USA and LoG II USA are supported.");
  mapMeta=readMapMetadata(bytes);auto pal=legacy?0x1da6c8:0x5652c;for(int i=0;i<256;i++){auto c=get16(bytes,pal+i*2);for(int k=0;k<3;k++)palette[i][k]=uint8_t((((c>>(k*5))&31)*255+15)/31);palette[i][3]=i?255:0;}
  if(legacy){auto table=pointer(bytes,0xebd8);int count=327;if(get16(bytes,0xe0ac)==0x4800&&get16(bytes,0xe0ae)==0x4770)count=get32(bytes,0xe0b0);need(count>=327&&count<=2048&&table+count*56<=bytes.size(),"Invalid LoG II map directory.");for(int i=0;i<count;i++){auto a=table+i*56;auto roots=pointer(bytes,a+44);auto root=pointer(bytes,roots);maps.push_back({i,bytes[a],bytes[a+1],a,root,mapName(get32(bytes,a+12))});}}
  else{ROM game(bytes);for(auto& m:game.maps)maps.push_back({m.id,m.area,m.room,m.at,m.roots[0],m.name});}
  if(legacy&&indexDialogues)index();
 }
 std::string mapName(uint32_t id)const{return legacyTitle(bytes,id);}
 bool deletedMap(int id)const{auto e=mapMeta.find(id);return e&&e->deleted;}
 int mapId(int area,int room)const{for(auto& m:maps)if(m.area==area&&m.room==room)return m.id;return -1;}
 bool descriptor(uint32_t v)const{if(v<BASE||uint64_t(v-BASE)+8>bytes.size())return false;auto a=v-BASE;return get16(bytes,a)<4096&&bytes[a+2]<=5;}
 bool sequence(uint32_t a)const{if(!a||a+4>bytes.size())return false;auto v=get32(bytes,a);if(!descriptor(v))return false;auto p=v-BASE;int mode=bytes[p+2];try{if(mode==1)ascii(bytes,p+4,2048);else if(mode==0)script(bytes,p+3,true);else if(mode==2){auto data=story::jc(bytes,p+4,1,4096);need(std::find(data.begin(),data.end(),0)!=data.end(),"Compressed text has no terminator.");}}catch(...){return false;}return true;}
 void add(uint32_t value,Reference ref){if(value<BASE||value-BASE>=bytes.size()||!sequence(value-BASE))return;ref.sequence=value-BASE;references.push_back(ref);if(!dialogues.count(ref.sequence)){Conversation c;c.address=ref.sequence;dialogues[c.address]=std::move(c);}dialogues.at(ref.sequence).refs.push_back(ref);}
 void index(){
  for(auto& m:maps){auto a=m.at;
   for(int n=0;n<bytes[a+4];n++){auto at=pointer(bytes,pointer(bytes,a+20)+n*4);auto fn=get32(bytes,at);Reference r{m.id,n,0,get32(bytes,at+4),at,"NPC"};if(fn==0x800b711)add(get32(bytes,at+12),r);else if(fn==0x800e77f){auto action=get32(bytes,at+20);if(action>=BASE&&action-BASE+8<=bytes.size()&&get32(bytes,action-BASE)==0x80106b3){r.kind="Enemy event";add(get32(bytes,action-BASE+4),r);}}}
   for(int n=0;n<bytes[a+3];n++){auto slot=pointer(bytes,a+16)+n*8;auto at=pointer(bytes,slot+4);add(get32(bytes,at+16),{m.id,-1,0,get32(bytes,slot),at,"Interaction"});}
   for(int n=0;n<bytes[a+6];n++){auto at=pointer(bytes,pointer(bytes,a+28)+n*4);add(get32(bytes,at+20),{m.id,-1,0,get32(bytes,at),at,"Item pickup"});}
  }
  std::set<uint32_t> boundaries;for(auto& [a,c]:dialogues)boundaries.insert(a);
  for(auto it=dialogues.begin();it!=dialogues.end();++it){auto a=it->first;for(int n=0;n<1024&&a+n*4+4<=bytes.size();n++){auto v=get32(bytes,a+n*4);if(v<=65535)continue;if(!descriptor(v))break;boundaries.insert(v-BASE);if(bytes[v-BASE+2]==5){auto link=get32(bytes,v-BASE+4);if(link>=BASE&&sequence(link-BASE)&&!dialogues.count(link-BASE)){Conversation c;c.address=link-BASE;dialogues[c.address]=std::move(c);boundaries.insert(link-BASE);}}}}
  for(auto& [a,c]:dialogues){auto stop=boundaries.upper_bound(a);size_t bound=stop==boundaries.end()?bytes.size():*stop;for(int n=0;n<1024&&a+n*4+4<=bound;n++){auto slot=a+n*4,v=get32(bytes,slot);Line line;line.slot=slot;if(v<=65535){line.end=true;line.note="End / return "+std::to_string(v);c.lines.push_back(line);continue;}if(!descriptor(v))break;line.descriptor=v-BASE;line.next=get16(bytes,line.descriptor);line.mode=bytes[line.descriptor+2];line.speaker=bytes[line.descriptor+3];try{switch(line.mode){case 0:line.code=script(bytes,line.descriptor+3,true);line.note="Original LoG II actions";break;case 1:line.text=ascii(bytes,line.descriptor+4,2048);line.editable=true;break;case 2:{auto data=story::jc(bytes,line.descriptor+4,1,4096);line.text=ascii(data,0,data.size());line.editable=true;break;}case 3:line.text=ascii(bytes,pointer(bytes,line.descriptor+4),2048);line.code=script(bytes,line.descriptor+8,true);line.editable=true;break;case 4:{line.code=script(bytes,pointer(bytes,line.descriptor+4),true);auto data=story::jc(bytes,line.descriptor+8,1,4096);line.text=ascii(data,0,data.size());line.editable=true;break;}case 5:line.note="Conversation link at "+std::to_string(get32(bytes,line.descriptor+4));break;}}catch(const std::exception& e){line.note=e.what();}c.lines.push_back(std::move(line));}}
 }
 Bytes saveText(uint32_t sequenceAddress,int row,const std::string& text,int speaker)const{
  need(legacy,"LoG II text edits must target a LoG II source ROM.");auto& line=dialogues.at(sequenceAddress).lines.at(row);need(line.editable,"This original step is preserved and cannot be replaced as plain text.");need(text.size()<=2047&&text.find('\0')==std::string::npos&&speaker>=0&&speaker<=114,"Invalid LoG II text or portrait ID.");Bytes out=bytes,record(4);set16(record,0,line.next);record[2]=(line.mode==3||line.mode==4)?3:1;record[3]=uint8_t(speaker);Bytes words(text.begin(),text.end());words.push_back(0);
  if(line.mode==3||line.mode==4){record.resize(8);set32(record,4,BASE+append(out,words));record.insert(record.end(),line.code.begin(),line.code.end());}else record.insert(record.end(),words.begin(),words.end());auto at=append(out,record);set32(out,line.slot,BASE+at);return out;
 }
 Image portrait(int id)const{need(id>=8&&id<=(legacy?114:162),"Portrait ID is outside this source game's library.");auto table=legacy?0x3ec9d4:0x6f393c;auto pixels=resource(bytes,pointer(bytes,table+id*4));need(pixels.size()==4096,"Unsupported portrait dimensions.");Image im(64,64);for(int n=0;n<4096;n++)std::copy(palette[pixels[n]].begin(),palette[pixels[n]].end(),im.rgba.begin()+n*4);return im;}
 std::string musicName(int id)const{
  std::vector<std::string> names;for(auto& m:maps)if(get32(bytes,m.at+36)==uint32_t(id)&&std::find(names.begin(),names.end(),m.name)==names.end())names.push_back(m.name);
  std::string out=(legacy?"LoG II | ":"Buu's Fury | ")+std::to_string(id)+" | ";if(names.empty())return out+"Scene / menu music (unlabelled in ROM)";for(size_t n=0;n<std::min<size_t>(3,names.size());n++){if(n)out+=" / ";out+=names[n];}return out;
 }
};
inline void saveSource(const std::filesystem::path& path,const Bytes& bytes){need(std::filesystem::exists(path),"The source ROM was moved. Reopen its new location before saving.");auto backup=path;backup+=L".bak";if(!std::filesystem::exists(backup))writeFile(backup,readFile(path));writeFile(path,bytes);}
}
