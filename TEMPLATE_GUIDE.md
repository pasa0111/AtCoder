# 競プロ用 C++ テンプレート解説ガイド (`template.cpp` / `temp`)

`.vscode/cpp.code-snippets` の `temp` スニペット（`template.cpp`）に含まれている型エイリアス・定数・マクロ・便利関数・演算子オーバーロードのリファレンスです。

---

## 早見表（チートシート）

| カテゴリ | 名前 | 概要 |
| :--- | :--- | :--- |
| **型・定数** | `ll`, `ull`, `ld` | `long long`, `unsigned long long`, `long double` の短縮名 |
| | `el` | 改行文字 `'\n'` |
| | `inf` / `INF` | `int` 用の無限大 / `ll` 用の無限大 |
| | `DX[8]`, `DY[8]` | グリッド探索用の8方向移動ベクトル（先頭4つが上下左右） |
| **マクロ・型** | `rep(i, n)` | `0` から `n - 1` までのループ |
| | `PLqueue<T>` / `PGqueue<T>` | 最大値から出る `priority_queue` / 最小値から出る `priority_queue` |
| **入出力** | `set_stage` | `cin`/`cout` の高速化＆小数出力20桁指定 |
| | `vecin(a)` | `vector` や `array` の全要素を一括入力 |
| | `cout << vec` | 配列・集合の中身を `{a,b,c}` 形式で出力 |
| | `yesno(b)` | `true` なら `"Yes"`、`false` なら `"No"` を出力 |
| **配列** | `make_vector(...)` | 多次元 `vector` を任意の初期値で生成 |
| | `SORT(a)` / `RSORT(a)` | 昇順ソート / 降順ソート |
| | `REVERSE(a)` | 配列や文字列を反転 |
| | `sumvec(a)` | 1次元配列を **in-place で累積和** に変換 |
| **比較更新** | `chmax(a, b)` / `chmin(a, b)` | 最大値 / 最小値の更新 |
| **数学・ビット** | `square(a)` | $a^2$ を返す |
| | `popcnt(x)` | 2進表記で立っているビットの個数を返す |
| **`pair`・`tuple` 関連** | `cin >> p` | `pair` の直接入力 |
| | `cout << p` / `cout << t` | `pair`・`tuple` を `(a,b,...)` 形式で出力 |

---

## 1. 型エイリアス・定数・マクロ・キュー

### 基本の型と定数
```cpp
using ll = long long;
using ull = unsigned long long;
using ld = long double;
inline constexpr char el = '\n';
inline constexpr ll inf = 1000001001, INF = 4000000000000000000;
```
- **`ll`, `ull`, `ld`, `el`**: コードの書きやすさのために置き換えます。
- **`inf` と `INF`**: `inf` は約 $10^9$、`INF` は $4 \times 10^{18}$ です。計算過程で `inf` 同士や `INF` 同士の足し算が発生してもオーバーフローしない値に設定しています。
- **`inline constexpr`**: C++17 のインライン変数にすることで、ファイル内で使われていなくても未使用警告を出さずにコンパイル時定数として利用できます。

**使用例**
```cpp
vector<ll> dist(n, INF);
cout << ans << el;
```
<br>
<br>

### グリッド移動用の方向配列 `DX`, `DY`
```cpp
inline constexpr ll DX[8] = {-1, 1, 0, 0, -1, -1,  1, 1};
inline constexpr ll DY[8] = { 0, 0,-1, 1, -1,  1, -1, 1};
```

グリッドの隣接するマスに移動するときに使用します。前半の4つで上下左右、全体で8近傍のマスにアクセスできます。

**使用例**
```cpp
rep(k, 4) {
    ll nx = x + DX[k], ny = y + DY[k];
    if (nx < 0 || h <= nx || ny < 0 || w <= ny) continue;
    // (nx, ny) への遷移
}
```
<br>
<br>

### ループマクロ `rep` と優先度付きキュー `PLqueue` / `PGqueue`
```cpp
#define rep(i,n) for(ll i = 0; i < (ll)(n); i++)
template <class T> using PLqueue = priority_queue<T>;
template <class T> using PGqueue = priority_queue<T, vector<T>, greater<T>>;
```
- **`rep(i, n)`**：$0 \leq i \leq n-1$ の範囲で $i$ を `ll` 型でループします。
- **`PLqueue<T>`** (`less<T>`)：**大きい順**に取り出す優先度付きキューです。
- **`PGqueue<T>`** (`greater<T>`)：**小さい順**に取り出す優先度付きキューです。長い宣言を書かなくて済みます。

