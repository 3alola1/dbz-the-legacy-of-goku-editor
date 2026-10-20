#pragma once
#include "fury_native.hpp"
#include <set>
#include <sstream>
#include <iomanip>
#include <functional>
#include <queue>
namespace fury::story {
// JCALG streams used by event code omit the usual container size header.
inline Bytes jc(const Bytes& src,uint32_t pos,int litBits=1,size_t limit=65536){
 Bytes out;uint32_t word=0;int remain=0,litBase=0,distBits=8,previous=1;size_t steps=0;
 auto bit=[&](){if(!remain){word=get32(src,pos);pos+=4;remain=32;}int v=word>>31;word<<=1;--remain;return v;};
 auto bits=[&](int n){need(n>=0&&n<=24,"Invalid scene compression width.");int v=0;while(n--)v=v*2+bit();return v;};
 auto gamma=[&](){int v=1;do{v=v*2+bit();need(v<=65540,"Scene compression length overflow.");}while(bit());return v;};
 auto put=[&](int v){need(out.size()<limit,"Scene decompression limit exceeded.");out.push_back(uint8_t(v));};
 auto copy=[&](int d,int n){need(d>0&&size_t(d)<=out.size()&&out.size()+n<=limit,"Invalid compressed scene reference.");while(n--)out.push_back(out[out.size()-d]);};
 for(;;){need(++steps<limit*24+4096,"Scene stream did not terminate.");if(bit()){put(litBase+bits(litBits));continue;}if(bit()){int c=gamma();if(c==2){copy(previous,gamma());continue;}int d=(c-3)*(1<<distBits)+bits(distBits);previous=d;copy(d,gamma()+(d>=65536?3:d>=14335?2:d>=639?1:d<128?4:0));continue;}if(!bit()){int d=bits(7);if(d){previous=d;copy(d,bits(2)+2);}else{int w=bits(2);if(!w)break;distBits=bits(w+3);}continue;}int d=bits(4)-1;if(d==0)put(litBase);else if(d>0)copy(d,1);else if(bit()){do{for(int i=0;i<256;i++)put(bits(8));}while(bit());}else{litBits=7+bit();litBase=litBits==8?0:bits(8);}}
 return out;
}
struct Action {int id,arity;const char* key;const char* title;const char* help;};
inline const std::vector<Action>& actions(){static const std::vector<Action> a={
 {0x30,0,"LOCK_CONTROL","Pause player control","Use before a cutscene."},{0x2f,0,"UNLOCK_CONTROL","Return player control","Use when the scene ends."},
 {0x88,1,"WAIT","Wait","Frames (60 frames is about one second)."},{0x78,1,"FADE_OUT","Fade out","Transition length in frames."},{0x79,1,"FADE_IN","Fade in","Transition length in frames."},{0x23,1,"MUSIC","Play background music","Track ID from the installed game music library."},{0x24,0,"STOP_MUSIC","Stop music","Stops the current background track."},{0x1f,1,"SOUND","Play sound effect","Use a sound ID already used in the game."},
 {0x7a,1,"WHITE_FADE_OUT","Fade to white","Transition length in frames."},{0x7b,1,"WHITE_FADE_IN","Fade from white","Transition length in frames."},{0x3b,3,"ENERGY_BLAST","Fire energy blast","Character ID, direction 0 Down/1 Up/2 Left/3 Right, duration in frames."},{0x46,3,"ENERGY_BEAM","Fire energy beam","Character ID, direction 0 Down/1 Up/2 Left/3 Right, duration in frames."},
 {0x35,3,"SPAWN_ACTOR","Show character","Appearance ID, X, Y. Creates a scene actor, not a boss."},{0x4d,1,"REMOVE_ACTOR","Remove character","Character ID. 0 means the current player."},
 {0x53,2,"FACE","Face direction","Character ID, direction 0 Down, 1 Up, 2 Left, 3 Right."},{0x60,3,"POSITION","Place character","Character ID, X, Y."},{0x61,4,"WALK","Walk to position","Character ID, X, Y, movement parameter from an existing scene."},
 {0x6b,3,"CAMERA","Move camera","Camera top-left X, Y, speed."},{0x4e,2,"ACTOR_APPEARANCE","Change scene actor appearance","Existing actor ID, new appearance ID."},
 {0x49,4,"SLIDE","Move without turning","Character ID, X, Y, speed. Keeps current facing and animation."},{0x3d,2,"ANIMATION_NOW","Set animation without waiting","Character ID, animation slot."},
 {0x3c,2,"ANIMATION","Play animation","Character ID, animation number."},{0x5a,2,"EFFECT","Play character effect","Character ID, effect preset. An effect alone does not change form."},
 {0x9d,2,"APPEARANCE","Change playable appearance","Playable slot 0 to 7, appearance ID. Goku is slot 0."},{0x95,1,"PLAYER","Choose playable character","Playable slot 0 to 7."},
 {0x77,5,"ROOM","Enter gameplay room","Area ID, room number, entry state, X, Y. Use the room picker."},{0x73,5,"SCENERY","Load cutscene scenery","Area ID, room number, entry state, X, Y. Does not create a player."},
 {0x4f,2,"REPLACE_ACTOR","Replace actor with room template","Character ID, actor template index in the current room."},{0x90,3,"BOSS_BAR","Show boss health bar","Character ID, lower percentage, upper percentage."},
 {0x1d,1,"SET_FLAG","Set story flag","Flag ID. Existing scenes show how chapter progression uses these flags."},{0x1e,1,"CLEAR_FLAG","Clear story flag","Flag ID."},{0x1b,1,"FLAG","Read story flag","Pushes the flag result. Use advanced logic to branch."},
 {0xb5,1,"SCENE","Play another scene","Scene ID."},{0x38,0,"BEGIN_GROUP","Start simultaneous actions","Queue actions together, then use Wait for group."},{0x3a,0,"WAIT_GROUP","Wait for group","Wait for queued simultaneous actions."}};return a;}
inline std::string fn(int id){for(auto& a:actions())if(a.id==id)return a.key;std::ostringstream s;s<<"CALL_"<<std::uppercase<<std::hex<<std::setw(2)<<std::setfill('0')<<id;return s.str();}
inline int fnId(const std::string& s){for(auto& a:actions())if(s==a.key)return a.id;if(s.rfind("CALL_",0)==0){int n=std::stoi(s.substr(5),nullptr,16);need(n>=0&&n<256,"Call ID out of range.");return n;}throw std::runtime_error("Unknown action name: "+s);}
inline const char* opName(int op){static const char* names[]={"PUSH8","PUSH","CALL","SET","AND","OR","NEGATE","ADD","SUBTRACT","MULTIPLY","DIVIDE","EQUAL","NOT_EQUAL","GREATER","GREATER_EQUAL","LESS","LESS_EQUAL","END","JUMP","IF_ZERO","DROP","VAR21","VAR22","VAR23","VAR24","VAR25","VAR26","LOOP","LOOP_END","PUSH_MANY","MODULO"};need(op>=0&&op<=30,"Unknown VM opcode; original data preserved.");return names[op];}
struct Instruction{size_t at=0,end=0;int op=0,target=-1;std::vector<int32_t> args;};
inline int32_t var(const Bytes& b,size_t& p){uint32_t v=0;int n=0;for(;;){need(p<b.size()&&++n<=5,"Invalid variable integer.");int x=b[p++];need(v<=0x1ffffff,"Variable integer overflow.");v=(v<<7)|(x&127);if(!(x&128))break;}return v&1?-int32_t(v>>1):int32_t(v>>1);}
inline Instruction instruction(const Bytes& b,size_t at){Instruction i;i.at=at;need(at<b.size(),"Script ended unexpectedly.");size_t p=at;i.op=b[p++];opName(i.op);auto byte=[&](){need(p<b.size(),"Truncated scene instruction.");return int(b[p++]);};
 if(i.op==0)i.args.push_back(byte());else if(i.op==1)i.args.push_back(var(b,p));else if(i.op==2||i.op==3||(i.op>=21&&i.op<=26))i.args.push_back(byte());else if(i.op==18||i.op==19||i.op==28){int a=byte(),c=byte();int d=(a<<8)|c;i.target=int(at+1)+(i.op==28?-d:d);}else if(i.op==29){int n=byte();for(int k=0;k<n;k++)i.args.push_back(var(b,p));}i.end=p;return i;}
inline Bytes rawScript(const Bytes& b,uint32_t at){need(at<b.size(),"Script pointer outside ROM.");Bytes input=slice(b,at,std::min<size_t>(65536,b.size()-at));std::queue<size_t> todo;std::set<size_t> seen;todo.push(0);size_t end=0;while(!todo.empty()){size_t p=todo.front();todo.pop();while(!seen.count(p)){auto i=instruction(input,p);seen.insert(p);need(seen.size()<32768,"Scene flow too large.");end=std::max(end,i.end);if(i.op==18||i.op==19||i.op==28){need(i.target>=0&&size_t(i.target)<input.size(),"Script branch outside supported range.");todo.push(i.target);}if(i.op==17||i.op==18)break;p=i.end;}}return slice(input,0,end);}
inline void pushVar(Bytes& b,int32_t n){need(n!=INT32_MIN,"Integer out of supported range.");uint32_t v=n<0?uint32_t(-n)*2+1:uint32_t(n)*2;Bytes a{uint8_t(v&127)};while(v>>=7)a.insert(a.begin(),uint8_t((v&127)|128));b.insert(b.end(),a.begin(),a.end());}
inline void push(Bytes& b,int32_t n){if(n>=0&&n<=255){b.push_back(0);b.push_back(uint8_t(n));}else{b.push_back(1);pushVar(b,n);}}
inline Bytes action(int id,const std::vector<int32_t>& args){Bytes b;for(int n:args)push(b,n);b.push_back(2);b.push_back(uint8_t(id));return b;}
inline std::string assembly(const Bytes& b){std::ostringstream s;size_t p=0;while(p<b.size()){auto i=instruction(b,p);s<<"L"<<p<<": "<<opName(i.op);if(i.target>=0)s<<" L"<<i.target;else if(i.op==2)s<<" "<<fn(i.args[0]);else for(int n:i.args)s<<" "<<n;s<<"\n";p=i.end;}return s.str();}
inline Bytes assemble(const std::string& text){struct Fix{size_t p;std::string label;bool back;};std::vector<Fix> fixes;std::map<std::string,size_t> labels;Bytes b;std::istringstream in(text);std::string line;int row=0;
 while(std::getline(in,line)){++row;auto hash=line.find('#');if(hash!=std::string::npos)line.resize(hash);std::istringstream is(line);std::string op;if(!(is>>op))continue;if(op.back()==':'){op.pop_back();need(!labels.count(op),"Duplicate script label.");labels[op]=b.size();if(!(is>>op))continue;}
 try{int id=-1;for(int n=0;n<=30;n++)if(op==opName(n))id=n;need(id>=0,"Unknown script instruction.");b.push_back(uint8_t(id));std::string token;std::vector<std::string> a;while(is>>token)a.push_back(token);auto number=[&](size_t k)->int32_t{need(k<a.size(),"Missing instruction value.");size_t end=0;long long v=std::stoll(a[k],&end,0);need(end==a[k].size()&&v>=-2147483647&&v<=2147483647,"Invalid instruction value.");return int32_t(v);};
 if(id==18||id==19||id==28){need(a.size()==1,"Jump needs one label.");fixes.push_back({b.size(),a[0],id==28});b.insert(b.end(),{0,0});}else if(id==29){need(a.size()<=255,"Too many values.");b.push_back(uint8_t(a.size()));for(size_t k=0;k<a.size();k++)pushVar(b,number(k));}else if(id==1){need(a.size()==1,"PUSH needs one value.");pushVar(b,number(0));}else if(id==0||id==2||id==3||(id>=21&&id<=26)){need(a.size()==1,"Instruction needs one value.");int n=id==2?fnId(a[0]):number(0);need(n>=0&&n<=255,"Byte argument must be 0 to 255.");b.push_back(uint8_t(n));}else need(a.empty(),"Unexpected instruction arguments.");
 }catch(const std::exception& e){throw std::runtime_error("Script line "+std::to_string(row)+": "+e.what());}}
 for(auto& f:fixes){need(labels.count(f.label),"Unknown jump label.");long d=f.back?long(f.p)-long(labels[f.label]):long(labels[f.label])-long(f.p);need(d>=0&&d<=65535,"Jump direction or distance is invalid.");b[f.p]=uint8_t(d>>8);b[f.p+1]=uint8_t(d);}
 need(!b.empty(),"Script cannot be empty. Use END.");auto reachable=rawScript(b,0);need(reachable.size()<=b.size(),"Script must have an END on every path.");return b;
}
inline std::u16string textAt(const Bytes& b,size_t at,size_t max=8192){std::u16string s;for(size_t n=0;n<max;n++){auto v=get16(b,at+n*2);if(!v)return s;s.push_back(char16_t(v));}throw std::runtime_error("Text has no terminator.");}
struct Step{uint32_t source=0;uint16_t next=0;int type=0,speaker=0;uint32_t terminal=0,link=0;bool end=false,changed=false;Bytes code;std::u16string text;};
struct Scene{int id=0;uint32_t source=0;std::vector<Step> steps;bool changed=false;};
class Book{
 const Bytes& bytes;std::map<int,Bytes> textBanks;std::set<uint32_t> boundaries;
 bool descriptor(uint32_t v)const{if(v<BASE||size_t(v-BASE)+12>bytes.size())return false;auto p=v-BASE;return bytes[p+2]<=7&&get16(bytes,p)<4096;}
public:
 uint32_t table=0;std::vector<uint32_t> resources;std::vector<size_t> counts;
 explicit Book(const Bytes& b):bytes(b){table=get32(b,0x31c0)-BASE;need(table+522*4<=b.size(),"Invalid story index.");size_t count=522;if(table>=12&&std::string((const char*)b.data()+table-12,8)=="BFSTORY1")count=get32(b,table-4);need(count>=522&&count<=2048&&table+count*4<=b.size(),"Invalid story index size.");for(size_t i=0;i<count;i++){uint32_t v=get32(b,table+i*4);need(v>=BASE&&v-BASE<b.size(),"Invalid scene resource.");resources.push_back(v-BASE);boundaries.insert(v-BASE);}
 // A resource table ends at the next descriptor, not at its first zero: zero
 // slots can be legitimate branch targets and later slots must survive.
 for(auto a:resources)for(size_t n=0;n<1024&&a+n*4+4<=b.size();n++){auto v=get32(b,a+n*4);if(descriptor(v))boundaries.insert(v-BASE);else if(v>65535)break;}
 for(auto a:resources){size_t n=0;auto stop=boundaries.upper_bound(a);size_t bound=stop==boundaries.end()?b.size():*stop;while(n<1024&&a+n*4+4<=bound){auto v=get32(b,a+n*4);if(v>65535&&!descriptor(v))break;++n;}need(n>0,"Empty or malformed scene table.");counts.push_back(n);}
 }
 std::u16string packed(uint32_t word){int bank=word&63;auto f=textBanks.find(bank);if(f==textBanks.end()){auto at=get32(bytes,0x7b5b64+bank*4)-BASE;uint32_t kind=get32(bytes,at),n=get32(bytes,at+4);need(kind<=2&&n<=65536,"Invalid dialogue bank.");Bytes b=kind?jc(bytes,at+8,kind):slice(bytes,at+8,n);need(b.size()==n,"Dialogue bank size mismatch.");f=textBanks.emplace(bank,std::move(b)).first;}size_t offset=((word>>6)&32767)*2,len=(word>>21)*2;need(offset+len<=f->second.size(),"Dialogue outside text bank.");std::u16string s;for(size_t p=offset;p<offset+len;p+=2)s.push_back(char16_t(get16(f->second,p)));return s;}
 Scene open(int id){need(id>=0&&id<int(resources.size()),"Invalid scene ID.");Scene s;s.id=id;s.source=resources[id];for(size_t i=0;i<counts[id];i++){Step t;auto v=get32(bytes,s.source+i*4);if(v<=65535){t.end=true;t.terminal=v;}else{t.source=v-BASE;t.next=get16(bytes,t.source);t.type=bytes[t.source+2];t.speaker=bytes[t.source+3];if(t.type==0)t.code=rawScript(bytes,t.source+3);else if(t.type==4)t.code=jc(bytes,t.source+4);else if(t.type==1||t.type==3)t.text=textAt(bytes,t.source+4);else if(t.type==2){auto ptr=get32(bytes,t.source+4);need(ptr>=BASE,"Invalid formatted text.");t.text=textAt(bytes,ptr-BASE);t.code=rawScript(bytes,t.source+8);}else if(t.type==5||t.type==6){t.text=packed(get32(bytes,t.source+4));if(t.type==6)t.code=rawScript(bytes,t.source+8);}else if(t.type==7)t.link=get32(bytes,t.source+4)-BASE;}s.steps.push_back(std::move(t));}return s;}
 int sceneFor(uint32_t address)const{auto i=std::find(resources.begin(),resources.end(),address);return i==resources.end()?-1:int(i-resources.begin());}
 static const char* typeName(const Step& t){if(t.end)return "End / return";switch(t.type){case 0:case 4:return "Actions / logic";case 1:case 5:return "Dialogue";case 2:case 6:return "Formatted dialogue";case 3:return "Choice menu";case 7:return "Link to scene";}return "Unknown";}
 static void validate(const Scene& s){need(!s.steps.empty()&&s.steps.size()<=1024,"Scene needs 1 to 1024 steps.");for(auto& t:s.steps){if(t.end)continue;need(t.next<s.steps.size(),"Next step points outside this scene.");if(t.type==0||t.type==4||t.type==2||t.type==6){need(!t.code.empty(),"Action script is empty.");assembly(t.code);rawScript(t.code,0);}if(t.type>=1&&t.type<=6&&t.type!=4){need(t.text.size()<=2047,"Text is too long for the native textbox buffer.");need(t.text.find(u'\0')==std::u16string::npos,"Text contains an embedded terminator.");}need(t.type>=0&&t.type<=7,"Unsupported scene step.");}}
 static Scene blank(int id){Scene s;s.id=id;s.changed=true;Step a;a.type=1;a.next=1;a.text=u"New scene";a.changed=true;Step e;e.end=true;s.steps={a,e};return s;}
 Bytes save(const std::map<int,Scene>& edits)const{
 bool any=false;size_t count=resources.size();for(auto& [id,s]:edits)if(s.changed){any=true;need(id>=0&&id<2048,"Too many scenes.");count=std::max(count,size_t(id+1));validate(s);}if(!any)return bytes;
 Bytes out=bytes;auto append=[&](const Bytes& v){while(out.size()%4)out.push_back(0);need(out.size()+v.size()<=33554432,"Game ROM would exceed 32 MB.");uint32_t p=uint32_t(out.size());out.insert(out.end(),v.begin(),v.end());return p;};
 auto textBytes=[&](const std::u16string& text){Bytes b;for(auto v:text){b.push_back(uint8_t(v));b.push_back(uint8_t(v>>8));}b.insert(b.end(),{0,0});return b;};
 std::map<uint32_t,uint32_t> replacements;std::vector<uint32_t> index=resources;index.resize(count,0);
 for(auto& [id,s]:edits)if(s.changed){Bytes rows;for(auto& t:s.steps){uint32_t p;if(t.end)p=t.terminal;else if(!t.changed&&t.source)p=BASE+t.source;else{Bytes data(4);set16(data,0,t.next);data[2]=uint8_t(t.type);data[3]=uint8_t(t.speaker);if(t.type==0||t.type==4){data.resize(3);data[2]=0;data.insert(data.end(),t.code.begin(),t.code.end());}else if(t.type==1||t.type==5||t.type==3){data[2]=t.type==3?3:1;auto text=textBytes(t.text);data.insert(data.end(),text.begin(),text.end());}else if(t.type==2||t.type==6){data[2]=2;auto text=textBytes(t.text);uint32_t a=append(text)+BASE;data.resize(8);set32(data,4,a);data.insert(data.end(),t.code.begin(),t.code.end());}else{data.resize(8);set32(data,4,BASE+t.link);}p=BASE+append(data);}size_t at=rows.size();rows.resize(at+4);set32(rows,at,p);}auto a=append(rows);index[id]=a;if(s.source)replacements[BASE+s.source]=BASE+a;}
 for(auto p:index)need(p!=0,"New scene IDs must be consecutive.");
 if(count!=resources.size()){Bytes tableData{'B','F','S','T','O','R','Y','1',0,0,0,0};set32(tableData,8,uint32_t(count));for(auto p:index){auto n=tableData.size();tableData.resize(n+4);set32(tableData,n,BASE+p);}auto a=append(tableData);replacements[BASE+table]=BASE+a+12;}
 else for(size_t i=0;i<index.size();i++)set32(out,table+i*4,BASE+index[i]);
 // Direct engine callbacks and nested links can reference a resource without
 // going through the event index. Retarget every aligned pointer to it too.
 for(size_t p=0;p+4<=out.size();p+=4){auto i=replacements.find(get32(out,p));if(i!=replacements.end())set32(out,p,i->second);}
 return out;
 }
};
}
