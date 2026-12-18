bool is_hp_empty(vector<HP> A) {
    auto get = [&](ld x)->ld {
        ld mn = -maxc, mx = maxc;
        for (auto hp : A) {
            if (hp.b == 0) continue;
            ld y = (ld) (-hp.a * x - hp.c) / hp.b;
            if (hp.b > 0)
                mn = max(mn, y);
            else
                mx = min(mx, y);
        }
        return mx - mn;
    };
    ld mn = -maxc, mx = maxc;
    for (auto hp : A) {
        if (hp.b == 0) {
            if (hp.a < 0)
                mx = min<ld>(mx, (ld) -hp.c / hp.a);
            else
                mn = max<ld>(mn, (ld) -hp.c / hp.a);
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
        } else {
            l = m1;
            m1 = m2;
            res1 = res2;
            m2 = r - (r - l) * al;
            res2 = get(m2);
        }
    }
    return true;
}
