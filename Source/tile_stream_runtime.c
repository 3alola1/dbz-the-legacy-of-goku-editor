/* Camera tile paging for Buu's Fury USA, ARM7TDMI Thumb.
 * Each text BG owns disjoint cache slots. Animation and nonpaged BG slots stay
 * under the original engine's control. No fixed RAM addresses are reserved.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
struct Config {u32 magic,version,count; const u8 *pixels;const void *refs;u8 reserved[112];};
struct Wrapper {u32 factory,magic;const void *native;const struct Config *config;const u16 *grid;u16 width,height,budget,pad;const u16 *slots;};
struct State {u8 native[0x204c];const struct Wrapper *w;u16 *map,*content;u8 *pinned;u16 *refs;u32 lastX,lastY,calls,misses,mask,guardIndex;};
extern const s32 paging_vtable[6];
/* Sparse virtual-ID lookup keeps RAM proportional to visible cache capacity,
 * rather than allocating 32KB per layer at the 16,384-tile room ceiling. */
static u32 hash(const struct State*s,u32 id){return ((id^(id>>7))*40503u)&s->mask;}
static u16 lookup(const struct State*s,u32 id){u32 at=hash(s,id);for(u32 n=0;n<=s->mask;n++,at=(at+1)&s->mask){u16 key=s->map[at*2];if(key==id)return s->map[at*2+1];if(key==65535)break;}return 65535;}
static void forget(struct State*s,u32 id){u32 at=hash(s,id);for(u32 n=0;n<=s->mask;n++,at=(at+1)&s->mask){u16 key=s->map[at*2];if(key==id){s->map[at*2]=65534;return;}if(key==65535)return;}}
static void remember(struct State*s,u32 id,u16 slot){u32 at=hash(s,id),empty=65535;for(u32 n=0;n<=s->mask;n++,at=(at+1)&s->mask){u16 key=s->map[at*2];if(key==65534&&empty==65535)empty=at;if(key==65535){if(empty==65535)empty=at;break;}}if(empty!=65535){s->map[empty*2]=id;s->map[empty*2+1]=slot;}}
static u32 tile_id(u32 w){return (w&1023)|((w>>12)<<10);}
static u16 cell(const struct Wrapper*w,int x,int y){return x>=0&&y>=0&&x<w->width&&y<w->height?w->grid[y*w->width+x]:0;}
static int animated(const struct Config*c,u32 id){return id<896&&(c->reserved[id>>3]&(1<<(id&7)));}
static void upload(const struct Config*c,u32 id,u32 slot){volatile u32*dma=(volatile u32*)0x040000d4;dma[0]=(u32)(c->pixels+id*64);dma[1]=0x06000000+slot*64;dma[2]=0x84000010;u32 done=dma[2];(void)done;}
static void page(struct State*s,const s32*cam,int force){
 const struct Wrapper*w=s->w;const struct Config*c=w->config;
 const s32*o=(const s32*)s;
 int x=(o[0x3c/4]*cam[0x18/4]+o[0x44/4]+cam[0x30/4])>>10;
 int y=(o[0x40/4]*cam[0x1c/4]+o[0x48/4]+cam[0x34/4])>>10;
 s->lastX=x;s->lastY=y;s->calls++;int tx=x>>3,ty=y>>3;
 for(int n=0;n<w->budget;n++)s->pinned[n]=0,s->refs[n]=0;
 for(int yy=0;yy<21;yy++)for(int xx=0;xx<31;xx++){
  u32 id=tile_id(cell(w,tx+xx,ty+yy));if(animated(c,id)||id>=c->count)continue;
  u16 found=lookup(s,id);if(found!=65535){s->pinned[found]=1;s->refs[found]++;}
 }
 int cursor=0;volatile u16*map=(volatile u16*)(0x0600e000+((u8*)s)[4]*0x800);
 for(int yy=0;yy<21;yy++)for(int xx=0;xx<31;xx++){
  u32 word=cell(w,tx+xx,ty+yy),id=tile_id(word),physical=0;
  if(animated(c,id))physical=id;
  else if(id<c->count){
   u16 found=lookup(s,id);
   if(found==65535){
    while(cursor<w->budget&&s->pinned[cursor])cursor++;
    if(cursor>=w->budget)continue; /* host validates every viewport before save */
    s->misses++;found=cursor;u16 old=s->content[found];if(old!=65535)forget(s,old);
    s->content[found]=id;remember(s,id,found);s->pinned[found]=2;s->refs[found]=0;upload(c,id,w->slots[found]);
   }else if(force&&s->pinned[found]==1){upload(c,id,w->slots[found]);s->pinned[found]=3;}
   if(s->pinned[found]==2)s->refs[found]++;physical=w->slots[found];
  }
  map[((ty+yy)&31)*32+((tx+xx)&31)]=(word&3072)|physical;
 }
 s->guardIndex=(((ty+21)&31)*32+((tx+31)&31));map[s->guardIndex]=65535;
}
void paging_initial(struct State*s,const s32*cam){((void(*)(void*,const void*))0x08007e85)(s,cam);page(s,cam,1);}
static void remove_cell(struct State*s,int x,int y){u32 id=tile_id(cell(s->w,x,y));if(animated(s->w->config,id)||id>=s->w->config->count)return;u16 slot=lookup(s,id);if(slot!=65535&&s->refs[slot])s->refs[slot]--;}
static void add_cell(struct State*s,int x,int y){
 const struct Wrapper*w=s->w;const struct Config*c=w->config;u32 word=cell(w,x,y),id=tile_id(word),physical=0;
 if(animated(c,id))physical=id;else if(id<c->count){u16 found=lookup(s,id);if(found==65535){for(found=0;found<w->budget&&s->refs[found];found++){}if(found==w->budget)return;u16 old=s->content[found];if(old!=65535)forget(s,old);s->content[found]=id;remember(s,id,found);s->refs[found]=0;s->misses++;upload(c,id,w->slots[found]);}s->refs[found]++;physical=w->slots[found];}
 volatile u16*map=(volatile u16*)(0x0600e000+((u8*)s)[4]*0x800);map[(y&31)*32+(x&31)]=(word&3072)|physical;
}
void paging_update(struct State*s,const s32*cam){
 s32*o=(s32*)s;int x=(o[15]*cam[6]+o[17]+cam[12])>>10,y=(o[16]*cam[7]+o[18]+cam[13])>>10;
 volatile u16*map=(volatile u16*)(0x0600e000+((u8*)s)[4]*0x800);if(map[s->guardIndex]!=65535){((void(*)(void*,const void*))0x08007f2f)(s,cam);page(s,cam,1);return;}
 int tx=x>>3,ty=y>>3,ox=(s32)s->lastX>>3,oy=(s32)s->lastY>>3,dx=tx-ox,dy=ty-oy;
 if(dx||dy){
  /* Native chunk caching is also used for collision queries. Refresh its
     original virtual chunks at 256px boundaries, then rebuild this viewport. */
  const s32*offset=(const s32*)0x08070800;
  if(dx>1||dx< -1||dy>1||dy< -1||((x-offset[0])>>8)!=o[9]||((y-offset[1])>>8)!=o[10]){((void(*)(void*,const void*))0x08007f2f)(s,cam);page(s,cam,0);return;}
  int oldcol=dx>0?ox:ox+30,newcol=dx>0?tx+30:tx;
  int oldrow=dy>0?oy:oy+20,newrow=dy>0?ty+20:ty;
  if(dx)for(int n=oy;n<oy+21;n++)remove_cell(s,oldcol,n);
  if(dy)for(int n=ox;n<ox+31;n++)if(!dx||n!=oldcol)remove_cell(s,n,oldrow);
  if(dx)for(int n=ty;n<ty+21;n++)add_cell(s,newcol,n);
  if(dy)for(int n=tx;n<tx+31;n++)if(!dx||n!=newcol)add_cell(s,n,newrow);
  s->lastX=x;s->lastY=y;s->calls++;s->guardIndex=(((ty+21)&31)*32+((tx+31)&31));map[s->guardIndex]=65535;
 }
 volatile u16*scroll=(volatile u16*)(0x04000010+((u8*)s)[4]*4);scroll[0]=x;scroll[1]=y;o[13]=x-cam[6]-o[11];o[14]=y-cam[7]-o[12];
}
void *paging_create(int layer,const struct Wrapper*w){
 u32 capacity=1;while(capacity<2u*w->budget+1)capacity*=2;u32 bytes=sizeof(struct State)+capacity*4+w->budget*5;
 struct State*s=((void*(*)(u32))0x0803d5b9)(bytes);if(!s)return s;
 ((void*(*)(void*,int,const void*))0x08007b79)(s,layer,w->native);
 s->lastX=s->lastY=s->calls=s->misses=0;s->mask=capacity-1;s->w=w;s->map=(u16*)(s+1);s->content=s->map+capacity*2;s->refs=s->content+w->budget;s->pinned=(u8*)(s->refs+w->budget);
 for(u32 n=0;n<capacity;n++)s->map[n*2]=65535;
 for(u32 n=0;n<w->budget;n++)s->content[n]=65535;
 *(const s32**)s=paging_vtable;return s;
}
__attribute__((section(".header"),used))const u32 paging_exports[8]={0x53544642,0x31474150,1,(u32)paging_create,(u32)paging_initial,(u32)paging_update,(u32)paging_vtable,0};
__attribute__((used))const s32 paging_vtable[6]={0,0,0,0,0,0};
