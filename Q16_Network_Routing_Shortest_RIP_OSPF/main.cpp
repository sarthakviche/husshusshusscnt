#include <iostream>
#include <vector>
#include <limits>
#include <queue>
#include <tuple>
using namespace std;
const int INF=1e9;
void dijkstra(const vector<vector<int>>&g,int src){
 int n=g.size();vector<int>d(n,INF),parent(n,-1);vector<bool>used(n,false);d[src]=0;
 for(int k=0;k<n;++k){int u=-1;for(int i=0;i<n;++i)if(!used[i]&&(u==-1||d[i]<d[u]))u=i;
  if(u==-1||d[u]==INF)break;used[u]=true;
  for(int v=0;v<n;++v)if(g[u][v]<INF&&d[v]>d[u]+g[u][v])d[v]=d[u]+g[u][v],parent[v]=u;
 }
 cout<<"Dijkstra/OSPF shortest paths from "<<src<<":\n";
 for(int i=0;i<n;++i){cout<<"to "<<i<<": ";if(d[i]==INF)cout<<"unreachable\n";else{cout<<"cost="<<d[i]<<", path ";vector<int>p;for(int x=i;x!=-1;x=parent[x])p.push_back(x);for(int j=p.size()-1;j>=0;--j)cout<<p[j]<<(j?" -> ":"");cout<<'\n';}}
}
void bellmanFord(int n,const vector<tuple<int,int,int>>&edges,int src){
 vector<int>d(n,INF);d[src]=0;
 for(int i=1;i<n;++i){bool changed=false;for(auto&e:edges){int u=get<0>(e),v=get<1>(e),w=get<2>(e);if(d[u]!=INF&&d[v]>d[u]+w)d[v]=d[u]+w,changed=true;}if(!changed)break;}
 for(auto&e:edges){int u=get<0>(e),v=get<1>(e),w=get<2>(e);if(d[u]!=INF&&d[v]>d[u]+w){cout<<"Negative-weight cycle detected.\n";return;}}
 cout<<"Bellman-Ford/RIP distances from "<<src<<":\n";for(int i=0;i<n;++i)cout<<"to "<<i<<": "<<(d[i]==INF?-1:d[i])<<'\n';
}
int main(){
 int n,m;cout<<"Number of routers/nodes: ";cin>>n;cout<<"Number of links: ";cin>>m;
 if(n<=0||m<0)return 1;
 vector<vector<int>>g(n,vector<int>(n,INF));vector<tuple<int,int,int>>edges;
 cout<<"Enter each link: u v cost (0-based node IDs):\n";
 for(int i=0;i<m;++i){int u,v,w;cin>>u>>v>>w;if(u<0||u>=n||v<0||v>=n||w<0){cout<<"Invalid link\n";return 1;}g[u][v]=g[v][u]=w;edges.emplace_back(u,v,w);edges.emplace_back(v,u,w);}
 int src;cout<<"Source router: ";cin>>src;if(src<0||src>=n)return 1;
 dijkstra(g,src);bellmanFord(n,edges,src);
 cout<<"OSPF uses link-state information and Dijkstra; RIP is distance-vector and is commonly explained using Bellman-Ford.\n";
}
