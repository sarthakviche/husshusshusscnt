#include <iostream>
#include <vector>
using namespace std;
const int INF=1000000000;
int main(){
 int n,m;cout<<"Number of routers: ";cin>>n;cout<<"Number of links: ";cin>>m;
 if(n<=0||m<0)return 1;
 vector<vector<int>>g(n,vector<int>(n,INF));
 cout<<"Enter undirected links u v cost (0-based):\n";
 for(int i=0;i<m;++i){int u,v,w;cin>>u>>v>>w;if(u<0||u>=n||v<0||v>=n||w<0){cout<<"Invalid link\n";return 1;}g[u][v]=g[v][u]=w;}
 int src;cout<<"Source router: ";cin>>src;if(src<0||src>=n)return 1;
 vector<int>d(n,INF),par(n,-1);vector<bool>vis(n,false);d[src]=0;
 for(int k=0;k<n;++k){int u=-1;for(int i=0;i<n;++i)if(!vis[i]&&(u==-1||d[i]<d[u]))u=i;
  if(u==-1||d[u]==INF)break;vis[u]=true;
  for(int v=0;v<n;++v)if(g[u][v]!=INF&&d[v]>d[u]+g[u][v])d[v]=d[u]+g[u][v],par[v]=u;
 }
 cout<<"Shortest paths (OSPF SPF/Dijkstra demonstration):\n";
 for(int v=0;v<n;++v){cout<<src<<" -> "<<v<<": ";if(d[v]==INF){cout<<"unreachable\n";continue;}
  cout<<"cost "<<d[v]<<", path ";vector<int>p;for(int x=v;x!=-1;x=par[x])p.push_back(x);
  for(int i=p.size()-1;i>=0;--i)cout<<p[i]<<(i?" -> ":"");cout<<'\n';
 }
}
