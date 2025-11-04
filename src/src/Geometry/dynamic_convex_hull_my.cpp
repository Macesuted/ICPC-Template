// 点的定义见前文。
template <class T>
struct dynamic_convex {
    set<vec<T>> st;T area2;double len;
    dynamic_convex(){area2=0;len=0;}
    T calcA2(set<vec<T>>::iterator it){
        auto u=(it==st.begin()?st.end():prev(it));
        auto v=next(it);
        T res=0;
        if(u!=st.end())  res+=(*it)*(*u);
        if(v!=st.end())  res+=(*v)*(*it);
        if(u!=st.end()&&v!=st.end())  res-=(*v)*(*u);
        return res; }
    double calcL(set<vec<T>>::iterator it){
        auto u=(it==st.begin()?st.end():prev(it));
        auto v=next(it);
        double res=0;
        if(u!=st.end())  res+=((*it)-(*u)).len();
        if(v!=st.end())  res+=((*v)-(*it)).len();
        if(u!=st.end()&&v!=st.end())res-=((*v)-(*u)).len();
        return res; }
    void erase(set<vec<T>>::iterator it) {
        area2-=calcA2(it); len-=calcL(it);st.erase(it); }
    void ins(vec<T> p){
        auto it=st.insert(p).first;
        area2+=calcA2(it);len+=calcL(it);}
    void insert(vec<T> p){
        if(!st.size())  {st.insert(p);return ;}
        auto it=st.lower_bound(p);
        if(it!=st.end()&&it->x==p.x)  return ;
        auto turn=[&](vec<T> l,vec<T> mid,vec<T> r)->bool {
            return ((r-mid)^(mid-l))>0; };
        if(it!=st.end()&&it!=st.begin() &&!turn(*prev(it),p,*it)) return ;
        while(it!=st.begin()){
            auto o=prev(it);
            if(o==st.begin()||turn(*prev(o),*o,p)) break;
            else erase(o); }
        while(it!=st.end()){
            auto o=next(it);
            if(o==st.end()||turn(p,*it,*o)) break;
            else erase(it),it=o;
            ins(p); }
    void print(){ for(auto i:st)  i.print(); cerr<<'\n'; } };