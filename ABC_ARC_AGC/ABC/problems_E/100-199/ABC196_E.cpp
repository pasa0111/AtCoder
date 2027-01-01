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
    ll n; cin >> n;
    vector<ll> A(n),T(n);
    rep(i,n) cin >> A[i] >> T[i];
    
    // [l,r]の数をfn-1(fn-2(...fidx()))に通すと?
    // x + hoge  or  huga(定数)
    // {l,r,p,q}  [l,r]の数はpx+qで返ってくる

    // set<tuple<ll,ll,ll,ll>> S;
    map<pair<ll,ll>,pair<ll,ll>> F;
    // S.insert({-INF,INF,1,0});
    F[{-INF,INF}] = {1,0};
    for(ll i = 0; i < n; i++){
        // set<tuple<ll,ll,ll,ll>> next_S;
        map<pair<ll,ll>,pair<ll,ll>> nextF;
        // cout << F << el;
        for(auto [range,f]:F){
            auto [l,r] = range;
            auto [p,q] = f;
            if(T[i] == 1){
                // next_S.insert({l,r,p,q+A[i]});
                nextF[{l,r}] = {p,q+A[i]};
            }
            else if(T[i] == 2){
                ll past = p*l + q;
                ll future = p*r + q;
                if(past < A[i] && A[i] <= future){
                    assert(p == 1);
                    ll hazama =  A[i]-q; // p*hazama + q = A[i]   hazama = (A[i]-q)/p
                    // next_S.insert({l,hazama-1,0,A[i]});
                    // next_S.insert({hazama,r,p,q});
                    nextF[{l,hazama-1}] = {0,A[i]};
                    nextF[{hazama,r}] = {p,q};
                }
                else {
                    if(future <= A[i]){
                        // next_S.insert({l,r,0,A[i]});
                        nextF[{l,r}] = {0,A[i]};
                    }
                    else{
                        // next_S.insert({l,r,p,q});
                        nextF[{l,r}] = {p,q};
                    }
                }
            }
            else {
                ll past = p*l + q;
                ll future = p*r + q;
                if(past < A[i] && A[i] <= future){
                    assert(p == 1);
                    ll hazama =  A[i]-q; // p*hazama + q = A[i]   hazama = (A[i]-q)/p
                    // next_S.insert({l,hazama-1,p,q});
                    // next_S.insert({hazama,r,0,A[i]});
                    nextF[{l,hazama-1}] = {p,q};
                    nextF[{hazama,r}] = {0,A[i]};
                }
                else {
                    if(future <= A[i]){
                        // next_S.insert({l,r,p,q});
                        nextF[{l,r}] = {p,q};
                    }
                    else{
                        // next_S.insert({l,r,0,A[i]});
                        nextF[{l,r}] = {0,A[i]};
                    }
                }
            }
        }
        // swap(S,next_S);
        swap(F,nextF);
    }
    // cout << S << el;

    // cout << F << el;
    ll q; cin >> q;
    while(q--){
        ll x; cin >> x;
        auto it = F.lower_bound({x,-INF});
        if(it == F.end()) it--;
        auto [range,f] = *it;
        auto [l,r] = range;
        auto [p,q] = f;
        if(l <= x){
            assert(x <= r);
            cout << p*x + q << el;
        }
        else {
            it--;
            auto [range2,f2] = *it;
            auto [l2,r2] = range2;
            auto [p2,q2] = f2;
            assert(l2 <= x && x <= r2);
            cout << p2*x + q2 << el;
        }
    }
}