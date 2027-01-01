// my library: https://github.com/pasa0111/AtCoder/blob/main/.vscode/cpp.code-snippets
#include <bits/stdc++.h> /*  ^__________^  */
using namespace std; using ll = long long; using ull = unsigned long long; using ld = long double; inline constexpr char el = '\n'; inline constexpr ll inf = 1000001001, INF = 4000000000000000000, DX[8] = {-1,1,0,0,-1,-1,1,1}, DY[8] = {0,0,-1,1,-1,1,-1,1};
#define rep(i,n) for(ll i = 0; i < (ll)(n); i++)
template <class T> requires requires{tuple_size<T>::value;} && (!ranges::range<T>) ostream &operator<<(ostream &os,const T &t); template <ranges::range R> requires(!is_convertible_v<R, string_view>) ostream &operator<<(ostream &os, const R &a) {os << "{"; bool f = 1; for (const auto &x:a) {if (!f) os << ","; f = 0; os << x;} return os << "}";} template <class T,class U> istream &operator>>(istream &is, pair<T,U> &p){is >> p.first >> p.second; return is;} auto& vecin(auto& a){for(auto& x:a) cin >> x; return a;}
template <class T> requires requires{tuple_size<T>::value;} && (!ranges::range<T>) ostream &operator<<(ostream &os,const T &t){os << "("; bool f = 1; apply([&](const auto &...x){((os << (f ? "" : ",") << x, f = 0), ...);}, t); return os << ")";} auto make_vector(size_t a, auto b){return vector(a,b);} auto make_vector(size_t a, auto... ts){return vector(a, make_vector(ts...));} auto& SORT(auto& a){ranges::sort(a); return a;} auto& RSORT(auto& a){sort(a.rbegin(), a.rend()); return a;} auto& REVERSE(auto& a){ranges::reverse(a); return a;}
template <class T> using PLqueue=priority_queue<T>; template <class T> using PGqueue=priority_queue<T,vector<T>,greater<T>>; auto& sumvec(auto& a){rep(i,ssize(a)-1) a[i+1] += a[i]; return a;} bool chmax(auto& a, auto b){return a < b && (a = b, 1);} bool chmin(auto& a, auto b){return a > b && (a = b, 1);} auto square(auto a){return a * a;} ll popcnt(ull x){return popcount(x);} struct set_stage{set_stage(){ios::sync_with_stdio(false); cin.tie(nullptr); cout << fixed << setprecision(20);}}set_stage_0w0;
void yesno(bool b){
    cout << (b ? "Yes" : "No") << el;
}

namespace atcoder {
struct dsu {
  public:
    dsu() : _n(0), _groups(0) {}
    dsu(int n) : _n(n), _groups(n), parent_or_size(n, -1) {}
    int merge(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        int x = leader(a), y = leader(b);
        if (x == y) return x;
        if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;
        _groups--;
        return x;
    }
    bool same(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        return leader(a) == leader(b);
    }
    int leader(int a) {
        assert(0 <= a && a < _n);
        if (parent_or_size[a] < 0) return a;
        return parent_or_size[a] = leader(parent_or_size[a]);
    }
    long long size(int a) {
        assert(0 <= a && a < _n);
        return (long long)(-parent_or_size[leader(a)]);
    }
    int count_groups() const {
        return _groups;
    }
    std::vector<std::vector<int>> groups() {
        std::vector<int> leader_buf(_n), group_size(_n);
        for (int i = 0; i < _n; i++) {
            leader_buf[i] = leader(i);
            group_size[leader_buf[i]]++;
        }
        std::vector<std::vector<int>> result(_n);
        for (int i = 0; i < _n; i++) {
            result[i].reserve(group_size[i]);
        }
        for (int i = 0; i < _n; i++) {
            result[leader_buf[i]].push_back(i);
        }
        result.erase(
            std::remove_if(result.begin(), result.end(),
                           [&](const std::vector<int>& v) { return v.empty(); }),
            result.end());
        return result;
    }
  private:
    int _n;
    int _groups;
    std::vector<int> parent_or_size;
};
}
using dsu = atcoder::dsu;

