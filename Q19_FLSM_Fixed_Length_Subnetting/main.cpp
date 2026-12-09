#include <iostream>
#include <sstream>
#include <vector>
#include <cmath>
using namespace std;
unsigned long ipToInt(const vector<int>& o){return ((unsigned long)o[0]<<24)|((unsigned long)o[1]<<16)|((unsigned long)o[2]<<8)|o[3];}
string intToIp(unsigned long x){return to_string((x>>24)&255)+"."+to_string((x>>16)&255)+"."+to_string((x>>8)&255)+"."+to_string(x&255);}
int main(){
    string ip; int prefix, subnets;
    cout<<"Enter network IPv4 address: ";cin>>ip;
    cout<<"Enter existing prefix length (e.g. 24): ";cin>>prefix;
    cout<<"How many equal-size subnets required? ";cin>>subnets;
    vector<int> o; string p; stringstream ss(ip);
    while(getline(ss,p,'.')){try{int v=stoi(p);if(v<0||v>255)throw 1;o.push_back(v);}catch(...){cout<<"Invalid IP\n";return 1;}}
    if(o.size()!=4||prefix<0||prefix>30||subnets<1){cout<<"Invalid input\n";return 1;}
    int extra=0; while((1<<extra)<subnets) ++extra;
    int newPrefix=prefix+extra;
    if(newPrefix>30){cout<<"Not enough host bits for this many usable subnets.\n";return 1;}
    unsigned long base=ipToInt(o);
    unsigned long mask= newPrefix==0?0:(0xFFFFFFFFUL << (32-newPrefix))&0xFFFFFFFFUL;
    unsigned long network=base&mask;
    unsigned long block=1UL<<(32-newPrefix);
    cout<<"New prefix: /"<<newPrefix<<"\nSubnet mask: "<<intToIp(mask)<<"\n";
    cout<<"Subnets allocated (equal size):\n";
    for(int i=0;i<subnets;++i){
        unsigned long net=network+i*block, broadcast=net+block-1;
        cout<<"Subnet "<<i+1<<": Network "<<intToIp(net)
            <<", First host "<<intToIp(net+1)
            <<", Last host "<<intToIp(broadcast-1)
            <<", Broadcast "<<intToIp(broadcast)<<'\n';
    }
    cout<<"Note: the address entered is treated as the parent network after applying its prefix.\n";
}
