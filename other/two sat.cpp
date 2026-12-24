//find any solution (a1 or a2) and (a3 or a4)... = 1
//or return [-1, -1, ..., -1] if there is no solution
//2v - affirmation, 2v+1 - negation
struct TwoSat {
    vector<vector<int>> g, gr;
    vector<int> comp, order;
    vector<bool> used;
    int n;

    TwoSat(int n) : n(n) {
        g.resize(n * 2), gr.resize(n * 2);
        comp.resize(n * 2), used.resize(n * 2);
    }

    void add_edge(int v, int u) {
        g[v].push_back(u);
        gr[u].push_back(v);
    }

    void add_or(int v, int u) {
        add_edge(v ^ 1, u);
        add_edge(u ^ 1, v);
    }

    void add_xor(int v, int u) {
        add_or(v, u ^ 1);
        add_or(v ^ 1, u);
    }

    void add_eq(int v, int u) {
        add_xor(v, u ^ 1);
    }

    vector<int> get() {
        auto dfs = [&](auto &&self, int v)->void {
            used[v] = true;
            for (int u : g[v]) {
                if (!used[u])
                    self(self, u);
            }
            order.push_back(v);
        };
        for (int v = 0; v < 2 * n; v++) {
            if (!used[v])
                dfs(dfs, v);
        }
        reverse(all(order));
        auto dfs2 = [&](auto &&self, int v, int c)->void {
            comp[v] = c;
            for (int u : gr[v]) {
                if (comp[u] == 0)
                    self(self, u, c);
            }
        };
        int c = 0;
        for (int v : order) {
            if (comp[v] == 0)
                dfs2(dfs2, v, ++c);
        }
        vector<int> ans(n);
        for (int v = 0; v < 2 * n; v += 2) {
            if (comp[v] == comp[v ^ 1]) {
                fill(all(ans), -1);
                return ans;
            }
            if (comp[v] > comp[v ^ 1])
                ans[v >> 1] = 1;
        }
        return ans;
    }
};
