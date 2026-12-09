#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>
using namespace std;
int main(){
 cout<<"Enter packet bytes as hex pairs separated by spaces (Ethernet frame, minimum 14 bytes):\n";
 string line;getline(cin,line);if(line.empty())getline(cin,line);
 stringstream ss(line);vector<unsigned char>b;string h;
 while(ss>>h){if(h.size()!=2||!isxdigit((unsigned char)h[0])||!isxdigit((unsigned char)h[1])){cout<<"Invalid hex byte: "<<h<<'\n';return 1;}b.push_back((unsigned char)stoi(h,nullptr,16));}
 if(b.size()<14){cout<<"Frame too short for Ethernet II header\n";return 1;}
 auto mac=[&](int p){for(int i=0;i<6;++i){if(i)cout<<":";cout<<hex<<setw(2)<<setfill('0')<<(int)b[p+i];}cout<<dec;};
 cout<<"Ethernet destination MAC: ";mac(0);cout<<"\nEthernet source MAC: ";mac(6);
 unsigned type=(b[12]<<8)|b[13];cout<<"\nEtherType: 0x"<<hex<<type<<dec<<'\n';
 int off=14;
 if(type==0x0800){
  if(b.size()<off+20){cout<<"Truncated IPv4 header\n";return 0;}
  int ihl=(b[off]&15)*4;if(ihl<20||b.size()<off+ihl){cout<<"Invalid/truncated IPv4 header\n";return 0;}
  cout<<"IPv4 source: "<<(int)b[off+12]<<'.'<<(int)b[off+13]<<'.'<<(int)b[off+14]<<'.'<<(int)b[off+15];
  cout<<"\nIPv4 destination: "<<(int)b[off+16]<<'.'<<(int)b[off+17]<<'.'<<(int)b[off+18]<<'.'<<(int)b[off+19];
  int proto=b[off+9];cout<<"\nIPv4 header length: "<<ihl<<"\nProtocol: "<<proto<<(proto==6?" (TCP)":proto==17?" (UDP)":" (other)")<<'\n';
  off+=ihl;
  if(proto==6&&b.size()>=off+20){cout<<"TCP source port: "<<((b[off]<<8)|b[off+1])<<"\nTCP destination port: "<<((b[off+2]<<8)|b[off+3])<<"\nTCP header length: "<<((b[off+12]>>4)*4)<<'\n';}
  else if(proto==17&&b.size()>=off+8){cout<<"UDP source port: "<<((b[off]<<8)|b[off+1])<<"\nUDP destination port: "<<((b[off+2]<<8)|b[off+3])<<"\nUDP length: "<<((b[off+4]<<8)|b[off+5])<<'\n';}
 }else if(type==0x0806)cout<<"Payload is ARP\n";
 else cout<<"Non-IPv4 EtherType / other Ethernet payload\n";
}
