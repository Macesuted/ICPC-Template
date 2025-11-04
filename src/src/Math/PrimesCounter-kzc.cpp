constexpr int NB = 2000005; // sqrt(n)
LL n; int B; int pr[NB], cnt; bool cps[NB]; LL f[NB];
int ind(LL x) { return x <= B ? x : 2 * B + (B * (B + 1ll) <= n) - n / x; }
LL val(int x) { return x <= B ? x : n / (2 * B + (B * (B + 1ll) <= n) - x); }
void preSieve() {
	B = (int)sqrtl(n), cnt = 0;
	for (int x = 2; x <= B; ++x) {
		if (!cps[x]) pr[cnt++] = x;
		for (int k = 0; x * pr[k] <= B; ++k) { cps[x * pr[k]] = true; if (!(x % pr[k])) break; } } }
LL work() {
	const int m = B + n / (B + 1);
	for (int i = 1; i <= m; ++i) f[i] = val(i) - 1;
	for (int i = 0; i < cnt && pr[i] <= B; ++i) {
		LL sqrp = pr[i] * (LL)pr[i];
		for (int j = m; val(j) >= sqrp; --j) f[j] -= f[ind(val(j) / pr[i])] - i; }
	return f[ind(n)]; }