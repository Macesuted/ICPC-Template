constexpr int N = 131072;
constexpr LDB PI = acosl(-1);
ULL mod;
constexpr ULL inv(ULL x, ULL k = mod - 2) {
	ULL r = 1;
	for (; k; k >>= 1, x = x * (LLL)x % mod)
		if (k & 1) r = x * (LLL)r % mod;
	return r; }
ULL reduce(ULL x) { return x >= mod ? x - mod : x; }
struct Comp {
	LDB r, i;
	Comp() = default;
	constexpr Comp(LDB _r) : r(_r), i(0.0l) {}
	constexpr Comp(LDB _r, LDB _i) : r(_r), i(_i) {}
	Comp operator * (const Comp &t) const { return Comp(r * t.r - i * t.i, r * t.i + t.r * i); }
	Comp operator + (const Comp &t) const { return Comp(r + t.r, i + t.i); }
	Comp operator - (const Comp &t) const { return Comp(r - t.r, i - t.i); }
	Comp operator / (LDB t) const { assert(t < -1e-9l || t > 1e-9l); return Comp(r / t, i / t); }
	Comp rot() const { return Comp(-i, r); } } rt[N];
int rev[N], lim, last;
void preFFT(int n) {
	lim = 1; while (lim < n) lim <<= 1;
	if (lim == last) return; last = lim;
	for (int i = 1; i < lim; ++i)
		rev[i] = rev[i >> 1] >> 1 | (i & 1 ? lim >> 1 : 0);
	for (int k = 1; k < lim; k <<= 1) {
		rt[k] = Comp(1, 0);
		Comp v(cosl(PI / k), sinl(PI / k));
		for (int i = k + 1; i < 2 * k; ++i)
			rt[i] = rt[i - 1] * v; } }
void FFT(Comp *f, bool ty = true) {
	if (!ty) reverse(f + 1, f + lim);
	for (int i = 0; i < lim; ++i)
		if (i < rev[i]) swap(f[i], f[rev[i]]);
	for (int k = 1; k < lim; k <<= 1) for (int i = 0; i < lim; i += k << 1) {
		Comp *bf = rt + k, x;
		for (int j = i; j < i + k; ++j, ++bf) x = f[j | k] * *bf, f[j | k] = f[j] - x, f[j] = f[j] + x; }
	if (ty) return;
	for (int i = 0; i < lim; ++i) f[i] = f[i] / lim; }
void mFFT(Comp *a, Comp *b, bool ty = true) {
	for (int i = 0; i < lim; ++i) a[i] = a[i] + b[i].rot(); FFT(a, ty);
	for (int i = 0; i < lim; ++i) b[i] = a[i ? lim - i : 0], b[i].i = -b[i].i;
	for (int i = 0; i < lim; ++i) {
		Comp p = a[i], q = b[i];
		a[i] = (p + q) / 2, b[i] = (q - p).rot() / 2; } }
template <class T>
void mMul(const T &mod, int n, int m, T *f, T *g, T *c, int serv = -1) {
	static Comp f0[N], f1[N], g0[N], g1[N], p[N], q[N];
	const int M = (int)(sqrtl(mod) + 1);
	preFFT(n + m + 1);
	for (int i = 0; i < n; ++i) {
		f[i] %= mod; if (f[i] < 0) f[i] += mod;
		f0[i] = f[i] / M, f1[i] = f[i] % M; }
	for (int i = n; i < lim; ++i)
		f0[i] = f1[i] = 0; mFFT(f0, f1, true);
	for (int i = 0; i < m; ++i) {
		g[i] %= mod; if (g[i] < 0) g[i] += mod;
		g0[i] = g[i] / M, g1[i] = g[i] % M; }
	for (int i = m; i < lim; ++i)
		g0[i] = g1[i] = 0; mFFT(g0, g1, true);
	for(int i = 0; i < lim; ++i) {
		p[i] = f0[i] * g0[i] + (f1[i] * g0[i]).rot();
		q[i] = f0[i] * g1[i] + (f1[i] * g1[i]).rot(); }
	FFT(p, false), FFT(q, false);
	if (serv == -1) serv = n + m - 1;
	for (int i = 0; i < serv && i < n + m - 1; ++i)
		c[i] = ((ULL)(p[i].r + 0.5) % mod * M % mod * M + (ULL)(p[i].i + q[i].r + 0.5) % mod * M + (ULL)(q[i].i + 0.5)) % mod;
	for (int i = n + m - 1; i < serv; ++i) c[i] = 0; }
constexpr int NR = 10000005; ULL fact[NR], infact[NR];
void prefact() {
	constexpr int n = NR - 1; *fact = 1;
	for (int i = 1; i <= n; ++i)
		fact[i] = fact[i - 1] * (LLL)i % mod;
	infact[n] = inv(fact[n]);
	for (int i = n; i; --i)
		infact[i - 1] = infact[i] * (LLL)i % mod; }
