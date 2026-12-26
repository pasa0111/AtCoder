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

(l,r]   0 <= l < r <= n
(S[r]-S[l])%k == r-l
(k + S[r]%k - S[l]%k)%k == r-l

S[r]%k - S[l]%k == r-l      (S[r]%k >= S[l]%k)
k + S[r]%k - S[l]%k == r-l  (S[r]%k <  S[l]%k)

T[i] := S[i]%k - i

T[r] == T[l]      (S[r]%k >= S[l]%k)
T[r] + k == T[l]  (S[r]%k <  S[l]%k)



*/

int main(){
    ll n,k; cin >> n >> k;
    vector<ll> A(n+1); for(ll i = 1; i <= n; i++) cin >> A[i];
    vector S = A; sumvec(S);
    vector<ll> T(n+1);
    for(ll i = 0; i <= n; i++) T[i] = S[i]%k-i;
    vector<pair<ll,ll>> SS(n+1);
    for(ll i = 0; i <= n; i++) SS[i] = pair(S[i]%k,i);
    SORT(SS);
    vector<ll> I(2*(n+1));
    for(ll i = 0; i <= n; i++){
        I[2*i] = T[i];
        I[2*i+1] = T[i]+k;
    }
    SORT(I);
    I.erase(unique(I.begin(), I.end()), I.end());
    auto get_id = [&I](ll x){
        auto it = lower_bound(I.begin(), I.end(), x);
        assert(it != I.end() && *it == x);
        return it-I.begin();
    };
    ll lim = I.size()+10;
    vector<ll> M(lim);
    ll ans = 0;
    for(auto [s,idx]:SS){
        ll id = get_id(T[idx]);
        ans += M[id];
        M[id]++;
    }
    for(auto [s,idx]:SS){
        ll id = get_id(T[idx]);
        M[id]--;
        id = get_id(T[idx]+k);
        ans += M[id];
    }
    cout << ans << el;
}