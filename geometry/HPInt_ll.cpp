//HPInt must be not empty
//doesn't use double
const ll maxc = 1e9 + 10;

struct HP {
    ll a, b, c;

    HP() = default;
    HP(ll a, ll b, ll c) : a(a), b(b), c(c) {}
    HP(pt p1, pt p2) {
        a = p1.y - p2.y;
        b = p2.x - p1.x;
        c = -p1.x * a - p1.y * b;
    }

    bool operator<(const HP& o) const {
        pt p1 = pt(b, -a), p2 = pt(o.b, -o.a);
        int hp1 = make_pair(p1.y, p1.x) < make_pair(0, 0);
        int hp2 = make_pair(p2.y, p2.x) < make_pair(0, 0);
        if (hp1 == hp2)
            return cross(p1, p2) > 0;
        return hp1 < hp2;
    }

    bool less(HP o) {
        if (a * o.b - b * o.a != 0)
            return false;
        if (a * o.a + b * o.b <= 0)
            return false;
        return (__int128) c * ((__int128) abs(o.a) + abs(o.b)) >= (__int128) o.c * ((__int128) abs(a) + abs(b));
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
    auto check = [&](HP l1, HP l2, HP l3) {
        __int128 a1 = l1.a, b1 = l1.b, c1 = l1.c;
        __int128 a2 = l2.a, b2 = l2.b, c2 = l2.c;
        __int128 a3 = l3.a, b3 = l3.b, c3 = l3.c;
        __int128 det = a1 * b2 * c3 + a3 * b1 * c2 + c1 * a2 * b3;
        det -= c1 * b2 * a3 + a1 * c2 * b3 + b1 * a2 * c3;
        return det <= 0;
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
