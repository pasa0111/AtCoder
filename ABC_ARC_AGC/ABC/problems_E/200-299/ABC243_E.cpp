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

ll D[301][301];

int main(){
    ll n,m; cin >> n >> m;
    vector<tuple<ll,ll,ll>> E(m);
    rep(i,m){
        ll a,b,c; cin >> a >> b >> c; a--,b--;
        E[i] = {c,a,b};
    }
    SORT(E);
    for(ll i = 0; i < n; i++)for(ll j = 0; j < n; j++) D[i][j] = (i == j ? 0 : INF);
    ll ans = m;
    dsu uf(n);
    vector<vector<ll>> V(n);
    rep(i,n) V[i].push_back(i);
    for(auto [c,a,b]:E){
        if(D[a][b] > c){
            ans--;
            if(uf.same(a,b)){
                const auto& W = V[uf.leader(a)];
                vector<ll> L,R;
                for(ll w:W){
                    if(D[w][a]+c < D[w][b]) L.push_back(w);
                    if(c+D[b][w] < D[a][w]) R.push_back(w);
                }
                for(ll u:L){
                    ll base = D[u][a]+c;
                    for(ll v:R){
                        ll d = base+D[b][v];
                        if(d < D[u][v]) D[u][v] = D[v][u] = d;
                    }
                }
            }
            else {
                const auto& A = V[uf.leader(a)], B = V[uf.leader(b)];
                for(ll l:A)for(ll r:B){
                    ll d = min(D[l][r], D[l][a]+c+D[b][r]);
                    chmin(D[l][r],d);
                    chmin(D[r][l],d);
                }
                a = uf.leader(a), b = uf.leader(b);
                uf.merge(a,b);
                if(uf.leader(a) == a)for(ll r:B) V[a].push_back(r);
                else for(ll l:A) V[b].push_back(l);
            }
        }
    }
    cout << ans << el;
}