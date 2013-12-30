#include <cstring>
#include <cstdio>
#include <algorithm>
using namespace std;

const int MAX = 1 << 17;

int T[MAX << 1];
int a[MAX], st[MAX], res[MAX];

int query(int node, int i, int j, int p, int q) {
	if(p > q) return 0;
	if(i == p && j == q) return T[node];
	int mid = (i + j) >> 1, lt = node << 1, rt = lt | 1;
	if(q <= mid) return query(lt, i, mid, p, q);
	else if(p > mid) return query(rt, mid + 1, j, p, q);
	else return max(query(lt, i, mid, p, mid), query(rt, mid + 1, j, mid + 1, q));
}

void update(int node, int i, int j, int p, int v) {
	if(i == j) {
		T[node] = v;
		return;
	}
	int mid = (i + j) >> 1, lt = node << 1, rt = lt | 1;
	if(p <= mid) update(lt, i, mid, p, v);
	else update(rt, mid + 1, j, p, v);
	T[node] = max(T[lt], T[rt]);
}

int main() {
	int n, d, i, p, pos, rt, lt;
	while(scanf("%d %d", &n, &d) == 2) {
		memset(T, 0, sizeof(T));
		for(i = 0; i < n; i++) {
			scanf("%d", &a[i]);
			st[i] = a[i];
		}
		sort(st, st + n);
		p = unique(st, st + n) - st;
		for(i = 0; i < n; i++) {
			pos = lower_bound(st, st + p, a[i]) - st;
			lt = lower_bound(st, st + p, a[i] - d) - st;
			rt = upper_bound(st, st + p, a[i] + d) - st;
			res[i] = query(1, 0, n - 1, lt, rt - 1) + 1;
			update(1, 0, n-1, pos, res[i]);
		}
		for(i = 0, p = 1; i < n; i++) p = max(p, res[i]);
		printf("%d\n", p);
	}
	return 0;
}
