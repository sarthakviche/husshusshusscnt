#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
bool sendAll(int fd,const void* data,size_t len){const char*p=(const char*)data;while(len){ssize_t n=send(fd,p,len,0);if(n<=0)return false;p+=n;len-=n;}return true;}
uint64_t htonll(uint64_t x){
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
 return ((uint64_t)htonl(x&0xffffffff)<<32)|htonl(x>>32);
#else
 return x;
#endif
}
int main(int argc,char**argv){
 if(argc!=2){std::cerr<<"Usage: "<<argv[0]<<" <file>\n";return 1;}
 std::ifstream in(argv[1],std::ios::binary|std::ios::ate);if(!in){std::cerr<<"Cannot open file\n";return 1;}
 uint64_t size=(uint64_t)in.tellg();in.seekg(0);
 std::string name=argv[1];if(name.size()>200){std::cerr<<"Filename too long\n";return 1;}
 int s=socket(AF_INET,SOCK_STREAM,0);if(s<0){perror("socket");return 1;}
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(5002);inet_pton(AF_INET,"127.0.0.1",&a.sin_addr);
 if(connect(s,(sockaddr*)&a,sizeof(a))<0){perror("connect");return 1;}
 uint16_t nl=htons((uint16_t)name.size());uint64_t sz=htonll(size);
 if(!sendAll(s,&nl,sizeof(nl))||!sendAll(s,name.data(),name.size())||!sendAll(s,&sz,sizeof(sz))){std::cerr<<"Header send failed\n";return 1;}
 char b[8192];while(in){in.read(b,sizeof(b));std::streamsize n=in.gcount();if(n>0&&!sendAll(s,b,(size_t)n)){std::cerr<<"Send failed\n";return 1;}}
 std::cout<<"Sent "<<size<<" bytes.\n";shutdown(s,SHUT_WR);close(s);
}
