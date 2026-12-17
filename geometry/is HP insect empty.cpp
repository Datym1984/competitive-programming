bool is_empty(vector<pair<pt, pt>> &A) {
    auto get = [&](ld x)->ld {
        ld mn = -maxc, mx = maxc;
        for (auto [p1, p2] : A) {
            if (p1.x == p2.x) continue;
            ld y = (ld) (p1.y - p2.y) / (p1.x - p2.x) * (x - p1.x) + p1.y;
            if (p2.x > p1.x)
                mn = max(mn, y);
            else
                mx = min(mx, y);
        }
        return mx - mn;
    };

    ld mn = -maxc, mx = maxc;
    for (auto [p1, p2] : A) {
        if (p1.x == p2.x) {
            if (p1.y < p2.y)
                mx = min<ld>(mx, p1.x);
            else
                mn = max<ld>(mn, p1.x);
        }
    }
    if (mn + eps >= mx)
        return true;

    ld al = (ld) (3 - sqrt(5)) / 2;
    ld l = mn, r = mx;
    ld m1 = l + (r - l) * al, m2 = r - (r - l) * al;
    ld res1 = get(m1), res2 = get(m2);
    for (int i = 0; i < 100; i++) {
        if (res1 > eps || res2 > eps)
            return false;

        if (res1 > res2) {
            r = m2;
            m2 = m1;
            res2 = res1;
            m1 = l + (r - l) * al;
            res1 = get(m1);
        }
        else {
            l = m1;
            m1 = m2;
            res1 = res2;
            m2 = r - (r - l) * al;
            res2 = get(m2);
        }
    }
    return true;
}
