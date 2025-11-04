// 记得初始化 mn; 维护虚子树：access link cut pushup
constexpr int N = 300005;
struct Dat {
	bool o[2], d; int v;
	Dat(bool o0 = true, bool o1 = false, bool _d = true, int _v = 0) : d(_d), v(_v) { o[0] = o0, o[1] = o1; } };
Dat operator + (const Dat &a, const Dat &b) {
	return Dat(b.o[a.o[0]], b.o[a.o[1]], (a.d ? a.o[0] == a.o[1] || !b.d : a.o[0] != a.o[1] && b.d), a.v + b.v + (!a.o[1] && b.d)); }
struct Tree {
	int p, s[2], c; Dat v, sv, rv; bool rev;
	void setv() { v = c ? Dat(1,1,0,1) : Dat(1,0,1,0); }
	void inc(int bas, bool t) { v.v += bas; if (!t && !c++) v.o[1] = true, v.d = false, ++v.v; }
	void dec(int bas, bool t) { v.v -= bas; if (!t && !--c) v.o[1] = false, v.d = true, --v.v; }
	int val() const { return sv.v; }} tr[N];
#define L (tr[z].s[0])
#define R (tr[z].s[1])
int &lc(int z) { return L; } int &rc(int z) { return R; }
void upd(int z) { tr[z].rv = tr[L].rv + tr[z].v + tr[R].rv, tr[z].sv = tr[R].sv + tr[z].v + tr[L].sv; }
void revt(int z) { tr[z].rev ^= 1, swap(L, R), swap(tr[z].sv, tr[z].rv); }
void down(int z) { if (tr[z].rev) tr[z].rev = false, revt(L), revt(R); }
bool xrt(int z) { return lc(tr[z].p) == z || rc(tr[z].p) == z; }
void rot(int x) {
	int y = tr[x].p, z = tr[y].p; bool k = (rc(y) != x);
	if (xrt(y)) tr[z].s[R == y] = x;
	tr[x].p = z, tr[y].s[!k] = tr[x].s[k], tr[tr[x].s[k]].p = y;
	tr[x].s[k] = y, tr[y].p = x, upd(y), upd(x); }
void splay(int x) {
	static int stk[N], tt;
	int y = 0, z = x; stk[tt = 1] = z;
	while (xrt(z)) stk[++tt] = z = tr[z].p;
	while (tt) down(stk[tt--]);
	for (; xrt(x); rot(x)) {
		y = tr[x].p, z = tr[y].p;
		if (xrt(y)) rot((rc(y) == x) != (R == y) ? x : y); } }
int acc(int z) {
	int r = z;
	for (int y = 0; z; y = z, z = tr[z].p) {
		splay(z);
		tr[z].inc(tr[R].val(), tr[R].sv.o[1]);
		R = y;
		tr[z].dec(tr[R].val(), tr[R].sv.o[1]);
		upd(z); }
	splay(r); return z; };
void mkrt(int z) { acc(z), revt(z); }
int fdrt(int z) { acc(z); while (L) down(z), z = L; splay(z); return z; }
void lk(int x, int y) { mkrt(x); if (fdrt(y) != x) mkrt(y), lc(y) = x, tr[x].p = y, upd(y); }
void cut(int x, int y) { mkrt(x); if (fdrt(y) == x && rc(x) == y && !lc(y)) tr[y].p = rc(x) = 0, upd(x); }
void mdfE(int x, int y) { mkrt(x), fdrt(y) == x ? cut(x, y) : lk(x, y); }
int lca(int x, int y) { return acc(x), acc(y); }
int rlca(int x, int y, int z) { return mkrt(z), acc(x), acc(y); }