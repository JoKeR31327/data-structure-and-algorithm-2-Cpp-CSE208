#include<bits/stdc++.h>
using namespace std;

class road{
    public:
    int from,price,cost;
    vector<int>to;
};
bool operator>(const road& r1,const road& r2) {
    return r1.cost > r2.cost;
}

int path(int n,vector<road>towns){
     vector<int> dist(n);
    dist[0]=0;
    
    priority_queue<road, vector<road>, greater<road>> list;
    towns[0].cost=0;
    list.push(towns[0]);
    while(!list.empty()){
        road current= list.top();
		int currentcity = current.from;
        int currentcost = current.cost;
		list.pop();
        if (currentcity == n-1) {
            return currentcost;
        }
		if (currentcost < dist[currentcity]) {
            continue;
        }
		for(auto& nextcity: current.to){
            int newcost = currentcost + towns[nextcity].price;
                if (newcost < dist[nextcity]) {
                    dist[nextcity] = newcost;
                    towns[nextcity].cost=newcost;
                    list.push(towns[nextcity]);
                }
		}
		
	
	}
		return dist[n-1];
}



int main(){
    int n,m;
    cin>>n>>m;
    vector<road>towns(n);
    vector<int>prices;
    for(int i=0;i<n;i++){
        int price;
        cin>>price;
         towns[i].price = price;
    }

    for(int i=0;i<m;i++){
        int s,t;
        cin>>s>>t;
        towns[s-1].from=s-1;
        towns[s-1].to.push_back(t-1);
        towns[t-1].from=t-1;
        towns[t-1].to.push_back(s-1);
    }
    int a=path(n,towns);
    if(a==-1){
        cout<<"impossible"<<endl;
    }
    else{
    cout<<a<<endl;
    }
    return 0;

}