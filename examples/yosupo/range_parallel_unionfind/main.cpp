#include <bits/stdc++.h>

using namespace std;
using ll = long long;

template<class T> T pow(T a, ll b, T id = 1) { T r = id; for (; b; b /= 2, a *= a) if (b % 2) r *= a; return r; }

// source: ecnerwala, own, Benq
template<int MOD>
struct ModInt {
	int v;
	ModInt() : v(0) {}
	ModInt(ll x) : v(x % MOD) { if (v < 0) v += MOD; }
	explicit operator int() const { return v; }
	explicit operator ll() const { return v; }

	template<class T>
	friend T& operator<<(T& out, const ModInt& a) { return out << int(a); }
	template<class T>
	friend T& operator>>(T& in, ModInt& a) { ll x; in >> x; a = ModInt(x); return in; }

	// only works if MOD is prime
	ModInt inv() const { return pow(*this, MOD - 2); }
	friend ModInt inv(const ModInt& x) { return x.inv(); }

	ModInt& operator+=(const ModInt& a) { v += a.v; if (v >= MOD) v -= MOD; return *this; }
	ModInt& operator-=(const ModInt& a) { v -= a.v; if (v < 0) v += MOD; return *this; }
	ModInt& operator*=(const ModInt& a) { v = ll(v) * ll(a.v) % MOD; return *this; }
	ModInt& operator/=(const ModInt& a) { return *this *= a.inv(); }
	friend ModInt operator+(const ModInt& a, const ModInt& b) { return ModInt(a) += b; }
	friend ModInt operator-(const ModInt& a, const ModInt& b) { return ModInt(a) -= b; }
	friend ModInt operator*(const ModInt& a, const ModInt& b) { return ModInt(a) *= b; }
	friend ModInt operator/(const ModInt& a, const ModInt& b) { return ModInt(a) /= b; }

	bool operator==(const ModInt& oth) const { return v == oth.v; }
};

template <int Mod>
ModInt<Mod> abs(ModInt<Mod> t) { return t; }

constexpr int mod = 998'244'353;
using mint = ModInt<mod>;

struct UF {
	UF(int n) : p(n, -1), xs(n) {}
	vector<int> p;
	vector<mint> xs;
	int find(int x) {
		while (p[x] >= 0)
			x = p[x];
		return x;
	}
	bool same(int x, int y) {
		return find(x) == find(y);
	}
	mint unite(int x, int y) {
		x = find(x);
		y = find(y);
		if (x == y)
			return 0;
		if (-p[x] < -p[y])
			swap(x, y);
		p[x] += p[y];
		p[y] = x;
		mint s = xs[x] * xs[y];
		xs[x] += xs[y];
		return s;
	}
};

int main() {
	int n, q;
	scanf("%d%d", &n, &q);

	vector<int> x(n);
	for (int i = 0; i < n; ++i)
		scanf("%d", &x[i]);

	vector<UF> v;
	for (int k = 1; k <= n; k *= 2)
		v.push_back(UF(n - k + 1));

	for (int i = 0; i < n; ++i)
		v[0].xs[i] = x[i];

	mint xs = 0;

	function<void(int, int, int)> unite = [&](int i, int a, int b) -> void {
		if (v[i].same(a, b)) {
			return;
		}
		if (i == 0) {
			xs += v[i].unite(a, b);
		} else {
			unite(i - 1, a, b);
			unite(i - 1, a + (1 << (i - 1)), b + (1 << (i - 1)));
			v[i].unite(a, b);
		}
	};

	for (int qi = 0; qi < q; ++qi) {
		int k, a, b;
		scanf("%d%d%d", &k, &a, &b);

		if (k) {
			int i = 0;
			while ((1 << (i + 1)) <= k) ++i;

			unite(i, a, b);
			unite(i, a + k - (1 << i), b + k - (1 << i));
		}

		printf("%d\n", (int)xs);
	}
}
