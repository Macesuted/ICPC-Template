int fa[N], son[N], sz[N], de[N], top[N], bg[N], ed[N], lab[N], ids, bs[N], rt[N];
void dfs2(int x, int t) {
	bg[x] = ++ids, top[x] = t, lab[ids] = x;
	if (son[x]) {
		dfs2(son[x], t);
		for (int y = h[x]; y; y = ne[y]) if (y != son[x]) dfs2(y, y);
	} else ed[top[x]] = ids;
}
#define L (tr[z].l)
#define R (tr[z].r)
struct Tree { int l, r, md, v, t; } tr[4 * N];
void upd(int z) { tr[z].v = max(tr[L].v, tr[R].v); }
void tag(int z, int d) { tr[z].v += d, tr[z].t += d; }
void down(int z) { int &s = tr[z].t; if (s) tag(L, s), tag(R, s), s = 0; }
int build(int l, int r) {
	int z = ++ids; if (l == r) return z;
	int cl = l, cr = r, md = 0, sum = bs[r] - bs[l - 1];
	while (cl < cr) md = (cl + cr + 1) >> 1, (bs[md] - bs[l - 1] <= sum / 2) ? (cl = md) : (cr = md - 1);
	tr[z].md = cr, L = build(l, cr), R = build(cr + 1, r), upd(z);
	return z;
}
int qry(int z, int ql, int qr, int l, int r) {
	if (l >= ql && r <= qr) return tr[z].v;
	int md = tr[z].md; down(z);
#define qL qry(L, ql, qr, l, md)
#define qR qry(R, ql, qr, md + 1, r)
	if (qr <= md) return qL;
	if (md < ql) return qR;
	return max(qL, qR);
}
void mdf(int z, int d, int ql, int qr, int l, int r) {
	if (l >= ql && r <= qr) return tag(z, d);
	int md = tr[z].md; down(z);
	if (ql <= md) mdf(L, d, ql, qr, l, md);
	if (md < qr) mdf(R, d, ql, qr, md + 1, r);
	upd(z);
}
int query(int x, int y) {
	int ret = 0, t;
	for (; top[x] != top[y]; x = fa[x]) {
		if (de[top[x]] < de[top[y]]) swap(x, y);
		t = top[x], cmax(ret, qry(rt[t], bg[t], bg[x], bg[t], ed[t]));
	}
	if (de[x] < de[y]) swap(x, y);
	t = top[x], cmax(ret, qry(rt[t], bg[y], bg[x], bg[t], ed[t]));
	return ret;
}
void change(int x, int y, int d) {
	int t;
	for (; top[x] != top[y]; x = fa[x]) {
		if (de[top[x]] < de[top[y]]) swap(x, y);
		t = top[x], mdf(rt[t], d, bg[t], bg[x], bg[t], ed[t]);
	}
	if (de[x] < de[y]) swap(x, y);
	t = top[x], mdf(rt[t], d, bg[y], bg[x], bg[t], ed[t]);
}
int main() {
	n = read(), m = read();
	for (int x = 2; x <= n; ++x) { int &y = fa[x]; y = read(), ne[x] = h[y], h[y] = x, de[x] = de[y] + 1; }
	for (int x = 1; x <= n; ++x) sz[x] = 1;
	for (int x = n; x > 1; --x) { int y = fa[x]; sz[y] += sz[x]; if (sz[x] > sz[son[y]]) son[y] = x; }
	dfs2(1, 1);
	for (int k = 1; k <= n; ++k) { int x = lab[k]; bs[k] = bs[k - 1] + sz[x] - sz[son[x]]; }
	for (int x = n; x; --x) if (x == top[x]) rt[x] = build(bg[x], ed[x]);
}