**使用例**
```cpp
PLqueue<ll> max_q;              // 大きい値から出る
PGqueue<pair<ll, ll>> min_q;    // (距離, 頂点) を小さい順に取り出す（ダイクストラ法など）
rep(i, n) max_q.push(A[i]);
```
<br>
<br>
<br>

---

## 2. 自動初期設定・入出力ヘルパー

### `set_stage`（自動実行される高速化＆小数設定）
```cpp
struct set_stage {
    set_stage() {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);
        cout << fixed << setprecision(20);
    }
} set_stage_0w0;
```
`cin`, `cout` の高速化、小数点以下20桁の出力の設定を行います。グローバル変数 `set_stage_0w0` のコンストラクタとして `main()` が始まる前に自動で実行されます。

**使用例**
```cpp
// main() 内で設定を書かなくても、そのまま小数点以下20桁で出力される
ld ans = 1.0L / 3.0L;
cout << ans << el; // 0.33333333333333333334
```

<br>
<br>

### `vecin(a)`（コンテナの一括入力）
```cpp
auto& vecin(auto& a) {
    for (auto& x : a) cin >> x;
    return a;
}
```
配列の要素を一括で入力し、その参照を返します。`vector` だけでなく `array` や `deque` にも使えます。

**使用例**
```cpp
vector<ll> A(n); vecin(A);
array<ll, 3> B; vecin(B);
deque<ll> D(n); vecin(D);
```

<br>
<br>

