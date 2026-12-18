void reorder_polygon(vector<pt> &P) {
    int i = 0;
    for (int j = 1; j < (int) P.size(); j++)
        i = P[j] < P[i] ? j : i;
    rotate(P.begin(), P.begin() + i, P.end());
}

vector<pt> minkovski(vector<pt> P, vector<pt> Q) {
    reorder_polygon(P); reorder_polygon(Q);
    P.push_back(P[0]); P.push_back(P[1]);
    Q.push_back(Q[0]); Q.push_back(Q[1]);
    vector<pt> res;
    int i = 0, j = 0;
    while (i + 2 < P.size() || j + 2 < Q.size()) {
        res.push_back(P[i] + Q[j]);
        ll c = cross(P[i + 1] - P[i], Q[i + 1] - Q[i]);
        if (c >= 0 && i + 2 < P.size()) i++;
        if (c <= 0 && j + 2 < Q.size()) j++;
    }
    return res;
}
