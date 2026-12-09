#include <iostream>
using namespace std;
int main(){
    int frames; double Tt,Tp;
    cout<<"Number of frames: ";cin>>frames;
    cout<<"Transmission time Tt: ";cin>>Tt;
    cout<<"Propagation time Tp: ";cin>>Tp;
    if(frames<=0||Tt<0||Tp<0){cout<<"Invalid input\n";return 1;}
    double time=0;
    for(int i=1;i<=frames;++i){
        double txEnd=time+Tt, ack=txEnd+2*Tp;
        cout<<"Frame "<<i<<": send at "<<time<<", timer/ACK completion at "<<ack<<'\n';
        time=ack;
    }
    cout<<"Total time (no losses): "<<time<<'\n';
    cout<<"Stop-and-Wait ARQ adds timeout and retransmission if ACK is missing.\n";
}