### コンテナの出力 `operator<<`
```cpp
template <ranges::range R>
requires(!is_convertible_v<R, string_view>)
ostream &operator<<(ostream &os, const R &a) {
    os << "{";
    bool f = 1;
    for (const auto &x : a) {
        if (!f) os << ",";
        f = 0;
        os << x;
    }
    return os << "}";
}
```
- `.begin()` と `.end()` を持つコンテナの要素 $x_1, x_2, \dots$ を `{x1,x2,...}` の形式で出力します（`string` は除外されているため通常通り出力されます）。
- [後述](#pair-と-tuple-の入出力-operator-operator)する `pair`・`tuple` の出力と合わせると、`map` や `vector<tuple<...>>` などのネストしたコンテナもそのまま出力できます。

**使用例**
```cpp
cout << A << el;   // vector や set は "{1,2,3}" の形式で出力
cout << M << el;   // map は "{(key,value),...}" の形式で出力
```

<br>
<br>

### `yesno(b)`（判定結果の出力）
```cpp
void yesno(bool b) {
    cout << (b ? "Yes" : "No") << el;
}
```
渡した条件式 `b` が `true` なら `"Yes"`、`false` なら `"No"` を改行付きで出力します。

**使用例**
```cpp
// 問題: 整数 x, y が与えられるので x+y <= 10 かつ xy <= 20 であるか判定してください。
int x, y;
cin >> x >> y;
yesno(x + y <= 10 && x * y <= 20);
```

<br>
<br>
<br>

---

## 3. 配列操作関数

### `make_vector`（多次元 `vector` 生成）
```cpp
auto make_vector(size_t a, auto b) {
    return vector(a, b);
}
auto make_vector(size_t a, auto... ts) {
    return vector(a, make_vector(ts...));
}
```
`vector<vector<vector<ll>>> dp(n+1, vector<vector<ll>>(x+1, vector<ll>(2, INF)));` のような長い宣言を書かずに `vector` を生成できます。
- **注意**: 一番最後の引数の型が要素の型になります。0 で初期化された `ll` 配列を生成するときは最後の引数を `0LL` や `ll(0)` にしてください（`0` だと `int` 配列になります）。

**使用例**
```cpp
auto dist = make_vector(h, w, INF);      // h × w を INF で初期化
auto dp = make_vector(n, m, 2, mint(0)); // n × m × 2 の mint 型配列
```
<br>
<br>

### `SORT(a)` / `RSORT(a)` / `REVERSE(a)`
```cpp
auto& SORT(auto& a) { ranges::sort(a); return a; }
auto& RSORT(auto& a) { sort(a.rbegin(), a.rend()); return a; }
auto& REVERSE(auto& a) { ranges::reverse(a); return a; }
```
コンテナ全体を昇順ソート・降順ソート・反転します。`vector`, `array`, `string`, `deque` すべてに使え、自分自身の参照を返すため式の途中に直接書くこともできます。

**使用例**
```cpp
SORT(A);                  // 昇順ソート
RSORT(A);                 // 降順ソート
REVERSE(S);               // 文字列や配列の反転
if (SORT(A) == SORT(B)) { // ソートした結果をその場で比較
    ...
}
```

<br>
<br>

### `sumvec(a)`（in-place 累積和）
```cpp
auto& sumvec(auto& a) {
    rep(i, ssize(a) - 1) a[i + 1] += a[i];
    return a;
}
```
元の配列を直接書き換えて累積和に変換し、その参照を返します。`vector` や `array`、`deque` に使え、`A[i]` が $A_0 + A_1 + \dots + A_i$ になります（空配列でも安全です）。

**使用例**
```cpp
// 1次元累積和: 閉区間 [l, r] の和
sumvec(A);
ll s = A[r] - A[l - 1];
```

<br>
<br>
<br>

---

## 4. 比較・更新ヘルパー

### `chmax(a, b)` / `chmin(a, b)`
```cpp
bool chmax(auto& a, auto b) {
    return a < b && (a = b, 1);
}
bool chmin(auto& a, auto b) {
    return a > b && (a = b, 1);
}
```
`a` より `b` の方が大きければ（`chmin` なら小さければ）`a = b` に書き換えて `true` を返し、それ以外は `false` を返します。

**使用例**
```cpp
chmax(ans, score); // ans = max(ans, score)

// ダイクストラ法などで「最短距離が更新されたときだけキューに入れる」処理
if (chmin(dist[to], dist[v] + cost)) {
    que.emplace(dist[to], to);
}
```

<br>
<br>
<br>

---

## 5. 数学・ビット関数

### `square(a)`
```cpp
auto square(auto a) {
    return a * a;
}
```
- 引数 `a` の2乗（`a * a`）を返します。特に `a` が複雑な式であるときに同じ式を2回書かずに済み便利です。
- 引数の型のまま計算されるため、大きな整数を渡す場合は `ll` で渡してください（`int` のままだとオーバーフローする可能性があります）。

**使用例**
```cpp
ll d = square(x1 - x2); // x1, x2 が ll なら ll で安全に2乗される
```

<br>
<br>

### `popcnt(x)`
```cpp
ll popcnt(ull x) {
    return popcount(x);
}
```
- 引数 `x` を2進数で表したときに立っているビット（`1` の桁）の個数を `ll` 型で返します。
- C++20 標準の `std::popcount` は符号なし整数型専用ですが、引数を `ull` で受けるラッパーにすることで `int` や `ll` でもキャストなしでそのまま呼べます。

**使用例**
```cpp
cout << popcnt(13) << el; // 13 = (1101)_2 なので 3

// bit 全探索で選んだ要素数が k 個か判定する
rep(mask, 1LL << n) {
    if (popcnt(mask) != k) continue;
    ...
}
```

<br>
<br>
<br>

---

## 6. `pair`・`tuple` 型の入出力

### `pair` と `tuple` の入出力 `operator>>`, `operator<<`
```cpp
template <class T, class U> istream &operator>>(istream &is, pair<T, U> &p) {
    is >> p.first >> p.second;
    return is;
}
template <class T> requires requires { tuple_size<T>::value; } && (!ranges::range<T>)
ostream &operator<<(ostream &os, const T &t) {
    os << "(";
    bool f = 1;
    apply([&](const auto &...x) { ((os << (f ? "" : ",") << x, f = 0), ...); }, t);
    return os << ")";
}
```
- **入力 (`>>`)**: `pair` の `p.first` と `p.second` を順番に読み込みます。`vecin` と組み合わせることで、座標列や辺集合の入力が1行で書けます。
- **出力 (`<<`)**: `tuple_size` を持ち、かつ `ranges::range` でない型（＝`pair` と `tuple`）を `(a,b,...)` の形式で出力します。
  - `array` は `ranges::range` を満たすため、コンテナ出力側の `{a,b,...}` 形式で出力されます。
  - コンテナ出力と相互に呼び合えるため、`vector<tuple<...>>`・`tuple<vector<...>, pair<...>>`・`map<K, tuple<...>>` のようなネスト構造もそのまま出力できます。

**使用例**
```cpp
pair<ll, ll> p;
cin >> p;                              // 2つの値を直接 p に読み込む
cout << p << el;                       // "(x,y)"

vector<pair<ll, ll>> P(n);
vecin(P);                              // (x_i, y_i) を n 個まとめて一括入力

tuple<int, string, char> t = {1, "abc", 'x'};
cout << t << el;                       // "(1,abc,x)"
vector<tuple<int, string, char>> vt = {t};
cout << vt << el;                      // "{(1,abc,x)}"
```
