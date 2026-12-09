#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <string>
int main(){
 int s=socket(AF_INET,SOCK_STREAM,0);if(s<0){perror("socket");return 1;}
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(5001);inet_pton(AF_INET,"127.0.0.1",&a.sin_addr);
 if(connect(s,(sockaddr*)&a,sizeof(a))<0){perror("connect");close(s);return 1;}
 char b[512]{};int n=recv(s,b,sizeof(b)-1,0);if(n>0)std::cout<<"Server: "<<std::string(b,n)<<'\n';
 std::string hi="Hello from client";send(s,hi.data(),hi.size(),0);close(s);
}
