#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    int total, w; double Tt,Tp;
    cout<<"Number of frames: ";cin>>total;
    cout<<"Window size: ";cin>>w;
    cout<<"Tt: ";cin>>Tt; cout<<"Tp: ";cin>>Tp;
    if(total<=0||w<=0||Tt<0||Tp<0){cout<<"Invalid input\n";return 1;}
    vector<bool> ack(total,false);
    double now=0;
    for(int base=0;base<total;base+=w) {
        int end=min(base+w,total);
        cout<<"\nPeer-to-peer sender window "<<base<<" to "<<end-1<<'\n';
        for(int i=base;i<end;++i) {
            double sent=now+(i-base)*Tt;
            cout<<"Frame "<<i<<": send="<<sent<<", individual timer expiry="<<sent+Tt+2*Tp<<'\n';
            ack[i]=true; // ideal link: every individual ACK arrives
        }
        for(int i=base;i<end;++i) cout<<"ACK "<<i<<": "<<(ack[i]?"received":"pending")<<'\n';
        now += (end-base)*Tt + 2*Tp;
    }
    cout<<"\nAll individually acknowledged frames delivered. Total simulated time: "<<now<<'\n';
}
