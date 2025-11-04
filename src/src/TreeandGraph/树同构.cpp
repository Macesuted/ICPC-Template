const ull mask=998244353;
ull shift(ull x) {
    x ^= mask;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    x ^= mask;
    return x;
}
//无根树哈希
auto get_hash=[&](int x)->ull {//传入随便一个节点，找重心为根，多个的话就把哈希加起来
    ull ans=0;
    vector<int> rt;int mxr=-1;
    auto get_rt=[&](auto self,int u,int v)->int {
        int mx=0;
        int sum=1;
        for(auto i:tr[u]){
            if(i==v)    continue;
            int sq=self(self,i,u);
            mx=max(mx,sq);
            sum+=sq;
        }
        mx=max(mx,fl-sum);
        if(mxr==-1||mxr>mx)    {rt.clear();mxr=mx;}
        if(mxr==mx)  rt.push_back(u);
        return sum;
    };
    get_rt(get_rt,x,x);
    auto get_hash_pot=[&](auto self,int u,int v)->ull {//有根树哈希
        ull ans=0;
        for(auto i:tr[u]){
            if(i==v)    continue;
            ans = ans + shift(self(self,i,u));
        }
        return ans;
    };
    for(auto i:rt){
        ull p1=get_hash_pot(get_hash_pot,i,i);
        ans += p1;
    }
    return ans;
};