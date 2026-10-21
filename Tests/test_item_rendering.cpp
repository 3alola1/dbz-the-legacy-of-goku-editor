#include "fury_native.hpp"
#include <iostream>
using namespace fury;
static uint64_t fingerprint(const Image& im){
 uint64_t hash=14695981039346656037ull;
 for(auto byte:im.rgba)hash=(hash^byte)*1099511628211ull;
 return hash;
}
int main(int argc,char** argv){try{
 need(argc==3,"Usage: test_item_rendering original.gba merged.gba");
 // Visually checked scanline references: bottle, Dragon Ball, device,
 // ornament, dumbbell and Z-Mart sign. All were scrambled by tile decoding.
 const std::pair<int,uint64_t> references[]={
  {25,0xb51df017d097836eull},{28,0xf3f7f71ea01c4b18ull},
  {37,0x1e02218a31938c21ull},{39,0xb8a91aeadd57b179ull},
  {41,0xc6a72c21c77e6de0ull},{77,0xec5dac89e0134941ull}
 };
 for(int input=1;input<=2;input++){
  ROM game(readFile(argv[input]));
  for(auto [id,expected]:references){
   auto& image=game.propImage(id);
   need(fingerprint(image)==expected,"Native item image differs from its intact reference.");
   need(&image==&game.propImage(id),"Item image cache is unstable.");
  }
  for(int id=0;id<game.propCount;id++){
   auto& image=game.propImage(id);
   need(image.rgba.size()==size_t(image.w)*image.h*4,"Item image dimensions are inconsistent.");
   bool visible=false;for(size_t alpha=3;alpha<image.rgba.size();alpha+=4)visible|=image.rgba[alpha]!=0;
   need(visible,"Item image is empty.");
  }
  if(game.legacyImported)
   need(fingerprint(game.propImage(83))==0x9c2b05df8db4698eull,"Imported LoG II item has a broken pixel layout.");
  std::cout<<"PASS: intact reference item images and all "<<game.propCount<<" item previews in "<<argv[input]<<"\n";
 }
 return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}}
