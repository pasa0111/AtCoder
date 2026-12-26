// my library: https://github.com/pasa0111/AtCoder/blob/main/.vscode/cpp.code-snippets
#include <bits/stdc++.h> /*  ^__________^  */
using namespace std; using ll = long long; using ull = unsigned long long; using ld = long double; constexpr char el = '\n'; [[maybe_unused]] constexpr ll inf = 1000001001; [[maybe_unused]] constexpr ll INF = 4000000000000000000; [[maybe_unused]] constexpr ll DX[8] = {-1,1,0,0,-1,-1,1,1}; [[maybe_unused]] constexpr ll DY[8] = {0,0,-1,1,-1,1,-1,1};
#define rep(i,n) for(ll i = 0; i < (ll)(n); i++)
template <typename T> vector<T> make_vector(size_t a, T b) {return vector<T>(a, b); } template <typename... Ts> auto make_vector(size_t a, Ts... ts) {return vector(a,make_vector(ts...));} template <typename T,typename U> ostream &operator<<(ostream &os,const pair<T,U> &p); template <ranges::range R> requires(!is_convertible_v<R, string_view>) ostream &operator<<(ostream &os, const R &a) {os << "{"; bool f = 1; for (const auto &x:a) {if (!f) os << ","; f = 0; os << x;} return os << "}";} template <typename T,typename U> ostream &operator<<(ostream &os,const pair<T,U> &p){os << "(" << p.first << ", " << p.second << ")"; return os;} template <typename T, typename U> istream &operator>>(istream &is, pair<T, U> &p){is >> p.first >> p.second; return is;} template <typename T> T &SORT(T &a){sort(a.begin(),a.end()); return a;}
template <typename T> T &RSORT(T &a){sort(a.rbegin(), a.rend()); return a;} template <typename T> T &REVERSE(T &a){reverse(a.begin(), a.end()); return a;} template <typename T> T& vecin(T& a){for(auto& x:a) cin >> x; return a;} template <typename T> using PLqueue=priority_queue<T>; template <typename T> using PGqueue=priority_queue<T,vector<T>,greater<T>>; template <typename T> T &sumvec(T &a){for(size_t i = 1; i < a.size(); i++) a[i] += a[i-1]; return a;} template <typename T,typename U> bool chmax(T& a, U b){if(a < b){a = b; return true;} return false;} template <typename T,typename U> bool chmin(T& a, U b){if(a > b){a = b; return true;} return false;} struct set_stage{set_stage(){ios::sync_with_stdio(false); cin.tie(nullptr); cout << fixed << setprecision(20);}}set_stage_0w0; template <typename T> T square(T a){return a*a;}
template <typename T, typename U> auto sqabs(const pair<T,U>& a){return square(a.first) + square(a.second);} template <typename T, typename U> pair<T, U> operator+(const pair<T, U> &a, const pair<T, U> &b) {return {a.first+b.first, a.second+b.second};} template <typename T, typename U> pair<T, U> operator-(const pair<T, U> &a, const pair<T, U> &b){return {a.first - b.first, a.second - b.second};} template <typename T> auto intpow(T a, ll b){using Ret = std::conditional_t<std::is_integral_v<T> && (sizeof(T) < sizeof(ll)), ll, T>; assert(b >= 0); Ret res = 1; Ret base = a; while(b){if(b & 1) res *= base; b >>= 1; if(!b)break; base *= base;} return res;} ll intpow(ll a,ll b,ll c){assert(b >= 0 && c > 0); ll res = 1%c, base = (a%c+c)%c; while(b){if(b & 1) res = (res*base)%c; b >>= 1; if(!b) break; base = (base*base)%c;} return res;}
void yesno(bool b){
    cout << (b ? "Yes" : "No") << el;
}

