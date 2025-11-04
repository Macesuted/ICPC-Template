//返回的vector<vector<int>> 为每个scc值有什么点，scc从0开始
vector<vector<int>> get_scc(const vector<vector<int>>& ve){
	int n=ve.size()-1;
	vector<bool> done(n+1);vector<int> pos(n+1,-1),stack;
	vector<vector<int>> res;
	function<int(int)> dfs=[&](int u){
		int low=pos[u]=stack.size();
		stack.push_back(u);
		for(auto i:ve[u]) if(!done[i])
			low=min(low,~pos[i]?pos[i]:dfs(i));
		if(low==pos[u]){
			res.emplace_back(stack.begin()+low,stack.end());
			for(auto i:res.back())  done[i]=1;
			stack.resize(low); }
		return low; };
	for(int i=1;i<=n;i++)  if(!done[i]) dfs(i);   
	reverse(res.begin(),res.end());
	return res; }
vector<bool> get_cut_point(const vector<vector<int>>& ve){
	int n=ve.size()-1;
	vector<bool> done(n+1);vector<int> pos(n+1,-1);
	vector<int> low(n+1,-1);vector<bool> pot(n+1);
	int cnt=0;
	function<int(int,int)> dfs=[&](int u,int rt){
		low[u]=pos[u]=++cnt;
		int son=0;
		done[u]=true;
		bool flag=false;
		for(auto i:ve[u]){
			if(done[i]) low[u]=min(low[u],pos[i]);
			else{
				son++;
				low[u]=min(low[u],dfs(i,rt));
				if(low[i]==pos[u])  flag=true; } }
		if(((rt==u)&&son>=2)||(rt!=u&&flag))    pot[u]=1;
		return low[u]; };
	for(int i=1;i<=n;i++)   if(!done[i])    dfs(i,i);
	return pot; } //是割点为true
vector<vector<int>> get_scc_undirect_crt(vector<vector<int>> ve){//圆方树，1~n为原来的点,n+1~n+scc为scc点
	int n=ve.size()-1;
	vector<bool> done(n+1);vector<int> pos(n+1,-1),stack;
	vector<vector<int>> res;
	int rt=0;
	function<int(int)> dfs=[&](int u){
		done[u]=1;
		int low=pos[u]=stack.size();
		stack.push_back(u);
		int son=0;
		for(auto i:ve[u])
			if(!done[i]){
				son++;
				int num=dfs(i);
				low=min(low,num);
				if(num==pos[u]){
					vector<int> pot;
					while(stack.back()!=i) pot.push_back(stack.back()), stack.pop_back();
					pot.push_back(i);stack.pop_back();
					pot.push_back(u);res.push_back(pot); }
			} else low=min(low,pos[i]);
		if(u==rt&&son==0)   res.push_back(vector<int>(1,u));
		return low; };
	for(int i=1;i<=n;i++)  {if(!done[i]) {rt=i;dfs(i);}}  
	int sz=res.size();
	vector<vector<int>> tr(n+sz+1);
	for(int i=0;i<sz;i++)for(auto j:res[i]){
		// cerr<<i<<' '<<j<<'\n';
		tr[j].push_back(i+n+1); tr[i+n+1].push_back(j); }
	return tr; }
//分组方法
vector<vector<int>> re=get_scc_undirect_crt(ve);
auto dfs=[&](auto self,int u,int v,int dp)->void {
	fa[u]=v;
	for(auto i:re[u])if(i!=v)self(self,i,u,dp+1); };
dfs(dfs,1,0,0);
vector<int> edge_scc(m+1);
for(int i=1;i<=n;i++)for(auto [j,edge_num]:ve[i]){
	if(i<j) continue;
	if(fa[i]==fa[j])    edge_scc[edge_num]=fa[i]; 
	else if(fa[fa[i]]==j)  edge_scc[edge_num]=fa[i]; 
	else edge_scc[edge_num]=fa[j]; }