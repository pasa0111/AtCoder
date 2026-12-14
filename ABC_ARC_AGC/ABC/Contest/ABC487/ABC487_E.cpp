// my library: https://github.com/pasa0111/AtCoder/blob/main/.vscode/cpp.code-snippets
#include <bits/stdc++.h> /*  ^__________^  */
using namespace std; using ll = long long; using ull = unsigned long long; using ld = long double; constexpr char el = '\n'; [[maybe_unused]] constexpr ll inf = 1000001001; [[maybe_unused]] constexpr ll INF = 4000000000000000000; [[maybe_unused]] constexpr ll DX[8] = {-1,1,0,0,-1,-1,1,1}; [[maybe_unused]] constexpr ll DY[8] = {0,0,-1,1,-1,1,-1,1};
#define rep(i,n) for (ll i = 0; i < (ll)(n); i++)
template <typename T> vector<T> make_vector(size_t a, T b) {return vector<T>(a, b); } template <typename... Ts> auto make_vector(size_t a, Ts... ts) {return vector(a,make_vector(ts...));} template <ranges::range R> requires(!is_convertible_v<R, string_view>) ostream &operator<<(ostream &os, const R &a); template <typename T,typename U> ostream &operator<<(ostream &os,const pair<T,U> &p){os << "(" << p.first << ", " << p.second << ")"; return os;} template <typename T, typename U> istream &operator>>(istream &is, pair<T, U> &p){is >> p.first >> p.second; return is;} template <typename T> vector<T> rotate(const vector<T> &S){assert(!S.empty()); int h = S.size(), w = S[0].size(); vector<T> res(w); for (int i = 0; i < w; i++) res[i].resize(h); for (int i = 0; i < w; i++) {for(int j = 0; j < h; j++) {res[i][j] = S[j][w - 1 - i];}} return res;} template <typename T> T &SORT(T &a){sort(a.begin(),a.end()); return a;} template <typename T> T &REVERSE(T &a){reverse(a.begin(), a.end()); return a;} template <ranges::range R> requires(!is_convertible_v<R, string_view>) ostream &operator<<(ostream &os, const R &a) {if constexpr (is_same_v<ranges::range_value_t<R>, string>) {bool f = true; for (const auto &x : a) {if (!f) os << '\n'; f = false; os << x; } return os;} else{os << "{"; bool f = 1; for (const auto &x:a) {if (!f) os << ","; f = 0; os << x;} return os << "}";}}
template <typename T> using PLqueue=priority_queue<T>; template <typename T> using PGqueue=priority_queue<T,vector<T>,greater<T>>; template <typename T> vector<vector<T>> &sumvec2d(vector<vector<T>> &A) {ll h = A.size(); if(h == 0) return A; ll w = A[0].size(); for(ll i = 0; i < h; i++) for(ll j = 1; j < w; j++) A[i][j] += A[i][j-1]; for(ll j = 0; j < w; j++) for(ll i = 1; i < h; i++) A[i][j] += A[i - 1][j]; return A;} pair<ll, ll> dirvec(pair<ll, ll> a, pair<ll, ll> b) {ll dx = a.first-b.first, dy = a.second-b.second; if(dx == 0 && dy == 0) return pair(0,0); else if(dx == 0) return pair(0,1); else if(dy == 0) return pair(1, 0); if(dx < 0){dx = -dx; dy = -dy;} ll g = gcd(dx,abs(dy)); dx /= g, dy /= g; return pair(dx,dy);} template <typename T> T& vecin(T& a){for(auto& x:a) cin >> x; return a;} template <typename T> T &RSORT(T &a){sort(a.rbegin(), a.rend()); return a;} template <typename T> T &sumvec(T &a){for(size_t i = 1; i < a.size(); i++) a[i] += a[i-1]; return a;} template <typename T,typename U> bool chmax(T& a, U b){if(a < b){a = b; return true;} return false;}
template <typename T> auto square(T a){using Ret = conditional_t<is_integral_v<T> && (sizeof(T) < sizeof(ll)), ll, T>; return Ret(a)*Ret(a);}  struct set_stage{set_stage(){ios::sync_with_stdio(false); cin.tie(nullptr); cout << fixed << setprecision(20);}}set_stage_0w0; template <typename T, typename U> pair<T, U> operator+(const pair<T, U> &a, const pair<T, U> &b) {return {a.first+b.first, a.second+b.second};} template <typename T, typename U> pair<T, U> operator-(const pair<T, U> &a, const pair<T, U> &b){return {a.first - b.first, a.second - b.second};} template <typename T> auto intpow(T a, ll b){using Ret = std::conditional_t<std::is_integral_v<T> && (sizeof(T) < sizeof(ll)), ll, T>; assert(b >= 0); Ret res = 1; Ret base = a; while(b){if(b & 1) res *= base; b >>= 1; if(!b)break; base *= base;} return res;} ll intpow(ll a,ll b,ll c){assert(b >= 0 && c > 0); ll res = 1%c, base = (a%c+c)%c; while(b){if(b & 1) res = (res*base)%c; b >>= 1; if(!b) break; base = (base*base)%c;} return res;} template <typename T,typename U> bool chmin(T& a, U b){if(a > b){a = b; return true;} return false;} template <typename T, typename U> auto sqabs(const pair<T,U>& a){return square(a.first) + square(a.second);}
void yesno(bool b){
    cout << (b ? "Yes" : "No") << el;
}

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
    mint& operator++() { _v++; if (_v == m) _v = 0; return *this; }
    mint& operator--() { if (_v == 0) _v = m; _v--; return *this; }
    mint operator++(int) { mint result = *this; ++*this; return result; }
    mint operator--(int) { mint result = *this; --*this; return result; }
    mint& operator+=(const mint& rhs) { _v += rhs._v; if (_v >= m) _v -= m; return *this; }
    mint& operator-=(const mint& rhs) { _v -= rhs._v; if (_v >= m) _v += m; return *this; }
    mint& operator*=(const mint& rhs) { unsigned long long z = _v; z *= rhs._v; _v = (unsigned int)(z % m); return *this; }
    mint& operator/=(const mint& rhs) { return *this = *this * rhs.inv(); }
    mint operator+() const { return *this; }
    mint operator-() const { return mint() - *this; }
    mint pow(long long n) const {
        assert(0 <= n);
        mint x = *this, r = 1;
        while (n) { if (n & 1) r *= x; x *= x; n >>= 1; }
        return r;
    }
    mint inv() const {
        long long a = _v, b = m, u = 1, v = 0;
        while (b) { long long t = a / b; a -= t * b; std::swap(a, b); u -= t * v; std::swap(u, v); }
        return mint(u);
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
};
}

