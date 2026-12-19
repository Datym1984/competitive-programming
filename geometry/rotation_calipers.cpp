vector<pair<int, int>> rotation_calipers(vector<pt> P) {
    int n = P.size();
    if (n == 1) return {{0, 0}};
    if (n == 2) return {{0, 1}};
    vector<pair<int, int>> ans;
    int p2 = 0;
    for (int p1 = 0; p1 < n; p1++) {
        while (p2 == p1 || p2 == (p1 + 1) % n || cross(P[(p1 + 1) % n] - P[p1], P[(p2 + 1) % n] - P[p2]) > 0)
            p2 = (p2 + 1) % n;
        ans.emplace_back(p1, p2);
        if (cross(P[(p1 + 1) % n] - P[p1], P[(p2 + 1) % n] - P[p2]) == 0) {
            ans.emplace_back(p1, (p2 + 1) % n);
        }
    }
    return ans;
}
