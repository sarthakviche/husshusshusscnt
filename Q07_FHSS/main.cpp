#include <iostream>
#include <vector>
#include <random>
using namespace std;
int main(){
    int channels, hops, seed;
    cout<<"Number of frequency channels: ";cin>>channels;
    cout<<"Number of hops: ";cin>>hops;
    cout<<"Random seed (integer): ";cin>>seed;
    if(channels<2||hops<=0){cout<<"Invalid input\n";return 1;}
    mt19937 rng(seed); uniform_int_distribution<int> dist(0,channels-1);
    cout<<"Hop sequence:\n";
    for(int i=0;i<hops;++i) cout<<"Time slot "<<i+1<<" -> Channel "<<dist(rng)<<'\n';
}
