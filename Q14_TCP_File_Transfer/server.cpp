#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
bool recvAll(int fd,void* data,size_t len){char*p=(char*)data;while(len){ssize_t n=recv(fd,p,len,0);if(n<=0)return false;p+=n;len-=n;}return true;}
uint64_t ntohll(uint64_t x){
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
 return ((uint64_t)ntohl(x&0xffffffff)<<32)|ntohl(x>>32);
#else
 return x;
#endif
}
int main(){
 int s=socket(AF_INET,SOCK_STREAM,0);if(s<0){perror("socket");return 1;}
 int y=1;setsockopt(s,SOL_SOCKET,SO_REUSEADDR,&y,sizeof(y));
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(5002);a.sin_addr.s_addr=INADDR_ANY;
 if(bind(s,(sockaddr*)&a,sizeof(a))<0||listen(s,1)<0){perror("bind/listen");return 1;}
 std::cout<<"Waiting for file on port 5002...\n";int c=accept(s,nullptr,nullptr);if(c<0){perror("accept");return 1;}
 uint16_t nameLenNet;uint64_t sizeNet;
 if(!recvAll(c,&nameLenNet,sizeof(nameLenNet))){std::cerr<<"Header error\n";return 1;}
 uint16_t nameLen=ntohs(nameLenNet);if(nameLen==0||nameLen>200){std::cerr<<"Invalid filename length\n";return 1;}
 std::string name(nameLen,'\0');if(!recvAll(c,name.data(),nameLen)||!recvAll(c,&sizeNet,sizeof(sizeNet))){std::cerr<<"Header error\n";return 1;}
 uint64_t size=ntohll(sizeNet);
 std::string safe="received_"+name.substr(name.find_last_of("/\\")==std::string::npos?0:name.find_last_of("/\\")+1);
 std::ofstream out(safe,std::ios::binary);if(!out){std::cerr<<"Cannot create output\n";return 1;}
 char buf[8192];uint64_t left=size;
 while(left){size_t want=(left>sizeof(buf)?sizeof(buf):(size_t)left);ssize_t n=recv(c,buf,want,0);if(n<=0){std::cerr<<"Transfer interrupted\n";return 1;}out.write(buf,n);left-=n;}
 out.close();std::cout<<"Saved "<<size<<" bytes to "<<safe<<'\n';close(c);close(s);
}
