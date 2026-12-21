// my library: https://github.com/pasa0111/AtCoder/blob/main/.vscode/cpp.code-snippets
#include <bits/stdc++.h> /*  ^__________^  */
using namespace std; using ll = long long; using ull = unsigned long long; using ld = long double; constexpr char el = '\n'; [[maybe_unused]] constexpr ll inf = 1000001001; [[maybe_unused]] constexpr ll INF = 4000000000000000000; [[maybe_unused]] constexpr ll DX[8] = {-1,1,0,0,-1,-1,1,1}; [[maybe_unused]] constexpr ll DY[8] = {0,0,-1,1,-1,1,-1,1};
#define rep(i,n) for (ll i = 0; i < (ll)(n); i++)
template <typename T> vector<T> make_vector(size_t a, T b) {return vector<T>(a, b); } template <typename... Ts> auto make_vector(size_t a, Ts... ts) {return vector(a,make_vector(ts...));} template <typename T,typename U> ostream &operator<<(ostream &os,const pair<T,U> &p); template <ranges::range R> requires(!is_convertible_v<R, string_view>) ostream &operator<<(ostream &os, const R &a) {os << "{"; bool f = 1; for (const auto &x:a) {if (!f) os << ","; f = 0; os << x;} return os << "}";} template <typename T,typename U> ostream &operator<<(ostream &os,const pair<T,U> &p){os << "(" << p.first << ", " << p.second << ")"; return os;} template <typename T, typename U> istream &operator>>(istream &is, pair<T, U> &p){is >> p.first >> p.second; return is;} template <typename T> T &SORT(T &a){sort(a.begin(),a.end()); return a;}
template <typename T> T &RSORT(T &a){sort(a.rbegin(), a.rend()); return a;} template <typename T> T &REVERSE(T &a){reverse(a.begin(), a.end()); return a;} template <typename T> T& vecin(T& a){for(auto& x:a) cin >> x; return a;} template <typename T> using PLqueue=priority_queue<T>; template <typename T> using PGqueue=priority_queue<T,vector<T>,greater<T>>; template <typename T> T &sumvec(T &a){for(size_t i = 1; i < a.size(); i++) a[i] += a[i-1]; return a;} template <typename T,typename U> bool chmax(T& a, U b){if(a < b){a = b; return true;} return false;} template <typename T,typename U> bool chmin(T& a, U b){if(a > b){a = b; return true;} return false;} struct set_stage{set_stage(){ios::sync_with_stdio(false); cin.tie(nullptr); cout << fixed << setprecision(20);}}set_stage_0w0; template <typename T> T square(T a){return a*a;}
template <typename T, typename U> auto sqabs(const pair<T,U>& a){return square(a.first) + square(a.second);} template <typename T, typename U> pair<T, U> operator+(const pair<T, U> &a, const pair<T, U> &b) {return {a.first+b.first, a.second+b.second};} template <typename T, typename U> pair<T, U> operator-(const pair<T, U> &a, const pair<T, U> &b){return {a.first - b.first, a.second - b.second};} template <typename T> auto intpow(T a, ll b){using Ret = std::conditional_t<std::is_integral_v<T> && (sizeof(T) < sizeof(ll)), ll, T>; assert(b >= 0); Ret res = 1; Ret base = a; while(b){if(b & 1) res *= base; b >>= 1; if(!b)break; base *= base;} return res;} ll intpow(ll a,ll b,ll c){assert(b >= 0 && c > 0); ll res = 1%c, base = (a%c+c)%c; while(b){if(b & 1) res = (res*base)%c; b >>= 1; if(!b) break; base = (base*base)%c;} return res;}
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
    int lower_bound(int l, T w) const {
        assert(0 <= l && l <= _n);
        if (w <= 0) return l;
        return lower_bound(sum(l) + w);
    }
    void reset() { std::fill(data.begin(), data.end(), T{}); }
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
// fenwick_tree<ll> BIT(n) 初期化 (vector でもok)
// add(i,x) i番目の要素にxを加算
// get(i) i番目の要素を取得
// set(i,x) i番目の要素をxに書き換え
// sum(l,r) [l,r)の和を計算
// lower_bound(w) sum(0,r+1)>=w となる最小のr (なければn)
// lower_bound(l,w) sum(l,r+1)>=w となる最小のr (なければn)
// reset() すべての要素を0に初期化する O(N)

int main(){
    ll n,m; cin >> n >> m;
    vector<pair<ll,ll>> SL(n); vecin(SL);
    rep(i,n) SL[i].first--;
    sort(SL.begin(), SL.end(), [](pair<ll,ll> a, pair<ll,ll> b){
        return a.first+a.second < b.first+b.second;
    });
    vector<ll> I(2*n);
    for(ll i = 0; i < n; i++){
        auto [s,l] = SL[i];
        I[2*i] = s+m;
        I[2*i+1] = s+l;
    }
    SORT(I);
    I.erase(unique(I.begin(), I.end()), I.end());
    auto get_id = [&I](ll x){
        auto it = lower_bound(I.begin(), I.end(), x);
        assert(it != I.end() && *it == x);
        return it-I.begin();
    };
    ll lim = I.size()+10;
    fenwick_tree<ll> T(lim);
    for(auto [s,l]:SL) T.add(get_id(s+m),1);
    vector<pair<ll,ll>> S(n);
    rep(i,n) S[i] = pair(SL[i].first,i);
    SORT(S);
    ll idx = 0;
    ll ans = 0;
    for(auto [s,i]:S){
        while(idx < n && SL[idx].first+SL[idx].second < s){
            T.add(get_id(SL[idx].first+m),-1);
            idx++;
        }
        ans += T.sum(0,get_id(SL[i].first+SL[i].second)+1);
    }
    cout << ans << el;
}