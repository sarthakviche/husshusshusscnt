#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main() {
    string data;
    cout << "Enter 16 data bits: ";
    cin >> data;
    if (data.size()!=16 || data.find_first_not_of("01")!=string::npos) {
        cout << "Please enter exactly 16 binary bits.\n"; return 1;
    }
    int r=5, n=16+r;
    vector<int> a(n+1,0);
    int k=0;
    for (int pos=1; pos<=n; ++pos)
        if ((pos & (pos-1))!=0) a[pos]=data[k++]-'0';
    for (int p=1; p<=n; p*=2) {
        int parity=0;
        for (int i=1;i<=n;++i) if ((i&p) && i!=p) parity^=a[i];
        a[p]=parity; // even parity
    }
    cout << "Hamming code (even parity): ";
    for (int i=1;i<=n;++i) cout<<a[i];
    cout << "\nEnter received " << n << "-bit codeword: ";
    string rx; cin>>rx;
    if (rx.size()!=static_cast<size_t>(n) || rx.find_first_not_of("01")!=string::npos) {
        cout<<"Invalid codeword.\n"; return 1;
    }
    for(int i=1;i<=n;++i) a[i]=rx[i-1]-'0';
    int syndrome=0;
    for(int p=1;p<=n;p*=2) {
        int parity=0; for(int i=1;i<=n;++i) if(i&p) parity^=a[i];
        if(parity) syndrome+=p;
    }
    cout<<"Syndrome position: "<<syndrome<<'\n';
    if(syndrome>0 && syndrome<=n) { a[syndrome]^=1; cout<<"Single-bit error corrected.\n"; }
    else cout<<"No single-bit error detected.\n";
    cout<<"Corrected codeword: ";
    for(int i=1;i<=n;++i) cout<<a[i];
    cout<<"\nRecovered data: ";
    for(int i=1;i<=n;++i) if((i&(i-1))!=0) cout<<a[i];
    cout<<'\n';
}
