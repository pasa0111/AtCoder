// my library: https://github.com/pasa0111/AtCoder/blob/main/.vscode/cpp.code-snippets
#include <bits/stdc++.h> /*  ^__________^  */
using namespace std; using ll = long long; using ull = unsigned long long; using ld = long double; inline constexpr char el = '\n'; inline constexpr ll inf = 1000001001, INF = 4000000000000000000, DX[8] = {-1,1,0,0,-1,-1,1,1}, DY[8] = {0,0,-1,1,-1,1,-1,1};
#define rep(i,n) for(ll i = 0; i < (ll)(n); i++)
template <class T,class U> ostream &operator<<(ostream &os,const pair<T,U> &p); template <ranges::range R> requires(!is_convertible_v<R, string_view>) ostream &operator<<(ostream &os, const R &a) {os << "{"; bool f = 1; for (const auto &x:a) {if (!f) os << ","; f = 0; os << x;} return os << "}";} template <class T,class U> ostream &operator<<(ostream &os,const pair<T,U> &p){os << "(" << p.first << ", " << p.second << ")"; return os;} ll popcnt(ull x){return popcount(x);}
template <class T,class U> istream &operator>>(istream &is, pair<T,U> &p){is >> p.first >> p.second; return is;} auto& vecin(auto& a){for(auto& x:a) cin >> x; return a;} auto make_vector(size_t a, auto b){return vector(a,b);} auto make_vector(size_t a, auto... ts){return vector(a, make_vector(ts...));} auto& SORT(auto& a){ranges::sort(a); return a;} auto& RSORT(auto& a){sort(a.rbegin(), a.rend()); return a;} auto& REVERSE(auto& a){ranges::reverse(a); return a;}
template <class T> using PLqueue=priority_queue<T>; template <class T> using PGqueue=priority_queue<T,vector<T>,greater<T>>; auto& sumvec(auto& a){rep(i,ssize(a)-1) a[i+1] += a[i]; return a;} bool chmax(auto& a, auto b){return a < b && (a = b, 1);} bool chmin(auto& a, auto b){return a > b && (a = b, 1);} auto square(auto a){return a * a;} struct set_stage{set_stage(){ios::sync_with_stdio(false); cin.tie(nullptr); cout << fixed << setprecision(20);}}set_stage_0w0;
void yesno(bool b){
    cout << (b ? "Yes" : "No") << el;
}

int main(){
    ll n,m; cin >> n >> m;
    vector<vector<ll>> G(n);
    rep(i,m){
        ll a,b; cin >> a >> b; a--,b--;
        G[a].push_back(b);
        G[b].push_back(a);
    }
    ll k; cin >> k;
    vector<ll> C(k); vecin(C); rep(i,k) C[i]--;
    auto D = make_vector(k,k,INF);
    for(ll i = 0; i < k; i++){
        queue<ll> Q;
        Q.push(C[i]);
        vector<ll> dist(n,INF);
        dist[C[i]] = 0;
        while(!Q.empty()){
            ll now = Q.front(); Q.pop();
            for(ll to:G[now]){
                if(chmin(dist[to],dist[now]+1)) Q.push(to);
            }
        }
        for(ll j = 0; j < k; j++){
            D[i][j] = dist[C[j]];
        }
    }

    auto dp = make_vector(1LL<<k,k,INF);
    for(ll i = 0; i < k; i++) dp[1LL<<i][i] = 1;
    for(ll info = 1; info < (1LL<<k); info++){
        for(ll i = 0; i < k; i++){
            if(((info>>i)&1) == 0) continue;
            for(ll j = 0; j < k; j++){
                chmin(dp[info|(1LL<<j)][j],dp[info][i]+D[i][j]);
            }
        }
    }
    ll ans = INF;
    for(ll i = 0; i < k; i++) chmin(ans,dp[(1LL<<k)-1][i]);
    if(ans == INF) ans = -1;
    cout << ans << el;
}