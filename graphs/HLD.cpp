// 1) set val in v in O(log n)
// 2) search max in path from v to u v->...->u in O(log^2 n)
int n;
vector<int> A, tin, tout;
vector<int> head, sz, par;
vector<vector<int>> g;
SegTree segtree;
int timer = 0;

void dfs(int v, int p) {
    par[v] = p;
    sz[v] = 1;
    for (int i = 0; i + (v != p) < g[v].size(); i++) {
        if (g[v][i] == p)
            swap(g[v][i], g[v].back());
        int u = g[v][i];
        dfs(u, v);
        sz[v] += sz[u];
        if (sz[u] > sz[g[v][0]])
            swap(g[v][0], g[v][i]);
    }
    if (v != p)
        g[v].pop_back();
}

void build_hld(int v) {
    tin[v] = timer++;
    segtree.upd(0, 0, n, tin[v], A[v]);
    for (int i = 0; i < g[v].size(); i++) {
        int u = g[v][i];
        if (i == 0)
            head[u] = head[v];
        else
            head[u] = u;
        build_hld(u);
    }
    tout[v] = timer;
}

int get_hld(int v, int u) {
    auto is_par = [&](int a, int b) {
        return tin[a] <= tin[b] && tout[a] >= tout[b];
    };
    if (tin[v] > tin[u])
        swap(v, u);
    int ans = 0;
    while (!is_par(head[u], v)) {
        int res = segtree.get(0, 0, n, tin[head[u]], tin[u] + 1);
        ans = max(ans, res);
        u = par[head[u]];
    }
    while (!is_par(head[v], u)) {
        int res = segtree.get(0, 0, n, tin[head[v]], tin[v] + 1);
        ans = max(ans, res);
        v = par[head[v]];
    }
    int res = segtree.get(0, 0, n, min(tin[u], tin[v]), max(tin[u], tin[v]) + 1);
    ans = max(ans, res);
    return ans;
}
