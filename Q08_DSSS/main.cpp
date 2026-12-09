#include <iostream>
#include <string>
using namespace std;
int main(){
    string data, chips;
    cout<<"Enter data bits (e.g. 1011): ";cin>>data;
    cout<<"Enter spreading code bits (e.g. 101): ";cin>>chips;
    if(data.find_first_not_of("01")!=string::npos || chips.empty() ||
       chips.find_first_not_of("01")!=string::npos){cout<<"Binary input required\n";return 1;}
    cout<<"Spread sequence: ";
    for(char b:data) for(char c:chips) cout<<((b-'0')^(c-'0'));
    cout<<"\nRecovered data: ";
    for(size_t i=0;i<data.size();++i){
        int ones=0;
        for(char c:chips) ones+=((data[i]-'0')^(c-'0'));
        cout<<(ones*2 >= (int)chips.size() ? '1':'0');
    }
    cout<<'\n';
}