namespace atcoder {
#ifndef PAS4_INTERNAL_CEIL_POW2
  #define PAS4_INTERNAL_CEIL_POW2
  namespace internal {
    int ceil_pow2(int n) {
        int x = 0;
        while ((1U << x) < (unsigned int)(n)) x++;
        return x;
    }
  }
#endif
template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S), F (*composition)(F, F), F (*id)()> struct lazy_segtree {
  public:
    lazy_segtree() : lazy_segtree(0) {}
    explicit lazy_segtree(int n) : lazy_segtree(std::vector<S>(n, e())) {}
    explicit lazy_segtree(const std::vector<S>& v) : _n(int(v.size())) {
        log = internal::ceil_pow2(_n);
        size = 1 << log;
        d = std::vector<S>(2 * size, e());
        lz = std::vector<F>(size, id());
        for (int i = 0; i < _n; i++) d[size + i] = v[i];
        for (int i = size - 1; i >= 1; i--) update(i);
    }
    void set(int p, S x) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        d[p] = x;
        for (int i = 1; i <= log; i++) update(p >> i);
    }
    S get(int p) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        return d[p];
    }
    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return e();
        l += size; r += size;
        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        S sml = e(), smr = e();
        while (l < r) {
            if (l & 1) sml = op(sml, d[l++]);
            if (r & 1) smr = op(d[--r], smr);
            l >>= 1; r >>= 1;
        }
        return op(sml, smr);
    }
    S all_prod() { return d[1]; }
    void assign(S val) {
        for (int i = 0; i < size; i++) {
            d[size + i] = (i < _n) ? val : e();
            lz[i] = id();
        }
        for (int i = size - 1; i >= 1; i--) update(i);
    }
    void assign(const std::vector<S>& v) {
        assert(int(v.size()) == _n);
        for (int i = 0; i < size; i++) {
            d[size + i] = (i < _n) ? v[i] : e();
            lz[i] = id();
        }
        for (int i = size - 1; i >= 1; i--) update(i);
    }
    void reset() {
        std::fill(d.begin(), d.end(), e());
        std::fill(lz.begin(), lz.end(), id());
    }
    void apply(int p, F f) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        d[p] = mapping(f, d[p]);
        for (int i = 1; i <= log; i++) update(p >> i);
    }
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return;
        l += size; r += size;
        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        {
            int l2 = l, r2 = r;
            while (l < r) {
                if (l & 1) all_apply(l++, f);
                if (r & 1) all_apply(--r, f);
                l >>= 1; r >>= 1;
            }
            l = l2; r = r2;
        }
        for (int i = 1; i <= log; i++) {
            if (((l >> i) << i) != l) update(l >> i);
            if (((r >> i) << i) != r) update((r - 1) >> i);
        }
    }
    template <class G> int max_right(int l, G g) {
        assert(0 <= l && l <= _n);
        assert(g(e()));
        if (l == _n) return _n;
        l += size;
        for (int i = log; i >= 1; i--) push(l >> i);
        S sm = e();
        do {
            while (l % 2 == 0) l >>= 1;
            if (!g(op(sm, d[l]))) {
                while (l < size) {
                    push(l);
                    l = (2 * l);
                    if (g(op(sm, d[l]))) { sm = op(sm, d[l]); l++; }
                }
                return l - size;
            }
            sm = op(sm, d[l]);
            l++;
        } while ((l & -l) != l);
        return _n;
    }
    template <class G> int min_left(int r, G g) {
        assert(0 <= r && r <= _n);
        assert(g(e()));
        if (r == 0) return 0;
        r += size;
        for (int i = log; i >= 1; i--) push((r - 1) >> i);
        S sm = e();
        do {
            r--;
            while (r > 1 && (r % 2)) r >>= 1;
            if (!g(op(d[r], sm))) {
                while (r < size) {
                    push(r);
                    r = (2 * r + 1);
                    if (g(op(d[r], sm))) { sm = op(d[r], sm); r--; }
                }
                return r + 1 - size;
            }
            sm = op(d[r], sm);
        } while ((r & -r) != r);
        return 0;
    }
  private:
    int _n, size, log;
    std::vector<S> d;
    std::vector<F> lz;
    void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
    void all_apply(int k, F f) {
        d[k] = mapping(f, d[k]);
        if (k < size) lz[k] = composition(f, lz[k]);
    }
    void push(int k) {
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = id();
    }
};
}
using namespace atcoder;
struct segtype{
    ll min;
    ll idx;
};
segtype op(segtype a, segtype b){
    if(a.min < b.min) return a;
    else if(a.min > b.min) return b;
    else if(a.idx < b.idx) return a;
    else return b;
}
segtype e(){return {INF,INF};} // op(x,e) = x
using F = ll;
F id(){return 0;}  // f(x) = x
segtype mapping(F f, segtype x){  // f(x) = ?
    if(f == id()) return x;
    else return {x.min + f, x.idx};
}
F composition(F f, F g){  // fog = ?
    if(f == id()) return g;
    else return f+g;
}

// lazy_segtree<segtype,op,e,F,mapping,composition,id> seg(n) 初期化 (vector でもok)
// set(i,x) i番目の要素をxに書き換え
// get(i) i番目の要素を取得
// prod(l,r) [l,r)をopで計算
// all_prod() [0,n)をopで計算
// apply(i,f) i番目の要素にfを作用
// apply(l,r,f) [l,r)の要素にfを作用
// assign(x) すべての要素をxにする
// assign(vec) 要素をvecで置き換える
// reset() すべての要素を単位元e()に初期化する

int main(){
    ll n,k; cin >> n >> k;
    lazy_segtree<segtype,op,e,F,mapping,composition,id> A(n+10);
    ll sum = 0;
    rep(i,n){
        ll a; cin >> a;
        sum += a;
        A.set(i,{a,i});
    }
    if(k == 1){
        cout << sum << el;
        return 0;
    }
    ll ans = 0;
    for(ll i = 0; i < n; i++){
        ll r = min(n+9,i+k);
        while(A.get(i).min > 0){
            auto [mn,idx] = A.prod(i,r);
            if(idx == i){
                // auto [mn2,idx2] = A.prod(i+1,r);
                // if(mn2 > mn) A.apply(i,r,-mn);
                // else {
                    ll p = i;
                    while(p < n && p < i+k && A.get(p).min == mn) p++;
                    A.apply(i,p,-mn);
                    if(p < r){
                        auto [mn2,idx2] = A.prod(p,r);
                        if(mn2 == mn) A.apply(p,idx2,-mn);
                        else A.apply(p,r,-mn);
                    }
                    // A.apply(i,p,-mn);
                // }
                // A.apply(i,i+1,-mn);
                ans += mn;
                break;
            }
            auto [mn2,idx2] = A.prod(i,idx);
            ll d = mn2-mn;
            A.apply(i,idx,-d);
            ans += d;
        }
    }
    cout << ans << el;
}