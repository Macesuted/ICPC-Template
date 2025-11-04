//runs定义(l,r,len)为r-l+1>=2*len且对于任意x+len<=r&&x>=l有s[x]==s[x+len]且len为最小循环节且runs无法再向左右扩展
//runs的数量为O(n),runs的len总和为O(n)
SuffixArray lcp,lcs;
vector<array<int,3>> get_runs(string& s){
	int sz=s.size(); string t=s;
	reverse(t.begin(),t.end());
	lcp.intt(s),lcs.intt(t);
	lcp.build_st(),lcs.build_st();
	vector<array<int,3>> runs;
	for(bool flag:{false,true}){
		vector<int> lyn(sz,sz),st;
		for(int i=0;i<sz;i++){
			while(!st.empty()){
				int t=st.back(),k=lcp.lcp_pz(i,t);
				if(i+k<sz&&((s[i+k]>s[t+k])^flag)) break;
				lyn[t]=i; st.pop_back(); }
			st.push_back(i); }
		for(int i=0;i<sz;i++){
			int j=lyn[i]-1;
			int le=i-lcs.lcp_pz(sz-i,sz-j-1)
			int re=j+lcp.lcp_pz(i,j+1);
			if(re-le+1>=2*(j-i+1))
				runs.push_back({le-1,re-1,j-i+1});//下标从0开始
		} }
	sort(runs.begin(),runs.end());
	runs.erase(unique(runs.begin(),runs.end()),runs.end());
	return runs; }
//本原不同的平方串数量为O(n),以下是O(nlogn)的枚举,因此需要对结果去重
//方法是暴力枚举所有runs,平方串的长度为2*k*len,暴力枚举k然后枚举起点在[x,x+lz-1]中
for(auto [x,y,lz]:runs){
	for(int len=lz;x+2*len-1<=y;len+=lz){
		for(int j=x;j+2*len-1<=y&&j<=x+lz-1;j++){
			/*枚举起点j,平方串即为j~j+2*len-1*/ } } }