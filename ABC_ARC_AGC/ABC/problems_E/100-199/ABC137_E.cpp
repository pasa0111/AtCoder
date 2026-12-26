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

/*

移動するたびにpコイン引かれるとみなす

i --> n-1 のルートが存在し、i --> ... -->  i のループでコインを増やせるようなiがあればスコアを無限に増やせる
sccして同じグループ内をくねくねしてみる

*/

namespace atcoder{
struct scc_graph {
    int _n;
    std::vector<std::pair<int, int>> edges;

    explicit scc_graph(int n = 0) : _n(n) {}

    void add_edge(int from, int to) {
        assert(0 <= from && from < _n);
        assert(0 <= to && to < _n);
        edges.push_back({from, to});
    }

    std::vector<std::vector<int>> scc() {
        std::vector<int> start(_n + 1);
        for (const auto& e : edges) start[e.first + 1]++;
        for (int i = 1; i <= _n; i++) start[i] += start[i - 1];
        std::vector<int> elist(edges.size());
        for (const auto& e : edges) elist[start[e.first]++] = e.second;
        for (int i = _n; i > 0; i--) start[i] = start[i - 1];
        start[0] = 0;

        int now_ord = 0, group_num = 0;
        std::vector<int> low(_n), ord(_n, -1), ids(_n);
        std::vector<int> node_stack;
        node_stack.reserve(_n);

        auto dfs = [&](auto& self, int v) -> void {
            low[v] = ord[v] = now_ord++;
            node_stack.push_back(v);
            for (int i = start[v]; i < start[v + 1]; i++) {
                int to = elist[i];
                if (ord[to] == -1) {
                    self(self, to);
                    low[v] = std::min(low[v], low[to]);
                } else {
                    low[v] = std::min(low[v], ord[to]);
                }
            }
            if (low[v] == ord[v]) {
                while (true) {
                    int u = node_stack.back();
                    node_stack.pop_back();
                    ord[u] = _n;
                    ids[u] = group_num;
                    if (u == v) break;
                }
                group_num++;
            }
        };

        for (int i = 0; i < _n; i++) {
            if (ord[i] == -1) dfs(dfs, i);
        }

        for (auto& x : ids) x = group_num - 1 - x;
        std::vector<int> counts(group_num);
        for (auto x : ids) counts[x]++;
        std::vector<std::vector<int>> groups(group_num);
        for (int i = 0; i < group_num; i++) groups[i].reserve(counts[i]);
        for (int i = 0; i < _n; i++) groups[ids[i]].push_back(i);
        
        return groups;
    }
};
}

using scc_graph = atcoder::scc_graph;
// scc_graph G(n)
// add_edge(from, to) 辺 from -> to の追加
// scc() dag化 グループごとの頂点をまとめたvector<vector<int>>が返ってくる

int main(){
    ll n,m,p; cin >> n >> m >> p;
    vector<vector<pair<ll,ll>>> G(n), R(n);
    scc_graph sccG(n);
    rep(i,m){
        ll a,b,c; cin >> a >> b >> c; a--,b--;
        c -= p;
        G[a].push_back(pair(b,c));
        R[b].push_back(pair(a,c));
        sccG.add_edge(a,b);
    }
    auto H = sccG.scc();

    vector<bool> to_n(n,false), from_1(n,false);
    from_1[0] = true;
    queue<ll> Q; Q.push(0);
    while(!Q.empty()){
        ll now = Q.front(); Q.pop();
        for(auto [to,c]:G[now]){
            if(from_1[to]) continue;
            from_1[to] = true;
            Q.push(to);
        }
    }
    to_n[n-1] = true;
    Q.push(n-1);
    while(!Q.empty()){
        ll now = Q.front(); Q.pop();
        for(auto [from,c]:R[now]){
            if(to_n[from]) continue;
            to_n[from] = true;
            Q.push(from);
        }
    }

    vector<bool> V(n,false);
    vector<ll> mx(n);
    for(auto group:H){
        ll s = group[0];
        if(!from_1[s] || !to_n[s]) continue;
        for(ll v:group){
            V[v] = true;
            mx[v] = -INF;
        }
        mx[s] = 0;
        Q.push(s);
        while(!Q.empty() && mx[s] <= 0){
            ll now = Q.front(); Q.pop();
            for(auto [to,c]:G[now]){
                if(V[to] && chmax(mx[to],mx[now]+c)) Q.push(to);
            }
        }
        Q = {};
        if(mx[s] > 0){
            cout << -1 << el;
            return 0;
        }
        for(ll v:group) V[v] = false;
    }
    
    mx.assign(n,-INF);
    mx[0] = 0;
    Q.push(0);
    while(!Q.empty()){
        ll now = Q.front(); Q.pop();
        for(auto [to,c]:G[now]){
            if(!to_n[to]) continue;
            if(chmax(mx[to],mx[now]+c)) Q.push(to);
        }
    }
    cout << max(0LL,mx[n-1]) << el;
}