double f(double x) { return /*填函数*/; }
double simpson(double l,double r){
    return (r-l)*(f(l)+f(r)+4*f((l+r)/2))/6; }
double asr(double l,double r,double ans){
    double m=(l+r)/2,a=simpson(l,m),b=simpson(m,r);
    if(fabs(a+b-ans)<eps)   return ans;
    return asr(l,m,a)+asr(m,r,b); }