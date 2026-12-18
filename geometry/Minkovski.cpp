void reorder_polygon(vector<pt> &A) {
    int i = 0;
    for (int j = 0; j < A.size(); j++)
        i = A[j] < A[i] ? j : i;
    rotate(A.begin(), A.begin() + i, A.end());
}

vector<pt> minkovski(vector<pt> A, vector<pt> B) {
    reorder_polygon(A);
    reorder_polygon(B);
    vector<pt> res;
    int i = 0, j = 0;
    while (i + 1 < A.size() || j + 1 < B.size()) {
        res.push_back(A[i] + B[j]);
        ll cross = cross(A[i + 1] - A[i], B[i + 1] - B[i]);
        if (cross >= 0 && i + 2 < A.size()) ++i;
        if (cross <= 0 && j + 2 < B.size()) ++j;
    }
    return res;
}