using mint = atcoder::static_modint<998244353>;

int main(){
    ll a,b,k; cin >> a >> b >> k;
    ll cnt = 0;
    mint n = 9;
    vector<bool> VA(a,false), VB(b,false);
    vector<ll> RA,RB;
    ll ra = 9%a, rb = 9%b;
    RA.push_back(ra);
    RB.push_back(rb);
    VA[ra] = true;
    VB[rb] = true;
    if(ra == 0 && rb != 0) cnt++;
    if(cnt == k){
        cout << n << el;
        return 0;
    }
    bool loop_a = false, loop_b = false;
    while(!loop_a || !loop_b){
        ra = (10*ra + 9)%a;
        rb = (10*rb + 9)%b;
        n = 10*n + 9;
        if(ra == 0 && rb != 0) cnt++;
        if(cnt == k){
            cout << n << el;
            return 0;
        }
        if(!loop_a && VA[ra]){
            if(!VA[0]){
                cout << -1 << el;
                return 0;
            }
            loop_a = true;
            vector<ll> tmp;
            ll idx = 0;
            while(idx < ssize(RA) && RA[idx] != ra) idx++;
            while(idx < ssize(RA)) tmp.push_back(RA[idx++]);
            RA = tmp;
        }
        else if(!loop_a) RA.push_back(ra);
        if(!loop_b && VB[rb]){
            loop_b = true;
            vector<ll> tmp;
            ll idx = 0;
            while(idx < ssize(RB) && RB[idx] != rb) idx++;
            while(idx < ssize(RB)) tmp.push_back(RB[idx++]);
            RB = tmp;
        }
        else if(!loop_b)RB.push_back(rb);
        VA[ra] = true;
        VB[rb] = true;
    }

    ll idx_a = 0;
    while(RA[idx_a] != ra) idx_a++;
    ll idx_b = 0;
    while(RB[idx_b] != rb) idx_b++;
    while(ra != 0){
        ra = (10*ra + 9)%a;
        rb = (10*rb + 9)%b;
        idx_a = (idx_a+1)%RA.size();
        idx_b = (idx_b+1)%RB.size();
        if(rb != RB[idx_b]) cout << pair(ra,RA[idx_a]) << ' ' << pair(rb,RB[idx_b]) << el;
        assert(ra == RA[idx_a]);
        assert(rb == RB[idx_b]);
        n = 10*n + 9;
        if(ra == 0 && rb != 0) cnt++;
        if(cnt == k){
            cout << n << el;
            return 0;
        }
    }

    bool z = (rb == 0);
    ll d = RA.size()%RB.size();
    vector<ll> C;
    vector<bool> V(RB.size(),false);
    V[idx_b] = true;
    C.push_back(RB[idx_b]);
    while('_'){
        idx_b = (idx_b+d)%RB.size();
        if(RB[idx_b] == 0) z = true;
        n = n*intpow(mint(10),RA.size()) + (intpow(mint(10),RA.size())-1);
        if(RB[idx_b] != 0) cnt++;
        if(cnt == k){
            cout << n << el;
            return 0;
        }
        if(V[idx_b]) break;
        C.push_back(RB[idx_b]);
        V[idx_b] = true;
    }
    if(C.size() == 1 && C[0] == 0){
        cout << -1 << el;
        return 0;
    }
    if(!z){
        n = n*intpow(mint(10),(k-cnt)*RA.size()) + (intpow(mint(10),(k-cnt)*RA.size())-1);
        cout << n << el;
    }
    else {
        while(cnt+(ll)C.size() < k){
            ll m = (k-cnt)/C.size();
            n = n*intpow(mint(10),C.size()*m*RA.size()) + (intpow(mint(10),C.size()*m*RA.size())-1);
            cnt += m*(C.size() - 1);
        }
        ll i = 0;
        while(cnt < k){
            n = n*intpow(mint(10),RA.size()) + intpow(mint(10),RA.size())-1;
            i = (i+1)%C.size();
            if(C[i] == 0) continue;
            cnt++;
        }
        cout << n << el;
    }
}