struct manacher{
    vector<int> arm;//包含中点的臂
    string ma;
    void insert(string& s){//回文长度为(2*arm[i]-1)/2
        int l=0;
        int sz=s.size();
        arm.clear();ma.clear();
        arm.resize(2*sz+10);ma.resize(2*sz+10);
        ma[l++]='$';ma[l++]='#';
        for(int i=0;i<sz;i++)ma[l++]=s[i];ma[l++]='#';
        ma[l++]='\0';
        int edge=0,id=0;//边界那点是不满足条件的
        for(int i=0;i<l;i++){
            arm[i]=edge>i?min(arm[2*id-i],edge-i):1;
            while((i+arm[i]<l&&i-arm[i]>=0)
				&&ma[i+arm[i]]==ma[i-arm[i]]) arm[i]++;
            if(i+arm[i]>edge)edge=i+arm[i],id=i; } }
    int get_arm(int x,int t){ //t=0表示以x为中心,t=1表示以x右边的缝隙为中心，x从0开始
        return arm[(x+1)*2+t]/2; }
    int get_len(int x,int t){
        return (2*arm[(x+1)*2+t]-1)/2; } };