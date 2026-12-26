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

/*

毎回燃料を補給しても頂点n-1に行けなかったらどうやっても無理
補給回数 = 0,1,...,n-1

*/

int main(){
    ll n,m,l; cin >> n >> m >> l;
    vector<vector<pair<ll,ll>>> G(n);
    rep(i,m){
        ll a,b,c; cin >> a >> b >> c; a--,b--;
        G[a].push_back(pair(b,c));
        G[b].push_back(pair(a,c));
    }
    auto ans = make_vector(n,n,inf);
    for(ll s = 0; s < n; s++){
        PLqueue<pair<ll,ll>> Q; // 燃料,場所
        Q.push(pair(l,s));
        vector<ll> mx(n,-INF);
        unordered_set<ll> T;
        mx[s] = l;
        for(ll cnt = 0; cnt <= n; cnt++){
            T.clear();
            while(!Q.empty()){
                auto [gas,now] = Q.top(); Q.pop();
                if(gas < mx[now]) continue;
                for(auto [to,c]:G[now]){
                    if(gas < c) continue;
                    if(chmax(mx[to],gas-c)){
                        Q.push(pair(gas-c,to));
                        T.insert(to);
                    }
                }
            }
            for(ll t:T){
                ans[s][t] = cnt;
                mx[t] = l;
                Q.push(pair(l,t));
            }
        }
    }
    for(ll i = 0; i < n; i++)for(ll j = 0; j < n; j++) if(ans[i][j] == inf) ans[i][j] = -1;

    ll q; cin >> q;
    while(q--){
        ll a,b; cin >> a >> b; a--,b--;
        cout << ans[a][b] << el;
    }
}