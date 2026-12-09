#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <cstring>
#include <vector>
struct Header{uint32_t seq,total;};
int main(){
 int s=socket(AF_INET,SOCK_DGRAM,0);if(s<0){perror("socket");return 1;}
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(5003);a.sin_addr.s_addr=INADDR_ANY;
 if(bind(s,(sockaddr*)&a,sizeof(a))<0){perror("bind");return 1;}
 std::cout<<"UDP receiver waiting on 5003...\n";
 sockaddr_in peer{};socklen_t plen=sizeof(peer);char buf[1200];
 uint32_t expected=0,total=0;std::ofstream out;
 while(true){
  ssize_t n=recvfrom(s,buf,sizeof(buf),0,(sockaddr*)&peer,&plen);if(n<(ssize_t)sizeof(Header))continue;
  Header h;memcpy(&h,buf,sizeof(h));uint32_t seq=ntohl(h.seq),tot=ntohl(h.total);total=tot;
  if(seq==0 && !out.is_open())out.open("udp_received_file",std::ios::binary);
  if(seq==expected && out){out.write(buf+sizeof(Header),n-sizeof(Header));++expected;}
  uint32_t ack=htonl(expected);sendto(s,&ack,sizeof(ack),0,(sockaddr*)&peer,plen);
  if(total>0 && expected==total)break;
 }
 if(out)out.close();std::cout<<"Received "<<expected<<" chunks into udp_received_file\n";close(s);
}
