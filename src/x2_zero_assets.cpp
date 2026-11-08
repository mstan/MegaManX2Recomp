/* Adapted from X1 8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c.
 * X2 imports only X3 Zero; native X2 weapons need no external pack. */
#include "x2_zero_assets.h"
#include "sha256.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace {
using Bytes = std::vector<uint8_t>;
namespace fs = std::filesystem;
void require(bool ok, const char *why) { if (!ok) throw std::runtime_error(why); }
void put(Bytes& b, unsigned v, unsigned n=2) { while (n--) { b.push_back(uint8_t(v)); v >>= 8; } }
void append(Bytes& b, const Bytes& a) { b.insert(b.end(),a.begin(),a.end()); }
struct Rom {
  Bytes data;
  Rom(const char *path, unsigned game) {
    require(path && *path,"Select the original source ROM.");
    std::ifstream f(fs::u8path(path),std::ios::binary|std::ios::ate);
    require(bool(f),"Cannot open the source ROM.");
    auto n=f.tellg(); require(n>0 && n<=8*1024*1024,"Unsupported source ROM size.");
    data.resize(size_t(n)); f.seekg(0); f.read(reinterpret_cast<char*>(data.data()),n);
    require(bool(f),"Cannot read the source ROM.");
    if (data.size()%32768==512) data.erase(data.begin(),data.begin()+512);
    uint8_t digest[32]; sha256_compute(data.data(),data.size(),digest);
    const char *expected=game==2 ? "f3246755f608a1e1dc9c848b61da3b824c7853b29b3be40df6fc7f2793a887ed" :
      "65b03268afac296330e8ff8d60dd0825879e13ed658b37713c034a3bd074f1d7";
    char actual[65]; for (unsigned i=0;i<32;++i) std::snprintf(actual+i*2,3,"%02x",digest[i]);
    require(std::string(actual)==expected,game==2 ? "Select the original Mega Man X2 USA ROM." :
      "Select the original Mega Man X3 USA ROM.");
  }
  size_t offset(unsigned a) const {
    require((a&65535)>=32768,"Invalid source ROM address.");
    return ((a>>16)&127)*32768+(a&32767);
  }
  Bytes raw(size_t p,size_t n) const {
    require(p<=data.size() && n<=data.size()-p,"Source ROM read exceeds bounds.");
    return Bytes(data.begin()+p,data.begin()+p+n);
  }
  Bytes at(unsigned a,size_t n) const { return raw(offset(a),n); }
  unsigned integer(unsigned a,unsigned n=2) const {
    Bytes b=at(a,n); unsigned v=0; for (unsigned i=0;i<n;++i) v|=unsigned(b[i])<<(i*8); return v;
  }
};
struct Tiles { std::array<uint8_t,8192> bytes{}, known{}; };
void transfer(const Rom& r,unsigned table,unsigned pose,Tiles& t) {
  unsigned a=(table&0xff0000)|((table+r.integer(table+pose*2))&65535);
  for (unsigned i=0;i<64;++i,a+=6) {
    unsigned count=r.integer(a,1); if (!count) return;
    unsigned target=r.integer(a+4),start=((target&32767)-0x6000)*2,length=count*16;
    require(start<=8192 && length<=8192-start,"Invalid source sprite transfer.");
    Bytes b=r.at(r.integer(a+1,3),length);
    std::copy(b.begin(),b.end(),t.bytes.begin()+start);
    std::fill_n(t.known.begin()+start,length,1);
    if (target&32768) return;
  }
  throw std::runtime_error("Unterminated source sprite transfer.");
}
struct Pose { int left=0,top=0,width=0,height=0; Bytes pixels; };
Pose pose(const Rom& r,unsigned group,unsigned number,const Tiles& t,bool zero=false) {
  unsigned table=r.integer(0x8d8000+group*3,3),a=r.integer(table+number*3,3),n=r.integer(a,1);
  require(n<=64,"Invalid source sprite piece count.");
  Bytes pieces=r.at(a+1,n*4); Pose p;
  if (zero) { p.left=p.top=-64;p.width=p.height=128; }
  else if (n) {
    int right=-256,bottom=-256;p.left=p.top=256;
    for (unsigned i=0;i<n;++i) {
      int x=int8_t(pieces[i*4+1]),y=int8_t(pieces[i*4+2]),size=pieces[i*4]&32?16:8;
      p.left=std::min(p.left,x);p.top=std::min(p.top,y);right=std::max(right,x+size);bottom=std::max(bottom,y+size);
    }
    p.width=right-p.left;p.height=bottom-p.top;
  }
  require(p.width<=256 && p.height<=256,"Source sprite exceeds extraction bounds.");
  p.pixels.resize(p.width*p.height);
  for (int i=int(n)-1;i>=0;--i) {
    unsigned flags=pieces[i*4],tile=pieces[i*4+3],size=flags&32?16:8;
    int x=int8_t(pieces[i*4+1]),y=int8_t(pieces[i*4+2]);
    require(zero || !(flags&14),"Unexpected source weapon palette.");
    for (unsigned dy=0;dy<size;++dy) for (unsigned dx=0;dx<size;++dx) {
      unsigned tx=flags&64?size-1-dx:dx,ty=flags&128?size-1-dy:dy;
      unsigned number=(((tile>>4)+ty/8)&15)*16+((tile+tx/8)&15),bits=number*32+(ty&7)*2,color=0;
      for (unsigned plane=0;plane<4;++plane) {
        unsigned index=bits+(plane/2)*16+plane%2;
        require(zero || t.known[index],"Unresolved inherited source graphics.");
        color|=((t.bytes[index]>>(7-(tx&7)))&1)<<plane;
      }
      if (color) {
        int px=x+int(dx)-p.left,py=y+int(dy)-p.top;
        require(px>=0 && py>=0 && px<p.width && py<p.height,"Source sprite exceeds canvas.");
        if (zero) color+=(((flags>>1)&7)|(group>=0x6f?0:group==0x50?3:1))*16;
        p.pixels[py*p.width+px]=uint8_t(color);
      }
    }
  }
  return p;
}
Bytes menu(const Rom& r,unsigned game,unsigned resource);
Bytes zero_assets(const Rom& r) {
  Bytes out{'M','M','X','Z','E','R','O','8'};
  for (unsigned v : {128,128,64,64,117,35}) put(out,v);
  std::array<unsigned,256> colors{};
  for (unsigned key : {0xd0,0xd2}) {
    unsigned a=0x860000|r.integer(0x868180+key);
    for (unsigned i=0;;++i,a+=4) {
      require(i<32,"Unterminated source palette.");
      unsigned count=r.integer(a,1);if (!count) break;
      unsigned source=0x8c0000|r.integer(a+1),dest=r.integer(a+3,1);
      require(dest+count<=256,"Source palette exceeds CGRAM.");
      for (unsigned j=0;j<count;++j) colors[dest+j]=r.integer(source+j*2);
    }
  }
  for (unsigned i=0;i<16;++i) colors[176+i]=r.integer(0x8cb5a0+i*2);
  for (unsigned i=0;i<16;++i) colors[128+i]=r.integer(0x8cb100+i*2);
  for (unsigned i=0;i<16;++i) colors[160+i]=r.integer(0x8cb0e0+i*2);
  for (unsigned i=128;i<256;++i) put(out,colors[i]);
  Bytes bounds=r.at(0x86b837,40);for (unsigned i=1;i<40;i+=4) bounds[i]-=8;
  append(out,bounds);append(out,r.at(0x2c8d20,64));append(out,r.at(0x2c8de0,64));append(out,r.at(0x8cb0e0,32));
  append(out,r.at(0x3fcc74,0x474));append(out,r.at(0x399161,120));append(out,r.at(0x3991d9,76));
  const unsigned groups[][3]={{0x4a,117,0x85d6a8},{0x4b,21,0x85db47},{0x50,14,0x85e6e0}};
  for (auto& g : groups) { Tiles t;for (unsigned i=0;i<g[1];++i) { transfer(r,g[2],i,t);append(out,pose(r,g[0],i,t,true).pixels); } }
  for (unsigned a : {0x8caf60,0x8caf80,0x8ca5e0}) append(out,r.at(a,32));
  Tiles t; Bytes common=menu(r,3,0x0a);
  require(common.size()==4096,"Unexpected Zero common graphics size.");
  std::copy(common.begin(),common.end(),t.bytes.begin()+0x1000);
  for (unsigned group : {0x6f,0x70,0x71}) for (unsigned i=0;i<22;++i)
    append(out,pose(r,group,i,t,true).pixels);
  /* Original $09:8000 resource1 uploads the global SFX bank at SPC1870.
   * SFX02 occupies19A4..19DC;46 occupies2D16..2D6B. Keep original bytes
   * private, and relocate only when installing into the native X2 driver. */
  append(out,r.at(0x098d64,57));append(out,r.at(0x09a0d6,86));
  return out;
}
Bytes menu(const Rom& r,unsigned game,unsigned resource=0x4c) {
  unsigned rec=(game==2?0x86fa01:0x86f732)+resource*5,length=r.integer(rec+3);
  size_t p=r.offset(r.integer(rec,3));Bytes b;
  while (b.size()<length) {
    unsigned control=r.raw(p++,1)[0];
    for (unsigned bit=128;bit && b.size()<length;bit>>=1) {
      if (control&bit) {
        Bytes pair=r.raw(p,2);p+=2;unsigned count=pair[0]>>2,distance=((pair[0]&3)<<8)|pair[1];
        require(count && distance && distance<=b.size() && b.size()+count<=length,"Invalid source menu backreference.");
        while (count--) b.push_back(b[b.size()-distance]);
      } else b.push_back(r.raw(p++,1)[0]);
    }
  }
  return b;
}
void publish(const char *output,const Bytes& bytes) {
  fs::path path=fs::u8path(output),temp=path;
  static std::atomic<unsigned> sequence{0};
  /* Two local peers can prepare the same verified ROM concurrently. Each
   * writer publishes a complete pack atomically from its own temporary file. */
#ifdef _WIN32
  temp+="."+std::to_string(GetCurrentProcessId())+".tmp";
#else
  temp+="."+std::to_string(getpid())+".tmp";
#endif
  temp+="."+std::to_string(sequence.fetch_add(1));
  if (!path.parent_path().empty()) fs::create_directories(path.parent_path());
  try {
    std::ofstream f(temp,std::ios::binary|std::ios::trunc);require(bool(f),"Cannot create local mod cache.");
    f.write(reinterpret_cast<const char*>(bytes.data()),std::streamsize(bytes.size()));f.close();
    require(bool(f),"Cannot write local mod cache.");
#ifdef _WIN32
    require(MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0,"Cannot publish local mod cache.");
#else
    fs::rename(temp,path);
#endif
  } catch (...) { std::error_code ec;fs::remove(temp,ec);throw; }
}
}
int X2ZeroAssetsBuild(const char *rom,const char *output,char *error,size_t size) {
  try {
    require(output && *output,"Select a local Zero asset cache path.");
    Rom r(rom,3);
    require(!fs::exists(fs::u8path(output)) || !fs::equivalent(fs::u8path(rom),fs::u8path(output)),
            "The Zero cache must not replace the source ROM.");
    publish(output,zero_assets(r));
    if (error && size) error[0]=0;
    return 1;
  } catch (const std::exception& e) { if (error && size) std::snprintf(error,size,"%s",e.what());return 0; }
}
X2ZeroAssets *X2ZeroAssetsFromRom(const char *path,char *error,size_t size) {
  try {
    Rom r(path,3);Bytes bytes=zero_assets(r);
    return X2ZeroAssetsLoadBytes(bytes.data(),bytes.size(),error,size);
  } catch(const std::exception& e) {if(error && size)std::snprintf(error,size,"%s",e.what());return nullptr;}
}
