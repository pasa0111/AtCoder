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
template <class T> struct fenwick_tree {
  public:
    fenwick_tree() : _n(0) {}
    explicit fenwick_tree(int n) : _n(n), data(n + 1) {}
    explicit fenwick_tree(const std::vector<T>& v) : _n(int(v.size())), data(v.size() + 1) {
        for (int i = 1; i <= _n; i++) {
            data[i] += v[i - 1];
            int p = i + (i & -i);
            if (p <= _n) data[p] += data[i];
        }
    }
    void add(int p, T x) {
        assert(0 <= p && p < _n);
        for (p++; p <= _n; p += p & -p) data[p] += x;
    }
    T get(int p) const {
        assert(0 <= p && p < _n);
        T s = data[p + 1];
        int l = p, r = p + 1;
        for (r -= r & -r; l > r; l -= l & -l) s -= data[l];
        return s;
    }
    void set(int p, T x) {
        assert(0 <= p && p < _n);
        add(p, x - get(p));
    }
    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        return sum(r) - sum(l);
    }
    // 非負要素前提: sum(0, r+1) >= w となる最小の r (存在しなければ _n)
    int lower_bound(T w) const {
        if (w <= 0) return 0;
        int x = 0;
        int k = 1;
        while (k <= _n / 2) k <<= 1;
        for (; k > 0; k >>= 1) {
            if (x + k <= _n && data[x + k] < w) {
                w -= data[x + k];
                x += k;
            }
        }
        return x;
    }
    // 非負要素前提: sum(l, r+1) >= w となる最小の r (l <= r < _n, 存在しなければ _n)
    int lower_bound(int l, T w) const {
        assert(0 <= l && l <= _n);
        if (w <= 0) return l;
        return lower_bound(sum(l) + w);
    }
  private:
    int _n;
    std::vector<T> data;
    T sum(int r) const {
        T s = 0;
        for (; r > 0; r -= r & -r) s += data[r];
        return s;
    }
};
}
template <typename T> using fenwick_tree = atcoder::fenwick_tree<T>;

int main(){
    ll n,k; cin >> n >> k;
    vector<ll> A(n+1); for(ll i = 1; i <= n; i++) cin >> A[i];
    vector<ll> S = A; sumvec(S);
    ll past = -1, future = inf;
    while(future - past > 1){
        ll hazama = (past + future)/2;
        vector<ll> T(n+1);
        vector<ll> I = {0};
        for(ll i = 1; i <= n; i++){
            T[i] = S[i] - hazama*i;
            I.push_back(T[i]);
        }
        SORT(I);
        I.erase(unique(I.begin(), I.end()), I.end());
        auto get_id = [&](ll x){
            ll idx = lower_bound(I.begin(), I.end(), x) - I.begin();
            if(idx == ssize(I) || I[idx] != x) return (ll)-1;
            else return idx;
        };
        ll lim = I.size() + 10;
        fenwick_tree<ll> C(lim);
        ll cnt = 0;
        C.add(get_id(0),1);
        for(ll r = 1; r <= n; r++){
            ll id_r = get_id(T[r]);
            cnt += C.sum(id_r+1, lim);
            C.add(id_r,1);
        }
        // cout << hazama << ' ' << cnt << el;
        if(cnt < k) past = hazama;
        else future = hazama;
    }
    cout << past << el;
}