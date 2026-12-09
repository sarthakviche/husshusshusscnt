#include <iostream>
#include <string>
using namespace std;
int main(){
    string data, chips;
    cout<<"Enter data bits (e.g. 1011): ";cin>>data;
    cout<<"Enter spreading code bits (e.g. 101): ";cin>>chips;
    if(data.find_first_not_of("01")!=string::npos || chips.empty() ||
       chips.find_first_not_of("01")!=string::npos){cout<<"Binary input required\n";return 1;}
    string spread;
    for(char b:data) for(char c:chips) spread += char('0' + ((b-'0')^(c-'0')));
    cout<<"Spread sequence: "<<spread;
    cout<<"\nRecovered data: ";
    for(size_t i=0;i<data.size();++i){
        int ones=0;
        // de-spread: XOR received chips with the same spreading code, then majority vote
        for(size_t j=0;j<chips.size();++j) ones+=((spread[i*chips.size()+j]-'0')^(chips[j]-'0'));
        cout<<(ones*2 >= (int)chips.size() ? '1':'0');
    }
    cout<<'\n';
}
