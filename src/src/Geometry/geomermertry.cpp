bool on_line(vec a,vec b,vec c){//c在线段a,b上
	if(((c-a)*(c-b))<=0&&((c-a)^(c-b))==0)  return true;
	return false;
}
bool on_ray(vec a,vec v,vec c){//c在射线a,v上
	if(((c-a)^v)==0&&((c-a)*v)>=0)    return true;
	return false;
}
bool check_1(vec a,vec b,vec c,vec d){//线段a,b和线段c,d有交点为1
	if(on_line(a,b,c)||(a,b,d)
		||on_line(c,d,a)||on_line(c,d,b))  
		return true;
	return sgn((c-b)^(a-b))*sgn((d-b)^(a-b))<0
		&& sgn((a-d)^(c-d))*sgn((b-d)^(c-d))<0;
}
bool check_2(vec a,vec v,vec c,vec d){//射线a,v和线段c,d有交点为1
	if(on_ray(a,v,c)||on_ray(a,v,d))    return true;
	return sgn(v^(c-a))*sgn(v^(d-a))<0 
		&& sgn((a-d)^(c-d))!=sgn(v^(c-d));
}
bool check_3(vec a,vec v1,vec b,vec v2){//射线a和射线b有交点为1
	if(a==b)    return true;
	if((v1^v2)==0)  return false;
	return
	 ((((b-a)^v1)<=0 && ((v1^v2)<0))
		||(((b-a)^v1)>=0 &&((v1^v2)>0)))
	&& ((((a-b)^v2)<=0&&((v2^v1)<0))
		||(((a-b)^v2)>=0&&((v2^v1)>0)));
}
bool check_in_poly(vec x,vector<vec>& pot){//可以判点在非凸包中
	int sz=pot.size();
	int ans=0;
	for(int i=0;i<sz;i++){
		int nxt=(i==sz-1?0:i+1);
		if(on_line(pot[i],pot[nxt],x))    
			return true;
		if(((pot[i]-pot[nxt])^vec(1,0))==0)    
			continue;
		if(on_ray(x,vec(1,0),pot[i]))    
			ans+=(pot[i].y>pot[nxt].y);
		else if(on_ray(x,vec(1,0),pot[nxt]))    
			ans+=(pot[nxt].y>pot[i].y);
		else if(check_2(x,vec(1,0),pot[i],pot[nxt]))    
			ans++;            
	}
	return ans&1;
}
double pot_to_seg_dis(vec<ll> pot,vec<ll> a,vec<ll> b){//点到线的距离
	if(a==b)    return (pot-a).len();
	if((pot-a)*(b-a)>=0&&(pot-b)*(a-b)>=0)  
		return fabs((pot-a)^(b-a))/(b-a).len();
	else 
		return min((pot-a).len(),(pot-b).len());
}
bool pot_in_convex(vec<ll> a,vector<vec<ll>>& convex){//判断点是否在凸包(逆时针)内,在边界上也算在,输入需要满足(最后一个点和第一个点是一个点)//判断点在在凸包里为1(O(log(n))
	int o=0,lo=1,ro=(int)convex.size()-2;
	if(a==convex[o])    return true;
	if(!(((a-convex[o])^(convex[lo]-convex[o]))<=0
		&&((a-convex[o])^(convex[ro]-convex[o]))>=0)) 
			return false;   
	while(lo+1<ro){
		int mid=(lo+ro)>>1;
		if(((convex[mid]-convex[o])^(a-convex[o]))<0)   
			ro=mid;
		else 
			lo=mid;
	}
	if(((convex[lo]-convex[ro])^(convex[o]-convex[lo]))==0)  
		return ((a-convex[o])*(convex[lo]-convex[o]))>=0
			&&((a-convex[lo])*(convex[o]-convex[lo]))>=0;
	return ((convex[ro]-convex[lo])^(a-convex[lo]))>=0;
}
bool pot_in_convex1(vec<ll> a,vector<vec<ll>> convex){//判断点在在凸包里为1(O(n))
	int sz=convex.size();
	for(int i=0;i<sz-1;i++){
		if(((a-convex[i])^(convex[i+1]-convex[i]))>0)   
			return false;
	}
	return true;
}
double pot_to_convex_dis(vec<ll> a,vector<vec<ll>> convex){//判断点到凸包(逆时针)的距离
	if(pot_in_convex(a,convex))   return 0.0;
	int sz=convex.size();
	double ans=-1;
	for(int i=0;i<sz-1;i++){
		double len=pot_to_seg_dis(a,convex[i],convex[i+1]);
		if(ans==-1||ans>len)    ans=len;
	}
	return ans;
}
double convex_to_convex_dis(vector<vec<ll>> a,vector<vec<ll>> b){//输入需要满足(最后一个点和第一个点是一个点)且是逆时针
	for(auto& [x,y]:b)  x=-x,y=-y;
	vector<vec<ll>> miko=mincowsky_sum(a,b);
	return pot_to_convex_dis({0,0},miko);
} 
pair<int,int> get_pot_convex_cut_line(vec<ll> v,vector<vec<ll>>& hull){//要传引用否则复杂度不对,sz-1和0是同一个点所以返回时把sz-1变成0了,点如果是光源那覆盖范围是first~second，没有特判n<=2以及点在凸包内。
	int sz=hull.size();
	int lo=0,ro=sz-2;
	int flag=((((hull[1]-v)^(hull[0]-v))>=0)?1:-1);
	while(lo<ro){
		int mid=(lo+ro+1)>>1;
		if((((hull[mid]-v)^(hull[0]-v))*flag)>=0)  lo=mid;
		else ro=mid-1; 
	}
	pair<int,int> lcut={0,lo},rcut={lo+1,sz-1};
	pair<int,int> ans;
	if(flag==1)    swap(lcut,rcut);
	lo=lcut.first,ro=lcut.second;
	while(lo<ro){
		int mid=(lo+ro)>>1;
		if(((hull[mid+1]-hull[mid])
			^(v-hull[mid]))>=0) lo=mid+1;
		else ro=mid;
	}
	ans.first=(lo==sz-1?0:lo);
	lo=rcut.first,ro=rcut.second;
	while(lo<ro){
		int mid=(lo+ro)>>1;
		if(((hull[mid+1]-hull[mid])
			^(hull[mid]-v))>0) lo=mid+1;
		else ro=mid;
	}
	ans.second=(lo==sz-1?0:lo);
	return ans;
}
