vector<pt> min_enclosing_circle(vector<pt> P) {
    int n = P.size();
    shuffle(P.begin(), P.end(), mt19937(1984));
  
    auto belong = [](vector<pt> cur, pt p) {
        if (cur.size() == 1)
            return cur[0] == p;
        if (cur.size() == 2)
            return scalar(cur[0] - p, cur[1] - p) <= 0;
        cur[0] = cur[0] - p;
        cur[1] = cur[1] - p;
        cur[2] = cur[2] - p;
        if (cross(cur[1] - cur[0], cur[2] - cur[1]) < 0)
            reverse(cur.begin(), cur.end());
        __int128 a11 = cur[0].x, a12 = cur[0].y, a13 = cur[0].x * cur[0].x + cur[0].y * cur[0].y;
        __int128 a21 = cur[1].x, a22 = cur[1].y, a23 = cur[1].x * cur[1].x + cur[1].y * cur[1].y;
        __int128 a31 = cur[2].x, a32 = cur[2].y, a33 = cur[2].x * cur[2].x + cur[2].y * cur[2].y;
        __int128 det = a11 * a22 * a33 + a31 * a12 * a23 + a13 * a21 * a32;
        det -= a13 * a22 * a31 + a11 * a23 * a32 + a33 * a12 * a21;
        return det >= 0;
    };
  
    vector<pt> ans{P[0]};
    for (int i = 1; i < n; i++) {
        if (belong(ans, P[i])) continue;
        ans = {P[i]};
        for (int j = 0; j <= i; j++) {
            if (belong(ans, P[j])) continue;
            ans = {P[i], P[j]};
            for (int g = 0; g <= j; g++) {
                if (belong(ans, P[g])) continue;
                ans = {P[i], P[j], P[g]};
            }
        }
    }
    return ans;
}

array<ld, 3> get_circle(pt a, pt b, pt c) {
    __int128 bx = b.x - a.x, by = b.y - a.y;
    __int128 cx = c.x - a.x, cy = c.y - a.y;
    __int128 d = 2 * (bx * cy - by * cx);
    __int128 b2 = bx * bx + by * by;
    __int128 c2 = cx * cx + cy * cy;
    ld ux = (ld) (cy * b2 - by * c2) / d;
    ld uy = (ld) (bx * c2 - cx * b2) / d;
    return {(ld) (a.x) + ux, (ld) (a.y) + uy, hypot(ux, uy)};
}
