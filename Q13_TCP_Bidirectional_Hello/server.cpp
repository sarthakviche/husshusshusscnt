#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <string>
int main(){
 int s=socket(AF_INET,SOCK_STREAM,0); if(s<0){perror("socket");return 1;}
 int yes=1;setsockopt(s,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof(yes));
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(5001);a.sin_addr.s_addr=INADDR_ANY;
 if(bind(s,(sockaddr*)&a,sizeof(a))<0||listen(s,1)<0){perror("bind/listen");close(s);return 1;}
 std::cout<<"Waiting on 5001...\n";int c=accept(s,nullptr,nullptr);if(c<0){perror("accept");return 1;}
 std::string hi="Hello from server";send(c,hi.data(),hi.size(),0);
 char b[512]{};int n=recv(c,b,sizeof(b)-1,0);if(n>0)std::cout<<"Client: "<<std::string(b,n)<<'\n';
 close(c);close(s);
}
