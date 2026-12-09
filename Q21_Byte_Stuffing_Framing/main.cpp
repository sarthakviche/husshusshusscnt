#include <iostream>
#include <string>
using namespace std;
int main(){
 const char FLAG='F', ESC='E';
 string data;cout<<"Enter payload (F=flag, E=escape): ";getline(cin,data);
 string framed;framed+=FLAG;
 for(char c:data){if(c==FLAG||c==ESC)framed+=ESC;framed+=c;}
 framed+=FLAG;
 cout<<"Stuffed frame: "<<framed<<'\n';
 string decoded;
 for(size_t i=1;i+1<framed.size();++i){
  if(framed[i]==ESC && i+1<framed.size()-1)++i;
  decoded+=framed[i];
 }
 cout<<"Destuffed payload: "<<decoded<<'\n';
}
