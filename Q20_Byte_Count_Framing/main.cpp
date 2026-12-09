#include <iostream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;
int main(){
 int n;cout<<"Number of frames: ";cin>>n;if(n<=0)return 1;
 cin.ignore();vector<string> frames(n);
 for(int i=0;i<n;++i){cout<<"Payload for frame "<<i+1<<": ";getline(cin,frames[i]);}
 cout<<"Transmitted byte-count frames:\n";
 for(auto&s:frames)cout<<s.size()+1<<":"<<s<<'\n';
 cout<<"(Count includes the one-byte count field in this simplified character demonstration.)\n";
}
