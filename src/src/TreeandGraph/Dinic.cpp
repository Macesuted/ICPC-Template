//如果费用是ll级别需修改INT_MAX为INT64_MAX
//还是define int long long 使用为好
class DinicWithCost {
   private:
	struct Edge { int to, cap, cost, rev; };
	vector<vector<Edge>> graph;
	vector<vector<Edge>::iterator> cur;
	vector<int> dist; vector<bool> vis; queue<int> que;
	int n, S, T;
	bool bfs(void) {
		for (int i = 1; i <= n; i++) dist[i] = INT_MAX, vis[i] = false, cur[i] = graph[i].begin();
		que.push(S), dist[S] = 0;
		while (!que.empty()) {
			int p = que.front();
			que.pop(), vis[p] = false;
			for (auto i : graph[p])
				if (i.cap && dist[i.to] > dist[p] + i.cost) {
					dist[i.to] = dist[p] + i.cost;
					if (!vis[i.to]) vis[i.to] = true, que.push(i.to); } }
		return dist[T] != INT_MAX; }
	int dfs(int p, int rest) {
		if (p == T) return rest;
		vis[p] = true; int use = 0, c;
		for (auto i = cur[p]; i != graph[p].end() && rest; i++) {
			cur[p] = i;
			if (!i->cap || dist[i->to] != dist[p] + i->cost || vis[i->to]) continue;
			if (!(c = dfs(i->to, min(rest, i->cap)))) dist[i->to] = -1;
			i->cap -= c, graph[i->to][i->rev].cap += c, use += c, rest -= c; }
		vis[p] = false; return use; }
   public:
	void resize(int _n) { return graph.resize((n = _n) + 1), cur.resize(n + 1), dist.resize(n + 1), vis.resize(n + 1); }
	void addEdge(int from, int to, int cap, int cost) {
		return graph[from].push_back(Edge{to, cap, cost, (int)graph[to].size()}),
			   graph[to].push_back(Edge{from, 0, -cost, (int)graph[from].size() - 1}); }
	pair<int, int> maxFlow(int _S, int _T) {
		S = _S, T = _T;
		int flow = 0, cost = 0;
		while (bfs()) {
			int c = dfs(S, INT_MAX);
			flow += c, cost += dist[T] * c; }
		return {flow, cost}; } };
const int inf = 1e18;
class DinicWithCost_DAG {
private:
	struct Edge { int to, cap, cost, rev; ;
	vector<vector<Edge>> graph;
	vector<int> dist, h, du; vector<bool> vis;
	vector<pair<int,int>> jump; queue<int> que;
	int n, S, T;
	bool dij(int& flow,int& cost) {
		struct node{
			int u,len,fa,pz;
			bool operator<(const node a)const {
				return len>a.len; } };
		priority_queue<node> qe;
		for(int i=1;i<=n;i++)   {vis[i]=0;dist[i]=0;jump[i].first=0,jump[i].second=0;}
		qe.push({S,0,0,0});
		while(!qe.empty()){
			auto [w,len,fa,pz]=qe.top();qe.pop();
			if(vis[w])  continue;
			vis[w]=1,dist[w]=len,jump[w]={fa,pz};
			int sz=graph[w].size();
			for(int i=0;i<sz;i++){
				auto [v,cap,cost,_]=graph[w][i];
				if(cap==0||vis[v])  continue;
				qe.push({v,len+cost+h[w]-h[v],w,i}); } }
		if(!vis[T]) return false;
		int t=T;int cp=-1;
		while(t!=S){
			auto [fa,pz]=jump[t];
			if(cp==-1||cp>graph[fa][pz].cap) cp=graph[fa][pz].cap;
			t=fa; }
		t=T;
		while(t!=S){
			auto [fa,pz]=jump[t];
			graph[fa][pz].cap-=cp;
			graph[t][graph[fa][pz].rev].cap+=cp;
			t=fa; }
		flow+=cp,cost+=cp*(dist[T]-h[S]+h[T]);
		const int maxn=1e18;
		for(int i=1;i<=n;i++)   {h[i]+=dist[i];h[i]=min(h[i],maxn);}
		return true; }
	void DAG(int x){
		vector<int> stk;
		for(int i=1;i<=n;i++)   h[i]=0;
		for(int i=1;i<=n;i++)if(du[i]==0)stk.push_back(i);
		while(!stk.empty()){
			int t=stk.back();stk.pop_back();
			for(auto [to,cap,cost,_]:graph[t])if(cap!=0)  {
				du[to]--;
				h[to]=min(h[to],h[t]+cost);
				if(du[to]==0)   stk.push_back(to); } } }
public:
	void resize(int _n) { return graph.resize((n = _n) + 1), dist.resize(n + 1), vis.resize(n + 1),jump.resize(n+1),du.resize(n+1),h.resize(n+1); }
	void addEdge(int from, int to, int cap, int cost) {
		du[to]++;
		return graph[from].push_back(Edge{to, cap, cost, (int)graph[to].size()}),
		graph[to].push_back(Edge{from, 0, -cost, (int)graph[from].size() - 1}); }
	pair<int, int> maxFlow(int _S, int _T) {
		S = _S, T = _T;
		int flow = 0, cost = 0;
		DAG(S); while (dij(flow,cost)) ;
		return {flow,cost}; } };