namespace atcoder {
template<int m> struct static_modint {
    using mint = static_modint;
  public:
    static constexpr int mod() { return m; }
    static mint raw(int v) { mint x; x._v = v; return x; }
    static_modint() : _v(0) {}
    template <class T> static_modint(T v) {
        long long x = (long long)(v % (long long)(m));
        if (x < 0) x += m;
        _v = (unsigned int)(x);
    }
    unsigned int val() const { return _v; }
    mint& operator++() { _v++; if (_v == umod()) _v = 0; return *this; }
    mint& operator--() { if (_v == 0) _v = umod(); _v--; return *this; }
    mint operator++(int) { mint result = *this; ++*this; return result; }
    mint operator--(int) { mint result = *this; --*this; return result; }
    mint& operator+=(const mint& rhs) { _v += rhs._v; if (_v >= umod()) _v -= umod(); return *this; }
    mint& operator-=(const mint& rhs) { _v -= rhs._v; if (_v >= umod()) _v += umod(); return *this; }
    mint& operator*=(const mint& rhs) { unsigned long long z = _v; z *= rhs._v; _v = (unsigned int)(z % umod()); return *this; }
    mint& operator/=(const mint& rhs) { return *this *= rhs.inv(); }
    mint operator+() const { return *this; }
    mint operator-() const { return mint() - *this; }
    mint pow(long long n) const {
        assert(0 <= n);
        mint x = *this, r = 1;
        while (n) { if (n & 1) r *= x; x *= x; n >>= 1; }
        return r;
    }
    mint inv() const {
        int a = _v, b = m, u = 1, v = 0;
        while (b) { int t = a / b; a -= t * b; std::swap(a, b); u -= t * v; std::swap(u, v); }
        assert(a == 1);
        if (u < 0) u += m;
        return raw(u);
    }
    friend mint operator+(const mint& lhs, const mint& rhs) { return mint(lhs) += rhs; }
    friend mint operator-(const mint& lhs, const mint& rhs) { return mint(lhs) -= rhs; }
    friend mint operator*(const mint& lhs, const mint& rhs) { return mint(lhs) *= rhs; }
    friend mint operator/(const mint& lhs, const mint& rhs) { return mint(lhs) /= rhs; }
    friend bool operator==(const mint& lhs, const mint& rhs) { return lhs._v == rhs._v; }
    friend bool operator!=(const mint& lhs, const mint& rhs) { return lhs._v != rhs._v; }
    friend std::istream& operator>>(std::istream& os, mint& rhs) { long long v; os >> v; rhs = mint(v); return os; }
    friend std::ostream& operator<<(std::ostream& os, const mint& rhs) { return os << rhs._v; }
  private:
    unsigned int _v;
    static constexpr unsigned int umod() { return m; }
};
}
using mint = atcoder::static_modint<998244353>;

int main(){
    ll h,w; cin >> h >> w;
    vector<string> S(h); vecin(S);
    dsu uf(h*w);
    for(ll i = 0; i < h; i++){
        for(ll j = 0; j < w; j++){
            if(S[i][j] == '.') continue;
            ll v = i*w + j;
            ll r = v+1;
            ll d = (i+1)*w + j;
            if(r < h*w && S[i][j+1] == '#') uf.merge(v,r);
            if(d < h*w && S[i+1][j] == '#') uf.merge(v,d);
        }
    }
    ll base = 0;
    for(ll i = 0; i < h; i++)for(ll j = 0; j < w; j++){
        if(S[i][j] == '.') continue;
        if(uf.leader(i*w+j) == i*w+j) base++;
    }
    mint ans = 0;
    for(ll i = 0; i < h; i++)for(ll j = 0; j < w; j++){
        if(S[i][j] == '#') continue;
        ll u = (i-1)*w + j;
        ll d = (i+1)*w + j;
        ll l = i*w + j-1;
        ll r = i*w + j+1;
        vector<ll> V;
        if(0 <= i-1 && S[u/w][u%w] == '#') V.push_back(uf.leader(u));
        if(i+1 < h && S[d/w][d%w] == '#') V.push_back(uf.leader(d));
        if(0 <= j-1 && S[l/w][l%w] == '#') V.push_back(uf.leader(l));
        if(j+1 < w && S[r/w][r%w] == '#') V.push_back(uf.leader(r));
        SORT(V);
        V.erase(unique(V.begin(), V.end()), V.end());
        ans += base - (V.size()-1);
        // cout << pair(i,j) << " " << base - (V.size()-1) << "   " << V << el;
    }
    mint cnt = 0;
    for(ll i = 0; i < h; i++) cnt += ranges::count(S[i],'.');
    ans /= cnt;
    cout << ans << el;
}