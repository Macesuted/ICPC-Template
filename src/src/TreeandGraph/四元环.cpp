ll find_four_circle(vector<vector<int>> mp) {
	int sz=mp.size();
	vector<vector<int>> re(sz);
	for(int i=0;i<sz;i++)for(auto j:mp[i]){
		int s1=mp[i].size(),s2=mp[j].size();
		if(s1>s2||(s1==s2&&i>j))re[j].push_back(i); }
	vector<vector<int>> cnt(2,vector<int>(sz));
	ll ans[2]={0,0};
	for(int i=1;i<sz;i++){
		for(auto j:mp[i]){
			int s1=mp[i].size(),s2=mp[j].size();
			if(s1>s2||(s1==s2&&i>j))for(auto k:re[j]){
				if(i==k)    continue;    
				ans[0]=(ans[0]+cnt[1][k])%mod;
				ans[1]=(ans[1]+cnt[0][k])%mod;
				cnt[0][k]++; } }
		for(auto j:re[i])for(auto k:re[j]){
			ans[0]=(ans[0]+cnt[1][k])%mod;
			ans[0]=(ans[0]+cnt[0][k])%mod;
			cnt[1][k]++; }
		for(auto j:mp[i])for(auto k:re[j])if(i!=k)cnt[0][k]=0;
		for(auto j:re[i])for(auto k:re[j])cnt[1][k]=0; }
	return (ans[0]+ans[1]*inv_2)%mod; }