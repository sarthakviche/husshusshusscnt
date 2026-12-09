#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>
using namespace std;
struct Need{int hosts,id,prefix;unsigned long block,network;};
unsigned long ipnum(vector<int>o){return ((unsigned long)o[0]<<24)|((unsigned long)o[1]<<16)|((unsigned long)o[2]<<8)|o[3];}
string ipstr(unsigned long x){return to_string((x>>24)&255)+"."+to_string((x>>16)&255)+"."+to_string((x>>8)&255)+"."+to_string(x&255);}
int main(){
 string ip;int parent;cout<<"Parent network IPv4: ";cin>>ip;cout<<"Parent prefix: ";cin>>parent;
 vector<int>o;stringstream ss(ip);string p;while(getline(ss,p,'.')){try{int v=stoi(p);if(v<0||v>255)throw 1;o.push_back(v);}catch(...){cout<<"Invalid IP\n";return 1;}}
 if(o.size()!=4||parent<0||parent>30){cout<<"Invalid network/prefix\n";return 1;}
 int n;cout<<"Number of subnets: ";cin>>n;if(n<=0)return 1;
 vector<Need>a(n);for(int i=0;i<n;++i){a[i].id=i+1;cout<<"Required usable hosts for subnet "<<i+1<<": ";cin>>a[i].hosts;if(a[i].hosts<1)return 1;
  int bits=0;while(((1<<bits)-2)<a[i].hosts)++bits;a[i].prefix=32-bits;a[i].block=1UL<<bits;}
 sort(a.begin(),a.end(),[](const Need&x,const Need&y){return x.block>y.block;});
 unsigned long base=ipnum(o);unsigned long parentMask=(0xFFFFFFFFUL<<(32-parent))&0xFFFFFFFFUL;unsigned long start=base&parentMask;
 unsigned long end=start+(1UL<<(32-parent));unsigned long cur=start;
 for(auto &x:a){cur=((cur+x.block-1)/x.block)*x.block;x.network=cur;cur+=x.block;if(cur>end){cout<<"Requested subnets do not fit in parent block.\n";return 1;}}
 cout<<"VLSM allocation (largest host requirement first):\n";
 for(auto &x:a){unsigned long mask=(0xFFFFFFFFUL<<(32-x.prefix))&0xFFFFFFFFUL;cout<<"Subnet "<<x.id<<" hosts="<<x.hosts<<" /"<<x.prefix<<" mask="<<ipstr(mask)<<" network="<<ipstr(x.network)<<" first="<<ipstr(x.network+1)<<" last="<<ipstr(x.network+x.block-2)<<" broadcast="<<ipstr(x.network+x.block-1)<<'\n';}
}
