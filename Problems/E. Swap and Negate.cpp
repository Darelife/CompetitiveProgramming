/*
██████╗  █████╗ ██████╗ ███████╗██╗     ██╗███████╗███████╗
██╔══██╗██╔══██╗██╔══██╗██╔════╝██║     ██║██╔════╝██╔════╝
██║  ██║███████║██████╔╝█████╗  ██║     ██║█████╗  █████╗
██║  ██║██╔══██║██╔══██╗██╔══╝  ██║     ██║██╔══╝  ██╔══╝
██████╔╝██║  ██║██║  ██║███████╗███████╗██║██║     ███████╗
╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚══════╝╚══════╝╚═╝╚═╝     ╚══════╝
*/

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#ifndef ONLINE_JUDGE
// CP_LOCAL_HOOKS_V1
// Protocol helpers are fixed infrastructure; only the two hooks near darelife()
// need editing.
struct GeneratedTests {
  vector<string> inputs;
  vector<string> answers;
};

GeneratedTests generate_testcases(mt19937_64 &rng);
optional<bool> validate(const string &input, const string &contestant_output);

namespace cp_local {
bool read_blob(string &value) {
  string length_text;
  if (!getline(cin, length_text))
    return false;

  size_t parsed = 0;
  unsigned long long length;
  try {
    length = stoull(length_text, &parsed);
  } catch (...) {
    return false;
  }
  if (parsed != length_text.size() || length > numeric_limits<size_t>::max())
    return false;

  value.resize(static_cast<size_t>(length));
  if (length == 0)
    return true;
  cin.read(value.data(), static_cast<streamsize>(length));
  return static_cast<unsigned long long>(cin.gcount()) == length;
}

void write_blob(const string &value) {
  cout << value.size() << '\n';
  cout.write(value.data(), static_cast<streamsize>(value.size()));
}

int32_t generate_mode(int32_t argc, char **argv) {
  uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();
  if (argc >= 3) {
    try {
      seed = stoull(argv[2]);
    } catch (...) {
      cerr << "invalid generator seed\n";
      return 2;
    }
  }

  mt19937_64 rng(seed);
  GeneratedTests tests = generate_testcases(rng);
  if (tests.inputs.size() != tests.answers.size()) {
    cerr << "generator returned different input and answer counts\n";
    return 2;
  }

  cout << "CP_GENERATED_V1\n" << tests.inputs.size() << '\n';
  for (size_t i = 0; i < tests.inputs.size(); i++) {
    write_blob(tests.inputs[i]);
    write_blob(tests.answers[i]);
  }
  return 0;
}

int32_t validate_mode() {
  string header;
  if (!getline(cin, header) || header != "CP_VALIDATE_V1")
    return 2;

  string input, contestant_output;
  if (!read_blob(input) || !read_blob(contestant_output))
    return 2;

  optional<bool> result = validate(input, contestant_output);
  if (!result.has_value())
    return 3;
  return *result ? 0 : 1;
}
} // namespace cp_local
#endif

#define int long long
#define endl '\n'

#define f(i, a, b) for (int i = (a); i < (b); i++)
#define fr(i, a, b) for (int i = (a); i >= (b); i--)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pba push_back
#define sz(x) (int)(x).size()

typedef vector<int> vint;
typedef pair<int, int> pii;
typedef vector<pair<int, int>> vpint;
typedef tree<int, null_type, less<int>, rb_tree_tag,
             tree_order_statistics_node_update>
    pbds;

#define vcin(v, n) f(i, 0, n) cin >> v[i]

#define vin(v)                                                                 \
  for (auto &x : v)                                                            \
  cin >> x
#define vpin(v)                                                                \
  for (auto x : v)                                                             \
    cout << x << " ";                                                          \
  cout << endl

const int INF = 1e18;
const int MOD = 1e9 + 7;

#ifndef ONLINE_JUDGE
#define debug(x...) cerr << "[" << #x << "] = [", _print(x)
#else
#define debug(x...)
#endif

void __print(int x) { cerr << x; }
void __print(string x) { cerr << x; }
void __print(char x) { cerr << x; }
void __print(bool x) { cerr << x; }
template <typename T, typename V> void __print(pair<T, V> x) {
  cerr << "{";
  __print(x.first);
  cerr << ",";
  __print(x.second);
  cerr << "}";
}
template <typename T> void __print(T x) {
  int f = 0;
  cerr << "{";
  for (auto i : x)
    cerr << (f++ ? "," : ""), __print(i);
  cerr << "}";
}
void _print() { cerr << "]\n"; }
template <typename T, typename... V> void _print(T t, V... v) {
  __print(t);
  if (sizeof...(v))
    cerr << ", ";
  _print(v...);
}

