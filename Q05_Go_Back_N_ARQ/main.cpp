#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    int total, window; double Tt,Tp;
    cout<<"Number of frames: "; cin>>total;
    cout<<"Sender window size N: "; cin>>window;
    cout<<"Transmission time Tt: "; cin>>Tt;
    cout<<"Propagation time Tp: "; cin>>Tp;
    if(total<=0 || window<=0 || Tt<0 || Tp<0){cout<<"Invalid input\n";return 1;}
    double now=0; int base=0;
    cout<<"\nGo-Back-N simulation (no losses assumed)\n";
    while(base<total) {
        int end=min(base+window,total);
        cout<<"Sender window ["<<base<<".."<<end-1<<"] starts at t="<<now<<"\n";
        for(int f=base;f<end;++f)
            cout<<"  Send frame "<<f<<" at "<<now+ (f-base)*Tt<<", timer expires at "<<now+(f-base)*Tt+Tt+2*Tp<<"\n";
        double ackTime=now+(end-base)*Tt+2*Tp;
        cout<<"Receiver accepts in-order frames "<<base<<" to "<<end-1<<"; cumulative ACK "<<end<<" at "<<ackTime<<"\n";
        now=ackTime; base=end;
    }
    cout<<"All frames acknowledged. Total simulated time: "<<now<<'\n';
}
