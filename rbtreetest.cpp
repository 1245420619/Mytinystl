#include <cassert>
#include <iostream>
#include "vector.h"
#include "algorithm.h"
#include <random>

#include "rbtree.h"   // 路径按你的项目改

namespace test_rb {
struct id {
    const int& operator()(const int& x) const { return x; }
};
struct lt {
    bool operator()(int a, int b) const { return a < b; }
};
}

typedef afe::rbtree<int, int, test_rb::id, test_rb::lt> Tree;

int main() {
    std::cout << "[1] empty tree\n";
    Tree t;
    assert(t.empty());
    assert(t.size() == 0);
    assert(t.begin() == t.end());

    std::cout << "[2] first insert\n";
    {
        auto r = t.insert_unique(100);
        assert(r.second == true);
        assert(t.size() == 1);
        assert(!t.empty());
        assert(*t.begin() == 100);
    }

    std::cout << "[3] batch insert 0..1999 except 100\n";
    std::vector<int> vals;
    vals.reserve(1999);
    for (int i = 0; i < 2000; ++i) {
        if (i == 100) continue;   // 100 已在第一步插入
        vals.push_back(i);
    }
    assert(vals.size() == 1999);

    std::random_device rd;
    std::mt19937 g(rd());
    for (size_t i = vals.size(); i > 1; --i) {
        size_t j = g() % i;
        int tmp = vals[i - 1];
        vals[i - 1] = vals[j];
        vals[j] = tmp;
    }

    for (int v : vals) {
        auto r = t.insert_unique(v);
        assert(r.second == true);
    }
    assert(t.size() == 2000);   // 0..1999 共 2000 个

    std::cout << "[4] in-order traversal is strictly increasing\n";
    {
        int prev = -1;
        int cnt = 0;
        for (auto it = t.begin(); it != t.end(); ++it) {
            assert(*it > prev);
            prev = *it;
            ++cnt;
        }
        assert(cnt == 2000);
    }

    std::cout << "[5] duplicate key is rejected\n";
    {
        auto r = t.insert_unique(500);   // 500 已存在
        assert(r.second == false);
        assert(t.size() == 2000);
    }

    std::cout << "[6] find (non-const and const)\n";
    {
        auto it = t.find(500);
        assert(it != t.end() && *it == 500);
        auto miss = t.find(99999);
        assert(miss == t.end());

        const Tree& ct = t;
        auto cit = ct.find(500);
        assert(cit != ct.end() && *cit == 500);
        auto cmiss = ct.find(99999);
        assert(cmiss == ct.end());
    }

    std::cout << "[7] swap\n";
    {
        Tree t2;
        t2.insert_unique(42);
        t.swap(t2);
        assert(t.size() == 1 && *t.begin() == 42);
        assert(t2.size() == 2000);

        // 交换后继续操作，确认 header/root 没乱
        t.insert_unique(7);
        assert(t.size() == 2);
        t2.insert_unique(500);    // 已存在
        assert(t2.size() == 2000);
        t2.insert_unique(5000);   // 新键
        assert(t2.size() == 2001);
    }

    std::cout << "[8] insert_equal allows duplicates\n";
    {
        Tree t3;
        t3.insert_equal(5);
        t3.insert_equal(5);
        t3.insert_equal(5);
        assert(t3.size() == 3);
        int c = 0;
        for (auto it = t3.begin(); it != t3.end(); ++it) {
            if (*it == 5) ++c;
        }
        assert(c == 3);
    }

    std::cout << "[9] clear and reuse\n";
    {
        t.clear();
        assert(t.empty() && t.size() == 0);
        assert(t.begin() == t.end());
        t.insert_unique(1);
        assert(t.size() == 1 && *t.begin() == 1);
    }

    std::cout << "all tests passed\n";
    return 0;
}