namespace Math {
int mul(int a, int b, int mod = MOD) { return (a % mod * b % mod) % mod; }

int binpow(int a, int b) {
  int res = 1;
  while (b) {
    if (b & 1)
      res *= a;
    a *= a;
    b >>= 1;
  }
  return res;
}

int binpowmod(int a, int b, int mod = MOD) {
  int res = 1;
  while (b) {
    if (b & 1)
      res = mul(res, a, mod);
    a = mul(a, a, mod);
    b >>= 1;
  }
  return res;
}

int inv(int a, int mod = MOD) { return binpowmod(a, mod - 2, mod); }

int divide(int a, int b, int mod = MOD) { return mul(a, inv(b, mod), mod); }
} // namespace Math

class Comb {
public:
  vint fact, ifact;
  int n, mod;

  Comb(int n, int mod = MOD) : n(n), mod(mod) {
    fact.resize(n + 1);
    ifact.resize(n + 1);

    fact[0] = 1;
    for (int i = 1; i <= n; i++)
      fact[i] = Math::mul(fact[i - 1], i, mod);

    ifact[n] = Math::inv(fact[n], mod);
    for (int i = n - 1; i >= 0; i--)
      ifact[i] = Math::mul(ifact[i + 1], i + 1, mod);
  }

  int ncr(int n, int r) {
    if (r < 0 || r > n)
      return 0;
    return Math::mul(fact[n], Math::mul(ifact[r], ifact[n - r], mod), mod);
  }
};

class Sieve {
public:
  vint spf;
  vector<bool> prime;

  Sieve(int n) {
    spf.assign(n + 1, 0);
    prime.assign(n + 1, true);

    prime[0] = prime[1] = false;

    for (int i = 2; i <= n; i++) {
      if (prime[i]) {
        spf[i] = i;
        for (int j = i * i; j <= n; j += i) {
          if (prime[j]) {
            prime[j] = false;
            spf[j] = i;
          }
        }
      }
    }
  }

  vector<pair<int, int>> factor(int x) {
    vector<pair<int, int>> res;
    while (x > 1) {
      int p = spf[x], cnt = 0;
      while (x % p == 0) {
        x /= p;
        cnt++;
      }
      res.push_back({p, cnt});
    }
    return res;
  }
};

class DSU {
public:
  vint parent, size;

  DSU(int n) {
    parent.resize(n);
    size.assign(n, 1);
    iota(parent.begin(), parent.end(), 0);
  }

  int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

  void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a != b) {
      if (size[a] < size[b])
        swap(a, b);
      parent[b] = a;
      size[a] += size[b];
    }
  }
};

class SegTree {
public:
  int n;
  vector<int> seg;

  int merge(int a, int b) {
    return a + b; // sum
  }

  int identity() { // initial value {sum: 0, min: inf, max: -inf, and: ~0ll, or:
                   // 0ll, xor: 0ll}
    return 0;
  }

  SegTree(vector<int> &a) {
    n = a.size();
    seg.assign(4 * n, identity());
    build(1, 0, n - 1, a);
  }

  void build(int idx, int l, int r, vector<int> &a) {
    if (l == r) {
      seg[idx] = a[l];
      return;
    }

    int mid = (l + r) / 2;

    build(2 * idx, l, mid, a);
    build(2 * idx + 1, mid + 1, r, a);

    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
  }

  void update(int pos, int val) { update(1, 0, n - 1, pos, val); }

  void update(int idx, int l, int r, int pos, int val) {
    if (l == r) {
      seg[idx] = val;
      return;
    }

    int mid = (l + r) / 2;

    if (pos <= mid)
      update(2 * idx, l, mid, pos, val);
    else
      update(2 * idx + 1, mid + 1, r, pos, val);

    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
  }

  int query(int l, int r) { return query(1, 0, n - 1, l, r); }

  int query(int idx, int l, int r, int ql, int qr) {
    if (qr < l || r < ql)
      return identity();

    if (ql <= l && r <= qr)
      return seg[idx];

    int mid = (l + r) / 2;

    return merge(query(2 * idx, l, mid, ql, qr),
                 query(2 * idx + 1, mid + 1, r, ql, qr));
  }
};
// SegTree st(a);
// st.update(pos, val);
// int ans = st.query(l, r);

