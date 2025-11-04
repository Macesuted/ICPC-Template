struct Johnson{
    vector<vector<pair<int,ll>>> ve;
    void spfa(int x,vector<vector<pair<int,ll>>>& ve,vector<ll>& dis) {
        int n=ve.size()-1;
        dis.resize(n+1);
        vector<bool> vis(n+1);
        vector<int> cnt(n+1);//如果cnt[x]>0则能访问到
        queue<int> qe;
        dis[x]=0;
        qe.push(x);vis[x]=1;cnt[x]=1;
        while(!qe.empty()){
            int t=qe.front();qe.pop();vis[t]=0;
            for(auto [x,y]:ve[t]){
                if(cnt[x]==0||dis[x]>dis[t]+y){
                    dis[x]=dis[t]+y;
                    cnt[x]=cnt[t]+1;
                    if(cnt[x]>n)   assert(0);
                    if(vis[x]==0){vis[x]=1;qe.push(x);}
                }
            }
        }
        return ;
    };
    int num;
    vector<ll> dis;
    void init(vector<vector<pair<int,ll>>> v){
        int n=v.size();
        ve=v;
        dis.resize(n+1);
        ve.resize(n+1);
        for(int i=1;i<n;i++){
            ve[n].push_back({i,0});
        }
        spfa(n,ve,dis);
        ve.resize(n);
        n--;
        num=n;
        for(int i=1;i<=n;i++){
            for(auto& [j,c]:ve[i]){
                c=dis[i]+c-dis[j];
            }
        }
    }
    vector<pair<bool,ll>> query(int s){    //返回s为起点的所有点的距离，不连通为false
        vector<ll> res(num+1,-1);
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> qe;
        qe.push({0,s});
        res[s]=0;
        while(!qe.empty()){
            auto [l,u]=qe.top();qe.pop();
            if(res[u]!=l)   continue;
            for(auto [v,s]:ve[u]){
                if(res[v]==-1||res[v]>s+l)  {
                    res[v]=s+l;
                    qe.push({res[v],v});
                }
            }
        }
        vector<pair<bool,ll>> ans(num+1); 
        for(int i=1;i<=num;i++){
            if(res[i]==-1)  ans[i]={0,0};
            else ans[i]={1,res[i]-dis[s]+dis[i]};
        }
        return ans;
    }
};