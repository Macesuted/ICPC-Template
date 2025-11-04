struct Zbox{
    vector<int> box;
    string s;int t;
    void intt(string _s,int _t){//t=0表示正向Zbox,t=1表示反向Zbox
        s=_s;t=_t;
        int sz=_s.size();
        box.resize(sz);
        if(t==1)    reverse(_s.begin(),_s.end());
        box[0]=sz;
        for(int i=1,l=-1,r=-1;i<sz;i++){
            box[i]=0;
            if(i<=r)    box[i]=min(box[i-l],r-i+1);
            if(box[i]+i-1<r)    continue;
            else{
                while(box[i]+i<sz&&_s[box[i]+i]==_s[box[i]]) box[i]++;
                l=i,r=box[i]+i-1;
            }
        }
        if(t==1)    reverse(box.begin(),box.end());
    }
    void intt_lct_pre(string _s,Zbox x){
        assert(x.t==0);
        s=_s;
        int s1=s.size(),s2=x.s.size();
        box.resize(s1);
        for(int i=0,l=-1,r=-1;i<s1;i++){
            box[i]=0;
            if(i<=r)    box[i]=min(x.box[i-l],r-i+1);
            if(box[i]+i-1<r)    continue;
            else{
                while(box[i]<s2&&i+box[i]<s1
			&&s[i+box[i]]==x.s[box[i]]) box[i]++;
                l=i,r=box[i]+i-1;
            }
        }
    }
    void intt_lct_sub(string _s,Zbox x){
        assert(x.t==1);
        s=_s;
        int s1=s.size(),s2=x.s.size();
        box.resize(s1);
        for(int i=s1-1,l=s1,r=s1;i>=0;i--){
            box[i]=0;
            if(i>=r)    box[i]=min(x.box[s2-l+i-1],i-r+1);
            if(i-box[i]+1>r)    continue;
            else{
                while(box[i]<s2&&i-box[i]>=0
			&&s[i-box[i]]==x.s[s2-box[i]-1])  box[i]++;
            }
            l=i,r=i-box[i]+1;
        }
    }
};
struct KMP{//注意这里所有的nxt都是jump的位置，要返回第i位的匹配长度是nxt[i]+1
    string s;
    vector<int> nxt;
    void intt(string _s){
        s=_s;
        int sz=s.size();
        nxt.assign(sz,0);
        nxt[0]=-1;
        for(int i=1,j=-1;i<sz;i++){
            while(j!=-1&&s[i]!=s[j+1])  j=nxt[j];
            if(s[i]==s[j+1])   j++;
            nxt[i]=j;       
        }
    }
    vector<int> query(string w){//返回w关于s的nxt函数
        int sz=s.size(),wz=w.size();
        vector<int> f(wz);
        for(int i=0,j=-1;i<wz;i++){
            while(j==sz-1
		||(j!=-1&&w[i]!=s[j+1]))  j=nxt[j];
            if(w[i]==s[j+1])    j++;
            f[i]=j;
        }
        return f;
    }
};