#include <iostream>
using namespace std;
int main(){
    int n; double Tt,Tp;
    cout<<"Number of frames: ";cin>>n;
    cout<<"Tt: ";cin>>Tt; cout<<"Tp: ";cin>>Tp;
    if(n<=0||Tt<0||Tp<0){cout<<"Invalid input\n";return 1;}
    int seq=0; double t=0;
    for(int i=0;i<n;++i){
        cout<<"Frame "<<i+1<<" | seq="<<seq<<" | outstanding=1 | transmitted=yes\n";
        double sent=t, ack=sent+Tt+2*Tp;
        cout<<"Timer starts at "<<sent<<", ACK "<<seq<<" received at "<<ack<<'\n';
        cout<<"Outstanding=0, acknowledged=yes\n";
        t=ack; seq^=1;
    }
    cout<<"Total time: "<<t<<'\n';
}
