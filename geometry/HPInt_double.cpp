const ll maxc = 1e9 + 10;
struct HP {
    ll a, b, c;
    ld an;

    HP() = default;
    HP(ll a, ll b, ll c) : a(a), b(b), c(c) {
        an = atan2l(cross(pt(1, 0), pt(b, -a)), scalar(pt(1, 0), pt(b, -a)));
    }
    HP(pt p1, pt p2) {
        a = p1.y - p2.y;
        b = p2.x - p1.x;
        c = -p1.x * a - p1.y * b;
        an = atan2l(cross(pt(1, 0), p2 - p1), scalar(pt(1, 0), p2 - p1));
    }

    pair<ld, ld> insect(HP o) {
        ld x = (ld) (o.b * c - b * o.c) / (o.a * b - a * o.b);
        ld y = (ld) (o.a * c - a * o.c) / (a * o.b - o.a * b);
        return {x, y};
    }

    bool operator<(const HP& o) const {
        return an < o.an;
    }

    bool less(HP o) {
        if (a * o.b - b * o.a != 0)
            return false;
        if (a * o.a + b * o.b <= 0)
            return false;
        return c * (abs(o.a) + abs(o.b)) >= o.c * (abs(a) + abs(b));
    }
};

vector<HP> hp_insect(vector<HP> A) {
    pt box[4] = {
        pt(-maxc, -maxc), pt(maxc, -maxc),
        pt(maxc, maxc), pt(-maxc, maxc)
    };
    for (int i = 0; i < 4; i++) {
        HP hp(box[i], box[(i + 1) % 4]);
        ll g = gcd(gcd(abs(hp.a), abs(hp.b)), abs(hp.c));
        hp.a /= g, hp.b /= g, hp.c /= g;
        A.push_back(hp);
    }
    sort(A.begin(), A.end());
    deque<HP> st;
    int sz = 0;
    auto check = [&](HP hp1, HP hp2, HP hp3)->bool {
        auto [x, y] = hp1.insect(hp2);
        return hp3.a * x + hp3.b * y + hp3.c < 0;
    };
    for (auto hp : A) {
        while (sz >= 2 && check(st[sz - 2], st[sz - 1], hp)) {
            st.pop_back();
            sz--;
        }
        if (sz >= 1) {
            if (st[sz - 1].less(hp)) {
                st.pop_back();
                sz--;
            } else if (hp.less(st[sz - 1])) {
                continue;
            }
        }
        st.emplace_back(hp);
        sz++;
    }
    int tmp = st.size();
    while (tmp-- && sz >= 3) {
        sz--;
        HP hp = st.front();
        st.pop_front();
        while (sz >= 2 && check(st[sz - 2], st[sz - 1], hp)) {
            st.pop_back();
            sz--;
        }
        if (sz >= 1) {
            if (st[sz - 1].less(hp)) {
                st.pop_back();
                sz--;
            } else if (hp.less(st[sz - 1])) {
                continue;
            }
        }
        st.emplace_back(hp);
        sz++;
    }
    vector<HP> res;
    for (auto i : st)
        res.push_back(i);
    return res;
}
