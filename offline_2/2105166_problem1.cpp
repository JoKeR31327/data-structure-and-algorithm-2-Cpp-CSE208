#include<bits/stdc++.h>
using namespace std;

class road{
    public:
    int from,price,cost,gasleft;
    vector<pair<int,int>>to;
};
bool operator>(const road& r1,const road& r2) {
    return r1.cost > r2.cost;
}

int path(int n,vector<road>towns,int fuel,int source,int dest){
     vector<vector<int>> dist(n, vector<int>(fuel + 1, INT_MAX));
    dist[source][0]=0;
    
    priority_queue<road, vector<road>, greater<road>> list;
    towns[source].cost=0;
    list.push(towns[source]);
    while(!list.empty()){
        road current= list.top();

		int currentcity = current.from;
        int gas = current.gasleft;
        int currentcost = current.cost;
		list.pop();
        if (currentcity == dest) {
            return currentcost;
        }
		if (currentcost > dist[currentcity][gas]) {
            continue;
        }
		for(auto& next: current.to){
             int nextcity= next.first;
            int nextdist= next.second;
		 for (int i = 0; i <= fuel - gas; ++i) {
                int newgas = gas + i;
                int newcost = currentcost + i * current.price;

                if (newgas >= nextdist && newcost < dist[nextcity][newgas - nextdist]) {
                    dist[nextcity][newgas - nextdist] = newcost;
                    towns[nextcity].gasleft=newgas-nextdist;
                    towns[nextcity].cost=newcost;
                    list.push(towns[nextcity]);
                }
            }
		}
		
	
	}
		return -1;
}



int main(){
    int n,m,fuel;
    cin>>n>>m>>fuel;
    vector<road>towns(n);
    vector<int>prices;
    for(int i=0;i<n;i++){
        int price;
        cin>>price;
         towns[i].price = price;
    }

    for(int i=0;i<m;i++){
        int s,t,d;
        cin>>s>>t>>d;
        towns[s-1].from=s-1;
        towns[s-1].to.push_back(make_pair(t-1,d));
        towns[t-1].from=t-1;
        towns[t-1].to.push_back(make_pair(s-1,d));
    }
    
    int source, dest;
    cin>>source>>dest;
    source--;
    dest--;
    int a=path(n,towns,fuel,source,dest);
    if(a==-1){
        cout<<"impossible"<<endl;
    }
    else{
    cout<<a<<endl;
    }
    return 0;

}