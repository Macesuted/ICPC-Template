constexpr int N = 524288 | 123, mod = 998244353, G = 3;
namespace Polys {
int rt[N], rev[N], last, lim;
void preNTT(int n) {
	lim = 1; while (lim < n) lim <<= 1; if (lim == last) return; last = lim;
	for (int i = 1; i < lim; ++i) rev[i] = rev[i >> 1] >> 1 | (i & 1 ? lim >> 1 : 0);
	for (int k = 2; k <= lim; k <<= 1) {
		rt[k / 2] = 1; ULL v = inv(G, (mod - 1) / k);
		for (int i = k / 2 + 1; i < k; ++i) rt[i] = rt[i - 1] * v % mod; } }
void NTT(int *f, bool ty = true) {
	if (!ty) reverse(f + 1, f + lim);
	for (int i = 0; i < lim; ++i) if (i < rev[i]) swap(f[i], f[rev[i]]);
	for (int k = 1; k < lim; k <<= 1) for (int i = 0; i < lim; i += k << 1)
		for (int j = i, *bf = rt+k, x; j < i+k; ++j, ++bf) {
			x = f[j | k] * (ULL)*bf % mod;
			if ((f[j | k] = f[j] - x) < 0) f[j | k] += mod;
			if ((f[j] += x) >= mod) f[j] -= mod; }
	if (ty) return; ULL v = mod - (mod - 1) / lim;
	for (int i = 0; i < lim; ++i) f[i] = f[i] * v % mod; }
void fmul(int n, int m, int *f, int *g, int *c,int serv=-1) {
	static int tf[N], tg[N]; preNTT(n + m - 1);
	memcpy(tf, f, n << 2), memset(tf + n, 0, lim - n << 2), NTT(tf);
	memcpy(tg, g, m << 2), memset(tg + m, 0, lim - m << 2), NTT(tg);
	for (int i = 0; i < lim; ++i) tf[i] = tf[i] * (ULL)tg[i] % mod; NTT(tf, false);
	memcpy(c, tf, (serv == -1 ? n + m - 1 : serv) << 2); }
void finv(int n, int *f, int *g) {
	static int tf[N]; if (n == 1) { g[0] = inv(f[0]); return; }
	finv(n + 1 >> 1, f, g), preNTT(2 * n);
	memcpy(tf, f, n << 2), memset(tf + n, 0, lim - n << 2), NTT(tf);
	memset(g + n, 0, lim - n << 2), NTT(g);
	for (int i = 0; i < lim; ++i) g[i] = (mod + 2 - tf[i] * (ULL)g[i] % mod) * g[i] % mod;
	NTT(g, false), memset(g + n, 0, lim - n << 2); }
void fdiv(int n, int m, int *f, int *g, int *r) {
	if (n < m) { memcpy(r, f, n << 2), memset(r + n, 0, m - n - 1 << 2); return; }
	static int tf[N], tg[N], rg[N], q[N];
	memcpy(tg, g, m << 2), reverse(tg, tg + m);
	if (m <= n - m) memset(tg + m, 0, n - 2 * m + 1 << 2);
	finv(n - m + 1, tg, rg);
	memcpy(tf, f, n << 2), reverse(tf, tf + n);
	fmul(n - m + 1, n - m + 1, tf, rg, q, 2 * n - 2 * m + 1);
	reverse(q, q + n - m + 1), memset(q + n - m + 1, 0, n - m << 2);
	fmul(m, n - m + 1, g, q, tf, n);
	for (int i = 0; i < m - 1; ++i) r[i] = norm(f[i] - tf[i]); }
void fln(int n, int *f, int *g) {
	static int tf[N]; finv(n, f, g);
	for (int i = 0; i < n; ++i) tf[i] = (i + 1ll) * f[i + 1] % mod;
	fmul(n, n, tf, g, tf);
	for (int i = 1; i < n; ++i) g[i] = tf[i - 1] * (LL)inv(i) % mod;
	g[0] = 0; }
void fexp(int n, int *f, int *g) {
	static int tf[N]; if (n == 1) { g[0] = 1; return; }
	fexp(n + 1 >> 1, f, g), memset(tf, 0, n << 2), fln(n, g, tf), --tf[0];
	for (int i = 0; i < n; ++i) if ((tf[i] = f[i] - tf[i]) < 0) tf[i] += mod;
	fmul(n, n, g, tf, g), memset(g + n, 0, lim - n << 2); }
void fsqrt(int n, int *f, int *g) {
	static int tf[N]; if (n == 1) { g[0] = 1; return; }
	fsqrt(n + 1 >> 1, f, g), finv(n, g, tf), fmul(n, n, tf, f, tf);
	for (int i = 0; i < n; ++i) if ((g[i] += tf[i]) >= mod) g[i] -= mod;
	for (int i = 0; i < n; ++i) g[i] = g[i] * (LL)(mod + 1 >> 1) % mod; }
}
int *serv(int n) {
	constexpr static int AR = 1 << 24;
	static int _a[AR], m = 0; m += n; return _a + m - n; }
struct Poly {
	int *a, sz;
	Poly() : sz(0), a(nullptr) {}
	Poly(int n) : sz(n), a(serv(n)) {}
	int operator[] (int x) const { return a[x]; }
	int &operator[] (int x) { return a[x]; } };
Poly operator * (const Poly &a, const Poly &b) {
	Poly c(a.sz + b.sz - 1);
	Polys::fmul(a.sz, b.sz, a.a, b.a, c.a, a.sz + b.sz - 1);
	return c; }
Poly operator % (const Poly &a, const Poly &b) {
	if (a.sz < b.sz) return a;
	Poly c(b.sz - 1);
	Polys::fdiv(a.sz, b.sz, a.a, b.a, c.a);
	return c; }
