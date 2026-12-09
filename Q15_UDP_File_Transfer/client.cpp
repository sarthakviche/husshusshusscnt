#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <string>
#include <iostream>
#include <vector>
struct Header{uint32_t seq,total;};
int main(int argc,char**argv){
 if(argc!=2){std::cerr<<"Usage: "<<argv[0]<<" <file>\n";return 1;}
 std::ifstream in(argv[1],std::ios::binary);if(!in){std::cerr<<"Cannot open file\n";return 1;}
 std::vector<std::string> chunks;char b[1000];
 while(in){in.read(b,sizeof(b));if(in.gcount()>0)chunks.emplace_back(b,in.gcount());}
 if(chunks.empty())chunks.emplace_back("");
 int s=socket(AF_INET,SOCK_DGRAM,0);if(s<0){perror("socket");return 1;}
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(5003);inet_pton(AF_INET,"127.0.0.1",&a.sin_addr);
 uint32_t total=chunks.size();char packet[1200];
 for(uint32_t i=0;i<total;++i){
  Header h{htonl(i),htonl(total)};memcpy(packet,&h,sizeof(h));memcpy(packet+sizeof(h),chunks[i].data(),chunks[i].size());
  bool acked=false;
  for(int attempt=0;attempt<10&&!acked;++attempt){
   sendto(s,packet,sizeof(h)+chunks[i].size(),0,(sockaddr*)&a,sizeof(a));
   timeval tv{1,0};setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,&tv,sizeof(tv));
   uint32_t ack;ssize_t n=recv(s,&ack,sizeof(ack),0);
   if(n==(ssize_t)sizeof(ack)&&ntohl(ack)==i+1)acked=true;
  }
  if(!acked){std::cerr<<"Chunk "<<i<<" not acknowledged; aborting\n";close(s);return 1;}
 }
 std::cout<<"Sent "<<total<<" UDP chunks.\n";close(s);
}
