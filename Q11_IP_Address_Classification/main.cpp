#include <iostream>
#include <sstream>
#include <vector>
using namespace std;
int main(){
    string ip; cout<<"Enter IPv4 address: ";cin>>ip;
    stringstream ss(ip); string part; vector<int> o;
    while(getline(ss,part,'.')){
        if(part.empty()){cout<<"Invalid IPv4 address\n";return 1;}
        try{size_t p; int x=stoi(part,&p); if(p!=part.size()||x<0||x>255) throw 1; o.push_back(x);}
        catch(...){cout<<"Invalid IPv4 address\n";return 1;}
    }
    if(o.size()!=4){cout<<"Invalid IPv4 address\n";return 1;}
    int a=o[0]; string cls,mask;
    if(a<=127){cls="A";mask="255.0.0.0";}
    else if(a<=191){cls="B";mask="255.255.0.0";}
    else if(a<=223){cls="C";mask="255.255.255.0";}
    else if(a<=239){cls="D (multicast)";mask="Not applicable";}
    else {cls="E (experimental/reserved)";mask="Not applicable";}
    cout<<"Class: "<<cls<<"\nDefault classful mask: "<<mask<<'\n';
    if(a==10 || (a==172&&o[1]>=16&&o[1]<=31) || (a==192&&o[1]==168))
        cout<<"Private address range\n";
    else cout<<"Not in the three RFC1918 private ranges (special-purpose ranges may still apply)\n";
    if(a==127) cout<<"Loopback range\n";
    if(a==169&&o[1]==254) cout<<"Link-local range\n";
}
