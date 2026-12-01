struct BigInt {
    const static int base = 1e8;
    const static int len = 8;
    vector<int> dig;

    BigInt(int n = 0) {
        assert(n >= 0);
        while (n != 0) {
            dig.push_back(n % base);
            n /= base;
        }
        if (dig.empty())
            dig.push_back(0);
    }

    friend istream& operator>>(istream& i, BigInt& x) {
        string s; i >> s;
        x.dig.clear();
        if (s == "0") {
            x.dig.push_back(0);
            return i;
        }
        int sz = s.size();
        for (int r = sz; r > 0; r -= len) {
            int l = max(0, r - len);
            x.dig.push_back(stoi(s.substr(l, r - l)));
        }
        return i;
    }

    friend ostream& operator<<(ostream& o, const BigInt& x) {
        o << x.dig.back();
        for (int i = (int)x.dig.size() - 2; i >= 0; i--) {
            string s = to_string(x.dig[i]);
            s = string(len - s.size(), '0') + s;
            o << s;
        }
        return o;
    }

    BigInt operator+(const BigInt& other) const {
        BigInt res;
        res.dig.pop_back();
        int carry = 0;
        int i = 0;
        while (i < dig.size() || i < other.dig.size() || carry != 0) {
            int val = (i < dig.size() ? dig[i] : 0) + (i < other.dig.size() ? other.dig[i] : 0) + carry;
            res.dig.push_back(val % base);
            carry = val / base;
            i++;
        }
        if (res.dig.empty())
            res.dig.push_back(0);
        return res;
    }

    BigInt& operator+=(const BigInt& other) {
        (*this) = (*this) + other;
        return *this;
    }

    BigInt operator-(const BigInt& other) const {
        BigInt res;
        res.dig.pop_back();
        int carry = 0;
        int i = 0;
        while (i < dig.size() || carry != 0) {
            int val = dig[i] - (i < other.dig.size() ? other.dig[i] : 0) + carry;
            carry = 0;
            if (val < 0) {
                val += base;
                carry = -1;
            }
            res.dig.push_back(val);
            i++;
        }
        while (res.dig.size() >= 2 && res.dig.back() == 0)
            res.dig.pop_back();
        return res;
    }

    BigInt operator*(const BigInt& other) const {
        BigInt res;
        res.dig.assign(dig.size() + other.dig.size() + 1, 0);
        for (int i = 0; i < dig.size(); i++) {
            ll carry = 0;
            int j = 0;
            while (j < other.dig.size() || carry != 0) {
                ll val = res.dig[i + j] + (ll)dig[i] * (j < other.dig.size() ? other.dig[j] : 0) + carry;
                res.dig[i + j] = val % base;
                carry = val / base;
                j++;
            }
        }
        while (res.dig.size() >= 2 && res.dig.back() == 0)
            res.dig.pop_back();
        return res;
    }

    BigInt& operator*=(const BigInt& other) {
        (*this) = (*this) * other;
        return (*this);
    }

    BigInt operator/(const BigInt& other) const {
        auto div2 = [](BigInt val)->BigInt {
            int carry = 0;
            for (int i = (int)val.dig.size() - 1; i >= 0; i--) {
                int x = (carry + val.dig[i]);
                val.dig[i] = x / 2;
                carry = BigInt::base * (x % 2);
            }
            while (val.dig.size() >= 2 && val.dig.back() == 0)
                val.dig.pop_back();
            return val;
        };

        BigInt l = 0, r = (*this) + 1;
        while (l + 1 < r) {
            BigInt m = div2(l + r);
            BigInt val = other * m;
            if ((*this) < val)
                r = m;
            else
                l = m;
        }
        return l;
    }

    BigInt operator/=(const BigInt& other) {
        (*this) = (*this) / other;
        return *this;
    }

    bool operator<(const BigInt& other) const {
        if (dig.size() == other.dig.size()) {
            int i = (int) dig.size() - 1;
            while (i >= 0 && dig[i] == other.dig[i])
                i--;
            return i >= 0 && dig[i] < other.dig[i];
        }
        return dig.size() < other.dig.size();
    }

    bool operator==(const BigInt& other) const {
        return dig == other.dig;
    }
};
