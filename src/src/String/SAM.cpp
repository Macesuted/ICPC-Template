struct SAM{
	vector<vector<int>> ch;
	vector<int> link,len,cnt;
	int mo;//有几个字符
	int tot,pre;
	SAM(int a=0,int b=0){
		mo=b,tot=1,pre=1;ch.resize(2*a+2);ch[0].resize(mo);
		//防止有些时候不匹配了但是还在jump导致的RE
		ch[1].resize(mo);
		link.resize(2*a+2),len.resize(2*a+2),cnt.resize(2*a+2); }
	void insert(int c){
		int nxt=++tot;
		ch[tot].resize(mo);
		cnt[nxt]=1;
		len[nxt]=len[pre]+1;
		int p=pre;
		while(p&&!ch[p][c])ch[p][c]=nxt,p=link[p];
		if(p==0)  link[nxt]=1;
		else{
			int q=ch[p][c];
			if(len[q]==len[p]+1)  link[nxt]=q;
			else{
				int ad=++tot;
				ch[tot].resize(mo);
				len[ad]=len[p]+1;
				link[ad]=link[q];
				link[q]=link[nxt]=ad;
				while(p&&ch[p][c]==q)ch[p][c]=ad,p=link[p];
				for(int i=0;i<mo;i++) ch[ad][i]=ch[q][i]; } }
		pre=nxt; }};