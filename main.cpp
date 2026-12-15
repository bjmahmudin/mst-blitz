// Minimum Spanning Tree Blitz — fastest exact solver.
// Kruskal + radix sort (large inputs) / std::sort (small), fast mmap/fread
// input parsing, iterative DSU with path halving. 64-bit total weight.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

struct Edge {
    int32_t u, v, w;
};

static inline int find_root(std::vector<int> &p, int x) {
    int r = x;
    while (p[r] != r) r = p[r];
    while (p[x] != x) { int nxt = p[x]; p[x] = r; x = nxt; }
    return r;
}

int main() {
    // ---- read all of stdin (mmap when it is a regular file) ----
    const char *buf = nullptr;
    size_t len = 0;
    std::vector<char> heap;
    struct stat st;
    if (fstat(0, &st) == 0 && S_ISREG(st.st_mode) && st.st_size > 0) {
        void *m = mmap(nullptr, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, 0, 0);
        if (m != MAP_FAILED) {
            buf = (const char *)m;
            len = (size_t)st.st_size;
            madvise(m, len, MADV_SEQUENTIAL);
        }
    }
    if (!buf) {
        size_t cap = 1 << 20, n = 0;
        heap.resize(cap);
        for (;;) {
            if (n == cap) { cap *= 2; heap.resize(cap); }
            size_t r = fread(heap.data() + n, 1, cap - n, stdin);
            n += r;
            if (r == 0) break;
        }
        buf = heap.data();
        len = n;
    }

    // ---- fast integer scanner ----
    const char *s = buf, *end = buf + len;
    auto next_int = [&]() -> long long {
        while (s < end && (*s < '0' || *s > '9') && *s != '-') ++s;
        bool neg = false;
        if (s < end && *s == '-') { neg = true; ++s; }
        long long x = 0;
        while (s < end && *s >= '0' && *s <= '9') x = x * 10 + (*s++ - '0');
        return neg ? -x : x;
    };

    if (len == 0) return 0;
    int n = (int)next_int();
    long long m = next_int();
    if (n <= 1) { puts("0"); return 0; }

    std::vector<Edge> edges;
    edges.reserve((size_t)std::min<long long>(m, 1LL << 26));
    for (long long i = 0; i < m; ++i) {
        int u = (int)next_int();
        int v = (int)next_int();
        int w = (int)next_int();
        if (u != v && (unsigned)u < (unsigned)n && (unsigned)v < (unsigned)n)
            edges.push_back({u, v, w});
    }

    // ---- sort by weight: 2-pass 16-bit radix for large, std::sort else ----
    if (edges.size() > 50000 && edges.size() <= 15000000) {
        std::vector<Edge> aux(edges.size());
        std::vector<uint32_t> cnt(65536);
        Edge *src = edges.data(), *dst = aux.data();
        for (int pass = 0; pass < 2; ++pass) {
            std::fill(cnt.begin(), cnt.end(), 0);
            int shift = pass * 16;
            for (size_t i = 0; i < edges.size(); ++i)
                ++cnt[((uint32_t)(src[i].w ^ INT32_MIN) >> shift) & 0xFFFF];
            uint32_t sum = 0;
            for (int i = 0; i < 65536; ++i) { uint32_t c = cnt[i]; cnt[i] = sum; sum += c; }
            for (size_t i = 0; i < edges.size(); ++i) {
                uint32_t k = ((uint32_t)(src[i].w ^ INT32_MIN) >> shift) & 0xFFFF;
                dst[cnt[k]++] = src[i];
            }
            std::swap(src, dst);
        }
        // two passes => sorted data is back in edges[]
    } else {
        std::sort(edges.begin(), edges.end(),
                  [](const Edge &a, const Edge &b) { return a.w < b.w; });
    }

    // ---- Kruskal ----
    std::vector<int> parent(n), sz(n, 1);
    for (int i = 0; i < n; ++i) parent[i] = i;
    long long total = 0;
    int taken = 0;
    for (const Edge &e : edges) {
        int ru = find_root(parent, e.u);
        int rv = find_root(parent, e.v);
        if (ru == rv) continue;
        if (sz[ru] < sz[rv]) std::swap(ru, rv);
        parent[rv] = ru;
        sz[ru] += sz[rv];
        total += e.w;
        if (++taken == n - 1) break;
    }

    if (taken != n - 1) puts("-1");
    else printf("%lld\n", total);
    return 0;
}