// good for regular questions, unless there's insert/delete
class Fenwick {
public:
  int n;
  vint bit;

  Fenwick(int n) : n(n) { bit.assign(n + 1, 0); }

  Fenwick(int n, vint &a) : n(n) {
    bit.assign(n + 1, 0);
    for (int i = 0; i < n; i++)
      update(i, a[i]);
  }

  // add val at index idx (0-based)
  void update(int idx, int val) {
    for (++idx; idx <= n; idx += idx & -idx)
      bit[idx] += val;
  }

  // prefix sum [0 ... idx]
  int query(int idx) {
    int res = 0;
    for (++idx; idx > 0; idx -= idx & -idx) // flips the last set bit (basically
                                            // using 2s complement ki property)
      res += bit[idx];
    return res;
  }

  // range sum [l ... r]
  int query(int l, int r) {
    if (l > r)
      return 0;
    return query(r) - query(l - 1);
  }
};

// Fenwick ft(n);
// Fenwick ft(n, a);
// ft.update(3, 5);
// ft.query(7);
// ft.query(2, 6);

#ifndef ONLINE_JUDGE
GeneratedTests generate_testcases(mt19937_64 &rng) {
  bool enabled = false;
  if (!enabled)
    return {};

  // GeneratedTests tests;
  // auto add_test = [&](long long x, long long y, long long r) {
  //   ostringstream input, answer;
  //   input << "1\n" << x << ' ' << y << ' ' << r << '\n';
  //   answer << x + r << ' ' << y << '\n';
  //   tests.inputs.push_back(input.str());
  //   tests.answers.push_back(answer.str());
  // };

  // // Boundary-shaped and hand-picked cases.
  // for (auto [x, y, r] : vector<tuple<long long, long long, long long>>{
  //        {0, 0, 1},
  //        {0, 0, 1000000000LL},
  //        {1000000000LL, -1000000000LL, 1},
  //        {-999999999LL, 999999999LL, 1000000000LL},
  //        {123456789LL, -987654321LL, 314159265LL},
  //    }) {
  //   add_test(x, y, r);
  // }

  // // Deterministic random cases. The seed is supplied by cp.py, so failures
  // are reproducible. uniform_int_distribution<long long> coordinate(-1000000,
  // 1000000); uniform_int_distribution<long long> radius(1, 1000000); for (int
  // tc = 0; tc < 100; tc++) {
  //   add_test(coordinate(rng), coordinate(rng), radius(rng));
  // }

  // return tests;
  return {};
}

// nullopt keeps the normal whitespace-separated comparison.
// true accepts the output and false rejects it.
optional<bool> validate(const string &input, const string &contestant_output) {
  bool enabled = false;
  if (!enabled)
    return nullopt;

  // stringstream in(input), out(contestant_output);
  // int t;
  // if (!(in >> t) || t < 0) return false;

  // while (t--) {
  //   int x, y, r, a, b;
  //   if (!(in >> x >> y >> r) || !(out >> a >> b)) return false;

  //   if ((a-x)*(b-y) != r*r) return false;
  // }

  // string extra;
  // return !(out >> extra);

  return false;
}
#endif

/*
 * things i've observed:
 * 1. if 2 negs are together, i can just do the op on it
 * 2. if 2 negs are spaced apart, we can make one of them, jump through the
 * elements, to reach the other. Just that the elements in between will become
 * negative too. We can make them all (if even elements) or all except 1 (if odd
 * elements) positive again 2.1. case 1: there are odd elements in between: Make
 * the smallest element in them negative 2.2. case 2: there are even elements in
 * between: All of them become positive
 *
 * My approach. Store the locations of all the negative elements in a priority
 * queue like the indices. Just focus on the first 2 negative elements. Hmm. we
 * need a quick way to find the min element between a segment....segment
 * tree..overkill? I'll do the thing I mentioned in the top about the things I
 * observed. If it's odd, i'll add its position back in the priority queue.
 * Also, to maintain the state of the elements, since we're just moving forward
 * in terms of the left most negative index, i can swap <minElementIndex-1> with
 * <minElementIndex>, <minElementIndex> will have the <minElementIndex-1>'s
 * value, after which i'll swap <minElementIndex> (with the new value) with
 * <firstNegativeValueIndex> and quickly update the segment tree for the min
 * element. Everytime, atleast 1 negative value is reducing. So, O(nlogn).
 *
 * nvm. I've been informed of the solution.
 */
