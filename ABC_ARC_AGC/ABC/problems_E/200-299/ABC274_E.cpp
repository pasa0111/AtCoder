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

template <typename T, typename U> auto sqabs(const pair<T, U> &a){return square(a.first) + square(a.second);}
template <typename T, typename U> pair<T, U> operator+(const pair<T, U> &a, const pair<T, U> &b){return {a.first + b.first, a.second + b.second};}
template <typename T, typename U> pair<T, U> operator-(const pair<T, U> &a, const pair<T, U> &b){return {a.first - b.first, a.second - b.second};}
pair<ll,ll> dirvec(pair<ll,ll> a, pair<ll,ll> b){ll dx = a.first - b.first, dy = a.second - b.second; if(dx == 0 && dy == 0) return {0, 0}; else if(dx == 0) return {0, 1}; else if(dy == 0) return {1, 0}; if(dx < 0) dx = -dx, dy = -dy; ll g = gcd(dx, abs(dy)); return {dx / g, dy / g};}

int main(){
    ll n,m; cin >> n >> m;
    const ll k = n+m+1;
    vector<pair<ll,ll>> P(k);
    P[0] = pair(0,0);
    rep(i,n) cin >> P[1+i];
    rep(i,m) cin >> P[1+n+i];
    auto dp = make_vector(1LL<<k,k,(ld)INF);
    dp[1][0] = 0;
    ld ans = INF;
    rep(info,1LL<<k){
        for(ll i = 0; i < k; i++){
            if(((info>>i)&1) == 0) continue;
            ll cnt = 0;
            for(ll p = n+1; p < k; p++) if(((info>>p)&1) == 1) cnt++;

            bool back = true;
            for(ll j = 0; j < n+1; j++) if(((info>>j)&1) == 0) back = false;
            if(back) chmin(ans, dp[info][i]+sqrtl(sqabs(P[i]))*(1LL<<(m-cnt)));

            for(ll j = 0; j < k; j++){
                if(((info>>j)&1) == 1) continue;
                ll next_info = (info | (1LL<<j));
                ld dist = sqrtl(sqabs(P[i]-P[j]))*(1LL<<(m-cnt));
                chmin(dp[next_info][j],dp[info][i]+dist);
            }
        }
    }
    cout << ans/(1LL<<m) << el;
}