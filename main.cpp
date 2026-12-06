#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

static std::uint16_t be16(const std::uint8_t* p) { return (std::uint16_t(p[0])<<8)|p[1]; }
static std::uint32_t be32(const std::uint8_t* p) { return (std::uint32_t(p[0])<<24)|(std::uint32_t(p[1])<<16)|(std::uint32_t(p[2])<<8)|p[3]; }
static std::uint64_t be48(const std::uint8_t* p) { std::uint64_t v=0; for(int i=0;i<6;i++) v=(v<<8)|p[i]; return v; }
static std::uint64_t be64(const std::uint8_t* p) { std::uint64_t v=0; for(int i=0;i<8;i++) v=(v<<8)|p[i]; return v; }
static std::string symbol(const std::uint8_t* p, std::size_t n) { std::size_t end=n; while(end && p[end-1]==' ') --end; return std::string(reinterpret_cast<const char*>(p),end); }

struct Message { char type{}; std::uint64_t timestamp_ns{}; std::uint64_t order_ref{}; std::string stock; std::uint32_t shares{}; std::uint32_t price{}; char side{}; };
class ItchParser {
  static std::size_t length_for(char t) {
    switch(t) {
      case 'S': return 12;
      case 'A': return 36;
      case 'F': return 40;
      case 'E': return 31;
      case 'C': return 36;
      case 'X': return 23;
      case 'D': return 19;
      case 'U': return 35;
      case 'P': return 44;
      case 'Q': return 40;
      default: return 0;
    }
  }
public:
  std::vector<Message> parse(std::istream& in) const {
    std::vector<Message> out;
    while (true) {
      std::uint8_t lenbuf[2];
      in.read(reinterpret_cast<char*>(lenbuf),2);
      if (in.gcount()==0) break;
      if (in.gcount()!=2) throw std::runtime_error("truncated ITCH frame length");
      auto len=be16(lenbuf);
      if (!len || len>4096) throw std::runtime_error("invalid ITCH frame length");
      std::vector<std::uint8_t> b(len);
      in.read(reinterpret_cast<char*>(b.data()),len);
      if (static_cast<std::size_t>(in.gcount())!=len) throw std::runtime_error("truncated ITCH message");
      char type=static_cast<char>(b[0]);
      auto expected=length_for(type);
      if (!expected) continue;
      if (expected!=len) throw std::runtime_error(std::string("unexpected message length for ")+type);
      Message m; m.type=type;
      switch(type) {
        case 'A': case 'F':
          m.timestamp_ns=be48(b.data()+5); m.order_ref=be64(b.data()+11); m.side=static_cast<char>(b[19]);
          m.shares=be32(b.data()+20); m.stock=symbol(b.data()+24,8); m.price=be32(b.data()+32); break;
        case 'E': case 'C':
          m.timestamp_ns=be48(b.data()+5); m.order_ref=be64(b.data()+11); m.shares=be32(b.data()+19);
          if(type=='C') m.price=be32(b.data()+32);
          break;
        case 'X': case 'D':
          m.timestamp_ns=be48(b.data()+5); m.order_ref=be64(b.data()+11); if(type=='X') m.shares=be32(b.data()+19); break;
        case 'U':
          m.timestamp_ns=be48(b.data()+5); m.order_ref=be64(b.data()+11); break;
        case 'P':
          m.timestamp_ns=be48(b.data()+5); m.order_ref=be64(b.data()+11); m.side=static_cast<char>(b[19]);
          m.shares=be32(b.data()+20); m.stock=symbol(b.data()+24,8); m.price=be32(b.data()+32); break;
        default: break;
      }
      out.push_back(std::move(m));
    }
    return out;
  }
};
#ifndef ITCH_READER_NO_MAIN
int main(int argc,char** argv) {
  if(argc!=2) { std::cerr<<"usage: itch_reader <length-prefixed-itch-file>\n"; return 2; }
  try { std::ifstream f(argv[1],std::ios::binary); if(!f) throw std::runtime_error("cannot open input");
    auto msgs=ItchParser{}.parse(f); std::array<std::uint64_t,256> counts{}; for(auto&m:msgs) counts[static_cast<unsigned char>(m.type)]++;
    std::cout<<"decoded_messages="<<msgs.size()<<"\n"; for(int i=0;i<256;i++) if(counts[i]) std::cout<<char(i)<<" "<<counts[i]<<"\n";
  } catch(const std::exception& e) { std::cerr<<"parse error: "<<e.what()<<"\n"; return 1; }
}
#endif
