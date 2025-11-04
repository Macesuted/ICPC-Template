const ll inf=1e18;
const double eps=1e-9;
struct line{
    double k,b;int num;
    line(double x=0,double y=0,int z=0):k(x),b(y),num(z){}
    double get(ll x){if(fabs(k)==inf)   return b;return k*x+b;}
};
bool cmp(line a,line b,ll x){
    double y1=a.get(x),y2=b.get(x);
    return (fabs(y1-y2)>eps)?(y1>y2):(a.num<b.num);
}
struct line{
    ll k,b;
    line(ll x=0,ll y=0):k(x),b(y){}
    ll get(ll x){return k*x+b;}
};
bool cmp(line a,line b,ll x){
    ll y1=a.get(x),y2=b.get(x);
    return y1<y2;//查询最小值
}
struct lc{
    #define ls(x)   tr[x].l
    #define rs(x)   tr[x].r
    int xl,xr;
    struct node{
        int l,r;line ln;
        bool isempty=true;
    }tr[10000010];int tot;
    void clear(int x){
        ls(x)=rs(x)=0;tr[x].isempty=true;
    }
    void intt(int l,int r){//初始化需要运算的[l,r]区间
        xl=l,xr=r;
        tot=0;
    }
    void modify(int p,int l,int r,int L,int R,line res){
        int mid=(l+r)>>1;
        if(L<=l&&r<=R){
            if(tr[p].isempty){
                tr[p].isempty=false;
                tr[p].ln=res;
                return ;
            }
            if(l==r){
                if(cmp(res,tr[p].ln,l)) tr[p].ln=res;
                return ;
            }
            else if(cmp(res,tr[p].ln,mid))  swap(tr[p].ln,res);
            if(cmp(res,tr[p].ln,l)) {if(!ls(p)) {ls(p)=++tot;clear(tot);}modify(ls(p),l,mid,L,R,res);}
            else if(cmp(res,tr[p].ln,r))    {if(!rs(p)) {rs(p)=++tot;clear(tot);}modify(rs(p),mid+1,r,L,R,res);}
            return ;
        }
        if(mid>=L)  {if(!ls(p))  {ls(p)=++tot;clear(tot);}modify(ls(p),l,mid,L,R,res);}
        if(mid<R)   {if(!rs(p)) {rs(p)=++tot;clear(tot);}modify(rs(p),mid+1,r,L,R,res);}
    }
    void modify(int p,int l,int r,line res){
        modify(p,xl,xr,l,r,res);
    }
    pair<line,bool> query(int p,int l,int r,int pz){
        pair<line,bool> res=(p==0||tr[p].isempty)?make_pair(line(),false):make_pair(tr[p].ln,true);
        pair<line,bool> sres=make_pair(line(),false);
        if(l==r)    return res;
        int mid=(l+r)>>1;
        if(pz<=mid) sres=query(ls(p),l,mid,pz);
        else sres=query(rs(p),mid+1,r,pz);
        if(!res.second) return sres;
        if(!sres.second) return res;
        return cmp(res.first,sres.first,pz)?res:sres;
    }
    pair<line,bool> query(int p,int pz){//返回bool为false说明没有线在这个区间
        return query(p,xl,xr,pz);
    }
    int getrt(){//先getrt一个根！！！！！
        clear(++tot);
        return tot;
    }
};
李超线段树合并
int merge(int u,int v,int l,int r){
    if(!u||!v)  return u+v;
    if(l==r)    return cmp(seg[u].nm,seg[v].nm,l)?u:v;
    int mid=(l+r)>>1;
    seg[u].l=merge(seg[u].l,seg[v].l,l,mid);//先合并左右端点再更新根节点(复杂度不一样)
    seg[u].r=merge(seg[u].r,seg[v].r,mid+1,r);
    upd(u,l,r,l,r,seg[v].nm);
    return u;
}
