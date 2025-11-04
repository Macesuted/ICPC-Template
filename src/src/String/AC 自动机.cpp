const int N;
struct ACM{
    int ch[N][26];int fail[N];int q[N],cnt=0;//q用作结尾标识
    void clear(){cnt=0;fail[0]=0;q[0]=0;fill(ch[0],ch[0]+26,0);}
    ACM(){clear();}
    void insert(string s){
        int sz=s.size();int p=0;
        for(int i=0;i<sz;i++){
            if(ch[p][s[i]-'a']==0){
                ch[p][s[i]-'a']=++cnt;
                q[cnt]=fail[cnt]=0;
                fill(ch[cnt],ch[cnt]+26,0); }
            p=ch[p][s[i]-'a']; }
        q[p]++;//按需修改
        leaf.insert(p); }
    void build(){
        queue<int> qe;
        for(int i=0;i<26;i++)
            if(ch[0][i]) qe.push(ch[0][i]);
        while(!qe.empty()){
            int u=qe.front();qe.pop();
            for(int i=0;i<26;i++){
                int v=ch[u][i];
                if(v) fail[v]=ch[fail[u]][i],qe.push(v);
                else ch[u][i]=ch[fail[u]][i]; } } } };
