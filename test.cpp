#define ITCH_READER_NO_MAIN
#include "main.cpp"
#include <sstream>
static void put16(std::string& s,unsigned x){s.push_back(char(x>>8));s.push_back(char(x));}
int main(){
  std::string payload(36,'\0'); payload[0]='A'; payload[19]='B'; payload[20]=0;payload[21]=0;payload[22]=0;payload[23]=9;
  std::memcpy(payload.data()+24,"ABC     ",8); payload[35]=42;
  std::string wire; put16(wire,36); wire+=payload;
  std::istringstream input(wire); auto out=ItchParser{}.parse(input);
  assert(out.size()==1 && out[0].type=='A' && out[0].side=='B' && out[0].shares==9 && out[0].stock=="ABC" && out[0].price==42);
  std::cout<<"PASS ITCH frame and add-order decode test\n";
}