void darelife() {
  int n;
  cin >> n;
  vector<int> a(n);
  vcin(a, n);
  for (int i = 0; i < n; i++)
    a[i] = (i % 2) ? -a[i] : a[i];
  sort(a.begin(), a.end());
  int ans = 0;
  for (int i = 0; i < n / 2; i++) {
    ans -= a[i];
  }
  for (int i = n / 2; i < n; i++)
    ans += a[i];
  cout << ans << endl;
}

int32_t main(int32_t argc, char **argv) {
  ios::sync_with_stdio(0);
  cin.tie(0);

#ifndef ONLINE_JUDGE
  if (argc >= 2 && string(argv[1]) == "--cp-generate")
    return cp_local::generate_mode(argc, argv);
  if (argc >= 2 && string(argv[1]) == "--cp-validate")
    return cp_local::validate_mode();
#else
  (void)argc;
  (void)argv;
#endif

  int t = 1;
  bool in = true;
  if (in)
    cin >> t;
  while (t--)
    darelife();
}

/*
 * ALWAYS USE FIXED << SETPRECISION WHILE OUTPUTTING FLOATS
 * remove fastio in interactive bruhh
 * Common methods to solve:
 * think in this order if nothing clicks:
 * 1) DP/GREEDY
 * 2) Bruteforce/optimised brutforce **IMP** (including reverse traversal)
 * 3) Precompute
 * 4) Binary Search
 * 5) Graphs - DFS/BFS
 * 6) 2 pointers / Sliding Window
 * 7) Deque + simulation instead of 2 pointers
 * 8) Maps
 * 9) Freq - Maps / Arrays
 * 10) Solution in reverse traversal
 * 11) PLOT GRAPHS : increasing/dec seq or math que
 * 12) div 2c + div 3d + div 4e usually bruteforce+imple
 * 13) div 2c + div 3e + div 4f usually algorithmic
 *
 * Debugging :
 * 1) Check for boundary conditions of input
 * 2) Test for random values  + write bruteforce
 * 3) Min/Max - initialise by 1e18
 * 4) Dont be stuck too long on the same approach think differently
 *

 * GRAPH ALGORITHMS:
 * 1) Topological Sort:
 *    - Kahn’s Algorithm (BFS) → O(V + E)
 *    - DFS-Based → O(V + E)
 *
 * 2) Cycle Detection:
 *    - Kahn’s (BFS): Detects if topological sort is incomplete
 *    - DFS with coloring/recursion stack → O(V + E)
 *
 * 3) Shortest Path:
 *    - Dijkstra’s → O((V + E) log V) (PQ)
 *    - Bellman-Ford → O(V * E) (Handles negatives)
 *    - Floyd-Warshall → O(V³) (All-pairs)
 *    - DAG Shortest Path → TopoSort + Relaxation → O(V + E)

 * 4) Minimum Spanning Tree:
 *    - Prim’s (PQ) → O(E log V)
 *    - Kruskal’s (Union-Find) → O(E log E)

 * 5) Strongly Connected Components (SCC):
 *    - Kosaraju’s → O(V + E)
 *    - Tarjan’s → O(V + E) (Low-Link Values)

 * 6) Bridges & Articulation Points:
 *    - DFS-based → O(V + E)

 * 7) Bipartite Check:
 *    - BFS/DFS Coloring → O(V + E)

 * DP ON GRAPHS (DAG):
 * 1) Toposort the graph.
 * 2) Relax edges in topo order.
 * 3) Maintain a `dist[]` array.
 * 4) Update distances during relaxation.

 * COMMON GRAPH PROBLEMS:
 * - Shortest Path (Dijkstra / Bellman-Ford)
 * - Longest Path in DAG
 * - Cycle Detection (Directed/Undirected)
 * - Topological Sorting
 * - Minimum Spanning Tree (Prim/Kruskal)
 * - SCCs (Kosaraju/Tarjan)
 * - Bipartite Check (BFS/DFS)

 * DP TIPS:
 * 1) Identify Overlapping Subproblems
 * 2) Define State & Transition
 * 3) Memoization (Top-Down) or Tabulation (Bottom-Up)
 * 4) Handle Base Cases
 * 5) Space Optimization (If possible)
*/
