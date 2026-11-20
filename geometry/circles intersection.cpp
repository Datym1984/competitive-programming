ld get_dist(ld x1, ld y1, ld x2, ld y2) {
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

pair<ld, ld> circle_line_intersection(ld a, ld b, ld c, ld r) {
    ld d = abs(c) / sqrt(a * a + b * b);
    ld x0 = a, y0 = b;
    ld len = get_dist(0, 0, x0, y0);
    x0 = x0 / len * d;
    y0 = y0 / len * d;
    if (abs(a * x0 + b * y0 + c) > eps)
        x0 = -x0, y0 = -y0;

    ld d2 = sqrt(max<ld>(0, r * r - d * d));
    ld x1 = -b, y1 = a;
    ld len2 = get_dist(0, 0, x1, y1);
    x1 = x1 / len2 * d2;
    y1 = y1 / len2 * d2;

    ld ans_x = x0 + x1, ans_y = y0 + y1;
    return mp(ans_x, ans_y);
}

pair<ld, ld> circles_intersection(ld x1, ld y1, ld r1, ld x2, ld y2, ld r2) {
    x2 -= x1, y2 -= y1;
    if (x2 == 0  && y2 == 0) {
        assert(abs(r1 - r2) < eps);//no solution
        return mp(r1 + x1, y1);
    }
    auto [ans_x, ans_y] = circle_line_intersection(-2 * x2, -2 * y2, x2 * x2 + y2 * y2 + r1 * r1 - r2 * r2, r1);
    ans_x += x1;
    ans_y += y1;
    return mp(ans_x, ans_y);
}