struct FactCalcer {
constexpr static ULL lB = 15, B = 1 << lB;
constexpr static int M = (ULL)1e10 / B + 2;
ULL eB, f[N], pre[M];
void trans(ULL *res, int n, ULL d) { // F(0 ~ n) -> F(d ~ n + d)
	static ULL a[N], b[N], pr[N], sf[N];
	for (int i = 0; i <= n; ++i) a[i] = (n - i & 1 ? mod - f[i] : f[i]) * (LLL)infact[i] % mod * infact[n - i] % mod;
	ULL prod = 1;
	for (int i = 0; i <= 2 * n; ++i) b[i] = prod, prod = prod * (LLL)(mod + d + i - n) % mod;
	prod = inv(prod);
	for (int i = 2 * n; ~i; --i) b[i] = prod * (LLL)b[i] % mod, prod = prod * (LLL)(mod + d + i - n) % mod;
	mMul(mod, n + 1, 2 * n + 1, a, b, a);
	*pr = 1, *sf = d;
	for (int i = 1; i <= n; ++i) pr[i] = pr[i - 1] * (LLL)(mod + d - i) % mod;
	for (int i = 1; i <= n; ++i) sf[i] = sf[i - 1] * (LLL)(d + i) % mod;
	for (int i = 0; i <= n; ++i) res[i] = a[i + n] * (LLL)sf[i] % mod * pr[n - i] % mod; }
void calcf() {
	eB = inv(B), f[0] = 1, f[1] = B + 1;
	static ULL a[N], b[N], c[N], t;
	for (int r = 1; r < B; r <<= 1) {
		t = r * (LLL)eB % mod, trans(b, r, r + 1), trans(a, r, t), trans(c, r, reduce(r + t));
		for (int i = 0; i <= r; ++i) f[i] = f[i] * (LLL)a[i] % mod;
		for (int i = 1; i <= r; ++i) f[r + i] = b[i - 1] * (LLL)c[i] % mod; }
	// (z+1)...(z+B) in 0,...,B *B
	for (int k = 0; k * (B + 1) < M; ++k) {
		if (k) trans(f, B, B + 1);
		for (int i = 0; i <= B && k * (B + 1) + i < M; ++i) pre[k * (B + 1) + i] = f[i]; }
	for (int i = 1; i < M; ++i) pre[i] = pre[i] * (LLL)pre[i - 1] % mod; }
ULL operator() (ULL n) {
	if (n < NR) return fact[n];
	ULL k = n >> lB, p = 1;
	while (n > (k << lB)) p = n-- * (LLL)p % mod;
	if (k) p = pre[k - 1] * (LLL)p % mod;
	return p; } } fac;
struct M25 {
constexpr static int NB = 262144; // sqrt(n)
ULL n; int B;
int ind(ULL x) { return x <= B ? x : 2 * B + (B * (B + 1ll) <= n) - n / x; }
ULL val(int x) { return x <= B ? x : n / (2 * B + (B * (B + 1ll) <= n) - x); }
int pr[NB], cnt; bool cps[NB];
ULL prepro[NB], envp[NB];
void preSieve() {
	prepro[cnt = 0] = 1;
	for (int x = 2; x <= B; ++x) {
		if (!cps[x]) prepro[cnt + 1] = prepro[cnt] * (LLL)x % mod, pr[cnt++] = x;
		for (int k = 0; x * pr[k] <= B; ++k) { cps[x * pr[k]] = true; if (!(x % pr[k])) break; } }
	ULL prod = inv(prepro[cnt]);
	for (int i = cnt - 1; ~i; --i) envp[i] = prod * (LLL)prepro[i] % mod, prod = prod * (LLL)pr[i] % mod; }
ULL f[NB], c[NB];
ULL work(ULL _n) {
	n = _n, B = (int)sqrtl(n), preSieve();
	const int m = B + n / (B + 1);
	for (int i = 1; i <= m; ++i) c[i] = val(i) - 1, f[i] = fac(val(i));
	static ULL w[NB]; int szw = 0;
	for (int i = 0, j = 0; i < cnt && pr[i] <= B; ++i) {
		ULL sqrp = pr[i] * (ULL)pr[i];
		for (j = m, szw = 0; val(j) >= sqrp; --j) w[szw++] = f[ind(val(j) / pr[i])];
		w[szw] = 1, reverse(w, w + szw + 1);
		for (int i = 1; i <= szw; ++i) w[i] = w[i - 1] * (LLL)w[i] % mod;
		ULL ef = inv(w[szw]);
		for (j = m; val(j) >= sqrp; --j) {
			int k = ind(val(j) / pr[i]);
			c[j] -= c[k] - i;
			f[j] = f[j] * (LLL)ef % mod * w[--szw] % mod * inv(envp[i], c[k] - i) % mod * prepro[i] % mod;
			ef = ef * (LLL)f[k] % mod; } }
	return f[ind(n)]; } } m25;
int main() { ULL n; cin >> n >> mod; prefact()， fac.calcf(); ULL res = m25.work(n); }
