struct SuffixArray{
	vector<int> rk,sa,height,num;
	// sa[i]为排名第i的后缀起点, rk[i]为s[i,n-1]的排名, height[i]为排名第i的和排名第i-1的字符串的最长公共前缀
	int n; //注意！！！全都是0~n-1的编码
	void intt(vector<int> s){//m为筒的大小(比如小写字母为26),c为基准如'a'/'0'
		n=s.size(); num=s; rk.resize(n), sa.resize(n);
		vector<int> cnt(n); height.resize(n+1);
		vector<pair<int,int>> res(n);
		for(int i=0;i<n;i++) res[i]={s[i],i};
		sort(res.begin(),res.end());
		for(int i=0;i<n;i++) sa[i]=res[i].second;
		int q=0;
		for(int i=0;i<n;i++){
			if(i!=0&&res[i].first!=res[i-1].first)  q++;
			rk[res[i].second]=q; }
		for(int k=1;k<n;k<<=1){
			vector<int> tmp(n); int p=0;
			for(int i=n-k;i<=n-1;i++)   tmp[p++]=i;
			for(int i=0;i<n;i++)
				if(sa[i]>=k) tmp[p++]=sa[i]-k;
			const int maxn=n;
			cnt.assign(maxn,0);
			for(int i=0;i<n;i++)    ++cnt[rk[tmp[i]]];
			for(int i=1;i<maxn;i++) cnt[i]+=cnt[i-1];
			for(int i=n-1;i>=0;i--)
				sa[--cnt[rk[tmp[i]]]]=tmp[i];
			auto new_rk=[&](int x){
				return make_pair(rk[x],(x+k<=n-1?rk[x+k]:-1)); };
			p=0;
			for(int i=0;i<n;i++)
				if(i==0)    tmp[sa[i]]=p;
				else    tmp[sa[i]]=(new_rk(sa[i-1])==new_rk(sa[i])?p:++p);
			rk=tmp; if(p==n) break; }
		int pre=0;
		for(int i=0;i<n;i++){
			if(rk[i]==0) continue; if(pre) pre--;
			int r=sa[rk[i]-1];
			while(r+pre<n&&i+pre<n&&s[r+pre]==s[i+pre]) pre++;
			height[rk[i]]=pre; } }
	vector<vector<int>> st;
	int maxn=0;
	void build_st(){
		maxn=0; while((1<<maxn)<=n) maxn++; st.resize(n);
		for(int i=0;i<n;i++) st[i].resize(maxn), st[i][0]=height[i];
		for(int i=1;i<maxn;i++) for(int j=0;j<n;j++) if(j+(1<<i)<=n)
			st[j][i]=min(st[j][i-1],st[j+(1<<(i-1))][i-1]); }
	int lcp(int x,int y){//排名为x的后缀和排名为y的后缀的最长公共前缀
		assert(!st.empty());
		if(x>y) swap(x,y);
		if(x==y)    return n-sa[y];
		x++; int q=__lg(y-x+1);
		return min(st[x][q],st[y-(1<<q)+1][q]); }
	int lcp_rk(int x,int y){//排名为x的后缀和排名为y的后缀的最长公共前缀
		if(x>=n||x<0||y>=n||y<0)    return 0;
		if(x>y) swap(x,y);
		if(x==y)    return n-sa[y];
		x++; int q=__lg(y-x+1);
		return min(st[x][q],st[y-(1<<q)+1][q]); }
	int lcp_pz(int x,int y){
		if(x>=n||x<0||y>=n||y<0)    return 0;
		x=rk[x],y=rk[y];
		if(x>y) swap(x,y);
		if(x==y)    return n-sa[y];
		x++; int q=__lg(y-x+1);
		return min(st[x][q],st[y-(1<<q)+1][q]); }
	int get(int x,int len,int mo){
		if(mo==0){
			for(int i=maxn-1;i>=0;i--)
				if(x+(1<<i)-1<n&&st[x][i]>=len)
					x+=(1<<i);
			return x; }
		for(int i=maxn-1;i>=0;i--)
			if(x-(1<<i)+1>=0&&st[x-(1<<i)+1][i]>=len)
				x-=(1<<i);
		return x; }
	pair<int,int> get_le_re(int x,int len){//和排名为x后缀最长公共前缀>=len的(l~r)排名
		return {get(x,len,1),get(x+1,len,0)-1}; } };