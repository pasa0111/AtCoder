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

int main(){
    ll h,w,n; cin >> h >> w >> n;
    vector<tuple<ll,ll,ll,ll>> V(n);
    rep(i,n){
        ll r,c,a; cin >> r >> c >> a; r--,c--;
        V[i] = {a,r,c,i};
    }
    RSORT(V);
    vector<ll> mxR(h,-1),mxC(w,-1);
    ll past = 0;
    vector<ll> ans(n);
    while(past < n){
        ll future = past+1;
        while(future < n && get<0>(V[past]) == get<0>(V[future])) future++;
        for(ll i = past; i < future; i++){
            auto [a,r,c,idx] = V[i];
            ans[idx] = max(mxR[r],mxC[c])+1;
        }
        for(ll i = past; i < future; i++){
            auto [a,r,c,idx] = V[i];
            chmax(mxR[r],ans[idx]);
            chmax(mxC[c],ans[idx]);
        }
        past = future;
    }
    for(ll i = 0; i < n; i++) cout << ans[i] << el;
}