//find x and y such that ax+by=c, x->min and x >= 0
//if equation don't has solution solve_eq will return {-1, -1}
//if a == 0 || b == 0 throw exception
int expanded_gcd(int a, int b, int &x, int &y) {
    if (a == 0) {
        x = 0, y = 1;
        return b;
    }
    int g = expanded_gcd(b % a, a, x, y);
    int x2 = x;
    x = y - x * (b / a);
    y = x2;
    return g;
}

pair<ll, ll> solve_eq(int a, int b, int c) {
    assert(a != 0 && b != 0);
    int x = 0, y = 0;
    int g = expanded_gcd(abs(a), abs(b), x, y);
    if (abs(c) % g != 0)
        return mp(-1, -1);
    if (a < 0) x = -x;
    if (b < 0) y = -y;
    x *= c / g;
    y *= c / g;
    int cnt = x / (abs(b) / g);
    if (x < 0)
        cnt = -((abs(x) + abs(b) / g - 1) / (abs(b) / g));
    if (b < 0)
        cnt = -cnt;
    x -= (ll) cnt * (b / g);
    y += (ll) cnt * (a / g);
    return mp(x, y);
}
