struct exSAM{
	vector<vector<int>> ch;
	vector<int> link,len;
	vector<int> cnt;
	int mo;//有几个字符
	int tot;
	int pre;
	exSAM(int a=0,int b=0){
		mo=b,tot=1,pre=1,ch.resize(2*a+2),ch[1].resize(mo);
		link.resize(2*a+2),len.resize(2*a+2),cnt.resize(2*a+2);}
	void insert(string s){ pre=1; for(auto i:s) insert(i-'a'); }
	void insert(int c){
		if(ch[pre][c]){
			int p=pre,q=ch[p][c];
			if(len[p]+1==len[q])    {pre=q;return ;}
			else{
				int ad=++tot;
				ch[tot].resize(mo),len[ad]=len[p]+1;
				link[ad]=link[q],link[q]=ad;
				while(p&&ch[p][c]==q)ch[p][c]=ad, p=link[p];
				for(int i=0;i<mo;i++) ch[ad][i]=ch[q][i];
				pre=ad;return ; }
		}else{
			int nxt=++tot;
			ch[tot].resize(mo);
			cnt[nxt]=1,len[nxt]=len[pre]+1;
			int p=pre;
			while(p&&!ch[p][c])ch[p][c]=nxt,p=link[p];
			if(p==0)  link[nxt]=1;
			else{
				int q=ch[p][c];
				if(len[q]==len[p]+1)  link[nxt]=q;
				else{
					int ad=++tot;
					ch[tot].resize(mo),len[ad]=len[p]+1;
					link[ad]=link[q],link[q]=link[nxt]=ad;
					while(p&&ch[p][c]==q)ch[p][c]=ad,p=link[p];
					for(int i=0;i<mo;i++)   ch[ad][i]=ch[q][i]; } }
			pre=nxt; } } };