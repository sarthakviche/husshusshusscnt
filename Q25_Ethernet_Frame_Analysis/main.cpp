#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <sstream>
using namespace std;
int main(){
 cout<<"Enter Ethernet frame bytes as hex pairs (spaces between bytes):\n";
 string line;getline(cin,line);if(line.empty())getline(cin,line);
 stringstream ss(line);string h;vector<int>b;
 while(ss>>h){if(h.size()!=2){cout<<"Each byte must be two hex digits\n";return 1;}try{b.push_back(stoi(h,nullptr,16));}catch(...){cout<<"Invalid hex\n";return 1;}}
 if(b.size()<14){cout<<"Frame must contain at least 14 bytes (Ethernet II header)\n";return 1;}
 auto mac=[&](int i){for(int j=0;j<6;++j){if(j)cout<<":";cout<<hex<<setw(2)<<setfill('0')<<b[i+j];}cout<<dec;};
 cout<<"Destination MAC address: ";mac(0);
 cout<<"\nSource MAC address: ";mac(6);
 unsigned type=(b[12]<<8)|b[13];
 cout<<"\nType/Length field: 0x"<<hex<<setw(4)<<setfill('0')<<type<<dec;
 if(type>=0x0600)cout<<" (EtherType)";
 else cout<<" (IEEE 802.3 length field)";
 if(type==0x0800)cout<<"\nPayload type: IPv4";
 else if(type==0x0806)cout<<"\nPayload type: ARP";
 else if(type==0x86DD)cout<<"\nPayload type: IPv6";
 cout<<"\n";
}
