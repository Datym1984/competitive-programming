//you need to check intersection is not empty
const ll maxc = 1e9 + 10;

vector<pair<pt, pt>> halfplane_insect(vector<pair<pt, pt>> A) {
    A.emplace_back(pt(-maxc, -maxc), pt(maxc, -maxc));
    A.emplace_back(pt(maxc, -maxc), pt(maxc, maxc));
    A.emplace_back(pt(maxc, maxc), pt(-maxc, maxc));
    A.emplace_back(pt(-maxc, maxc), pt(-maxc, -maxc));

    sort(A.begin(), A.end(), [&](auto a, auto b) {
        pt v1 = a.second - a.first, v2 = b.second - b.first;
        int hp1 = make_pair(v1.y, v1.x) < make_pair(0ll, 0ll);
        int hp2 = make_pair(v2.y, v2.x) < make_pair(0ll, 0ll);
        if (hp1 == hp2) {
            if (cross(v1, v2) == 0)
                return cross(v1, b.first - a.first) > 0;
            return cross(v1, v2) > 0;
        }
        return hp1 < hp2;
    });

    deque<pair<pt, pt>> st;
    int sz = 0;

    auto get_line = [](pt p1, pt p2)->array<__int128, 3> {
        __int128 a = p1.y - p2.y;
        __int128 b = p2.x - p1.x;
        __int128 c = -p1.x * a - p1.y * b;
        return {a, b, c};
    };

    auto check = [&](pair<pt, pt> l1, pair<pt, pt> l2, pair<pt, pt> l3) {
        auto [a1, b1, c1] = get_line(l1.first, l1.second);
        auto [a2, b2, c2] = get_line(l2.first, l2.second);
        auto [a3, b3, c3] = get_line(l3.first, l3.second);
        __int128 det = a1 * b2 * c3 + a3 * b1 * c2 + c1 * a2 * b3;
        det -= c1 * b2 * a3 + a1 * c2 * b3 + b1 * a2 * c3;
        return det <= 0;
    };

    for (auto [p1, p2] : A) {
        while (sz >= 2 && check(st[sz - 2], st[sz - 1], {p1, p2})) {
            st.pop_back();
            sz--;
        }
        if (sz >= 1 && cross(st[sz - 1].second - st[sz - 1].first, p2 - p1) == 0) {
            assert(scalar(st[sz - 1].second - st[sz - 1].first, p2 - p1) > 0);
            st.pop_back();
            sz--;
        }
        st.emplace_back(p1, p2);
        sz++;
    }
    while (sz >= 3 && check(st[sz - 2], st[sz - 1], st[0])) {
        st.pop_back();
        sz--;
    }
    while (sz >= 3 && check(st[sz - 1], st[0], st[1])) {
        st.pop_front();
        sz--;
    }
    vector<pair<pt, pt>> res;
    for (auto i : st)
        res.push_back(i);
    return res;
}
