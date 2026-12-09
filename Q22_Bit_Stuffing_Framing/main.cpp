#include <iostream>
#include <string>
using namespace std;
int main(){
 string data;cout<<"Enter binary payload: ";cin>>data;
 if(data.find_first_not_of("01")!=string::npos){cout<<"Binary data only\n";return 1;}
 string stuffed="01111110";int ones=0;
 for(char c:data){stuffed+=c;if(c=='1'){++ones;if(ones==5){stuffed+='0';ones=0;}}else ones=0;}
 stuffed+="01111110";
 cout<<"Stuffed frame: "<<stuffed<<'\n';
 string out;ones=0;
 for(size_t i=8;i+8<stuffed.size();++i){char c=stuffed[i];out+=c;if(c=='1'){++ones;if(ones==5){++i;ones=0;}}else ones=0;}
 cout<<"Destuffed data: "<<out<<'\n';
}
