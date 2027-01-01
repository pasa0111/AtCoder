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

/*

安い順にしてみる
一番安いやつをできるだけ使ってみる
0 - A[0] - 2A[0] - 3A[0] - ... - 0
kA[0] % n == 0
k = n/gcd(n,A[0])

0 - A[0] - ... - (k-1)A[0]
1 - 1+A[0] - ... - 1+(k-1)A[0]
...
g-1 - ... - g-1+(k-1)A[0]

コスト = c*(k-1)*g

--> n = g の同じ問題になった?

*/

int main(){
    ll n,m; cin >> n >> m;
    vector<pair<ll,ll>> V(m);
    rep(i,m) cin >> V[i].second >> V[i].first;
    SORT(V);
    ll ans = 0;
    for(auto [c,a]:V){
        ll g = gcd(n,a);
        ll k = n/g;
        ans += c*g*(k-1);
        n = g;
    }
    if(n != 1) cout << -1 << el;
    else cout << ans << el;
}