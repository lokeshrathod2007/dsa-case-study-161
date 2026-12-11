// Approaches: Prefix Sum, Fenwick Tree, Segment Tree

#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <numeric>
#include <string>
using namespace std;


// APPROACH 1 - PREFIX SUM

vector<long long> prefix_build(vector<int>& sales) {
    int n = sales.size();
    vector<long long> prefix(n + 1, 0);
    for (int i = 1; i <= n; i++)
        prefix[i] = prefix[i - 1] + sales[i - 1];
    return prefix;
}

long long prefix_query(vector<long long>& prefix, int left, int right) {
    return prefix[right] - prefix[left - 1];
}

void prefix_update(vector<int>& sales, vector<long long>& prefix, int pos, int new_value) {
    sales[pos - 1] = new_value;
    int n = sales.size();
    for (int i = pos; i <= n; i++)
        prefix[i] = prefix[i - 1] + sales[i - 1];
}


// APPROACH 2 - FENWICK TREE (Binary Indexed Tree)

vector<long long> fenwick_build(vector<int>& sales) {
    int n = sales.size();
    vector<long long> bit(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int pos = i;
        while (pos <= n) {
            bit[pos] += sales[i - 1];
            pos += pos & (-pos);
        }
    }
    return bit;
}

void fenwick_add(vector<long long>& bit, int pos, long long delta, int n) {
    while (pos <= n) {
        bit[pos] += delta;
        pos += pos & (-pos);
    }
}

long long fenwick_prefix_sum(vector<long long>& bit, int pos) {
    long long total = 0;
    while (pos > 0) {
        total += bit[pos];
        pos -= pos & (-pos);
    }
    return total;
}

long long fenwick_query(vector<long long>& bit, int left, int right) {
    return fenwick_prefix_sum(bit, right) - fenwick_prefix_sum(bit, left - 1);
}

void fenwick_point_update(vector<long long>& bit, int pos, int old_val, int new_val, int n) {
    fenwick_add(bit, pos, new_val - old_val, n);
}


// APPROACH 3 - SEGMENT TREE

void seg_build(vector<int>& sales, vector<long long>& tree, int node, int start, int end) {
    if (start == end) {
        tree[node] = sales[start - 1];
    } else {
        int mid = (start + end) / 2;
        seg_build(sales, tree, 2 * node, start, mid);
        seg_build(sales, tree, 2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }
}

void seg_update(vector<long long>& tree, int node, int start, int end, int pos, int new_value) {
    if (start == end) {
        tree[node] = new_value;
    } else {
        int mid = (start + end) / 2;
        if (pos <= mid)
            seg_update(tree, 2 * node, start, mid, pos, new_value);
        else
            seg_update(tree, 2 * node + 1, mid + 1, end, pos, new_value);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }
}

long long seg_query(vector<long long>& tree, int node, int start, int end, int left, int right) {
    if (right < start || end < left) return 0;
    if (left <= start && end <= right) return tree[node];
    int mid = (start + end) / 2;
    return seg_query(tree, 2 * node, start, mid, left, right) +
           seg_query(tree, 2 * node + 1, mid + 1, end, left, right);
}

// ============================================================
// BRUTE FORCE ORACLE
// ============================================================

long long brute_force_query(vector<int>& sales, int left, int right) {
    long long sum = 0;
    for (int i = left - 1; i < right; i++) sum += sales[i];
    return sum;
}

// ============================================================
// HELPER - CHECK
// ============================================================

void check(string label, long long got, long long expected) {
    string status = (got == expected) ? "PASS" : "FAIL";
    cout << "  [" << status << "] " << label << ": got " << got << ", expected " << expected << endl;
}

// ============================================================
// CORRECTNESS TESTS
// ============================================================

void run_correctness_tests() {
    cout << "============================================================" << endl;
    cout << "CORRECTNESS TESTS - Hand Worked Example" << endl;
    cout << "============================================================" << endl;

    // Manual working:
    // sales = [200, 150, 300, 100, 250]
    // prefix = [0, 200, 350, 650, 750, 1000]
    // Query(2,4) = 750 - 200 = 550
    // Query(1,5) = 1000
    // Query(3,3) = 300
    // After Day3 = 400: Query(2,4) = 150+400+100 = 650

    vector<int> sales = {200, 150, 300, 100, 250};
    int n = sales.size();

    cout << "\nSales: [200, 150, 300, 100, 250]" << endl;
    cout << "Manual prefix: [0, 200, 350, 650, 750, 1000]" << endl;

    vector<int> s1 = sales;
    auto prefix = prefix_build(s1);

    vector<int> s2 = sales;
    auto bit = fenwick_build(s2);

    vector<int> s3 = sales;
    vector<long long> tree(4 * n, 0);
    seg_build(s3, tree, 1, 1, n);

    cout << "\n--- Query Tests ---" << endl;
    vector<pair<int,int>> qlist = {{2,4},{1,5},{3,3}};
    for (auto [l, r] : qlist) {
        long long exp = brute_force_query(sales, l, r);
        check("Prefix  Query(" + to_string(l) + "," + to_string(r) + ")", prefix_query(prefix, l, r), exp);
        check("Fenwick Query(" + to_string(l) + "," + to_string(r) + ")", fenwick_query(bit, l, r), exp);
        check("Segment Query(" + to_string(l) + "," + to_string(r) + ")", seg_query(tree, 1, 1, n, l, r), exp);
    }

    cout << "\n--- After Update: Day 3 -> 400 ---" << endl;
    vector<int> new_sales = {200, 150, 400, 100, 250};
    prefix_update(s1, prefix, 3, 400);
    fenwick_point_update(bit, 3, 300, 400, n);
    seg_update(tree, 1, 1, n, 3, 400);

    for (auto [l, r] : vector<pair<int,int>>{{2,4},{1,5}}) {
        long long exp = brute_force_query(new_sales, l, r);
        check("Prefix  Query(" + to_string(l) + "," + to_string(r) + ")", prefix_query(prefix, l, r), exp);
        check("Fenwick Query(" + to_string(l) + "," + to_string(r) + ")", fenwick_query(bit, l, r), exp);
        check("Segment Query(" + to_string(l) + "," + to_string(r) + ")", seg_query(tree, 1, 1, n, l, r), exp);
    }
}

// ============================================================
// EDGE CASE TESTS
// ============================================================

void run_edge_case_tests() {
    cout << "\n============================================================" << endl;
    cout << "EDGE CASE TESTS" << endl;
    cout << "============================================================" << endl;

    // [1] Minimal Input n=1
    cout << "\n[1] Minimal Input - n=1, sales=[500]" << endl;
    vector<int> s1 = {500}; int n1 = 1;
    auto p1 = prefix_build(s1);
    auto b1 = fenwick_build(s1);
    vector<long long> t1(4, 0);
    seg_build(s1, t1, 1, 1, n1);
    check("Prefix  Query(1,1)", prefix_query(p1, 1, 1), 500);
    check("Fenwick Query(1,1)", fenwick_query(b1, 1, 1), 500);
    check("Segment Query(1,1)", seg_query(t1, 1, 1, n1, 1, 1), 500);

    // [2] Duplicate Values
    cout << "\n[2] Duplicate Values - sales=[300,300,300,300,300]" << endl;
    vector<int> s2 = {300,300,300,300,300}; int n2 = 5;
    auto p2 = prefix_build(s2);
    auto b2 = fenwick_build(s2);
    vector<long long> t2(4 * n2, 0);
    seg_build(s2, t2, 1, 1, n2);
    check("Prefix  Query(1,5)", prefix_query(p2, 1, 5), 1500);
    check("Fenwick Query(2,4)", fenwick_query(b2, 2, 4), 900);
    check("Segment Query(1,5)", seg_query(t2, 1, 1, n2, 1, 5), 1500);

    // [3] Single Day, Full Range, Boundaries
    cout << "\n[3] Single Day, Full Range, Boundary" << endl;
    vector<int> s3 = {200,150,300,100,250}; int n3 = 5;
    auto p3 = prefix_build(s3);
    auto b3 = fenwick_build(s3);
    vector<long long> t3(4 * n3, 0);
    seg_build(s3, t3, 1, 1, n3);
    check("Prefix  Query(3,3)", prefix_query(p3, 3, 3), 300);
    check("Fenwick Query(3,3)", fenwick_query(b3, 3, 3), 300);
    check("Segment Query(3,3)", seg_query(t3, 1, 1, n3, 3, 3), 300);
    check("Prefix  Query(1,5)", prefix_query(p3, 1, 5), 1000);
    check("Fenwick Query(1,5)", fenwick_query(b3, 1, 5), 1000);
    check("Segment Query(1,5)", seg_query(t3, 1, 1, n3, 1, 5), 1000);
    check("Prefix  Query(1,1)", prefix_query(p3, 1, 1), 200);
    check("Fenwick Query(5,5)", fenwick_query(b3, 5, 5), 250);
    check("Segment Query(5,5)", seg_query(t3, 1, 1, n3, 5, 5), 250);

    // [4] Negative Correction (Refund)
    cout << "\n[4] Negative Correction - Day 2 from 150 to 50 (refund)" << endl;
    vector<int> s4 = {200,150,300,100,250}; int n4 = 5;
    auto p4 = prefix_build(s4);
    auto b4 = fenwick_build(s4);
    vector<long long> t4(4 * n4, 0);
    seg_build(s4, t4, 1, 1, n4);
    prefix_update(s4, p4, 2, 50);
    fenwick_point_update(b4, 2, 150, 50, n4);
    seg_update(t4, 1, 1, n4, 2, 50);
    vector<int> after4 = {200,50,300,100,250};
    check("Prefix  Query(1,3)", prefix_query(p4, 1, 3), brute_force_query(after4, 1, 3));
    check("Fenwick Query(1,3)", fenwick_query(b4, 1, 3), brute_force_query(after4, 1, 3));
    check("Segment Query(1,3)", seg_query(t4, 1, 1, n4, 1, 3), brute_force_query(after4, 1, 3));

    // [5] Adversarial - 100 updates on same position
    cout << "\n[5] Adversarial - 100 updates on same position (Day 1)" << endl;
    vector<int> s5 = {100, 200, 300}; int n5 = 3;
    auto b5 = fenwick_build(s5);
    int old_val = 100;
    for (int i = 1; i <= 100; i++) {
        int new_val = i * 10;
        fenwick_point_update(b5, 1, old_val, new_val, n5);
        old_val = new_val;
    }
    check("Fenwick Query(1,1) after 100 updates", fenwick_query(b5, 1, 1), 1000);

    // [6] Adversarial - Alternating update/query
    cout << "\n[6] Adversarial - Alternating update/query 10 rounds" << endl;
    vector<int> s6 = {100,200,300,400,500}; int n6 = 5;
    auto b6 = fenwick_build(s6);
    vector<int> cur = s6;
    bool all_pass = true;
    for (int i = 0; i < 10; i++) {
        int pos = (i % n6) + 1;
        int new_val = (i + 1) * 50;
        fenwick_point_update(b6, pos, cur[pos-1], new_val, n6);
        cur[pos-1] = new_val;
        long long got = fenwick_query(b6, 1, n6);
        long long exp = 0;
        for (int x : cur) exp += x;
        if (got != exp) { all_pass = false; break; }
    }
    check("Alternating update/query (10 rounds)", all_pass ? 1 : 0, 1);

    cout << "\n[7] Invalid Input Behavior" << endl;
    cout << "  Note: Implementation assumes valid input (1 <= L <= R <= n)." << endl;
    cout << "  Passing invalid indices causes undefined behavior." << endl;
    cout << "  Recommendation: validate input before calling any function." << endl;
}

// ============================================================
// BENCHMARK - Repeated Timings + Operation Counts + Correctness
// ============================================================

void benchmark(vector<int> input_sizes, int runs = 5) {
    cout << "\n============================================================" << endl;
    cout << "BENCHMARK RESULTS" << endl;
    cout << "Runs per size: " << runs << " | Queries: 1000 | Updates: 500" << endl;
    cout << "============================================================" << endl;
    cout << left
         << setw(8)  << "Size"
         << setw(14) << "Prefix(s)"
         << setw(14) << "Fenwick(s)"
         << setw(14) << "Segment(s)"
         << setw(12) << "P-Ops"
         << setw(12) << "F-Ops"
         << setw(12) << "S-Ops"
         << "Correct" << endl;
    cout << string(90, '-') << endl;

    srand(42);

    for (int n : input_sizes) {
        vector<int> sales(n);
        for (int i = 0; i < n; i++) sales[i] = rand() % 10000 + 100;

        vector<pair<int,int>> queries(1000), updates(500);
        for (auto& q : queries) { q.first = rand()%(n/2)+1; q.second = rand()%(n/2)+n/2; }
        for (auto& u : updates) { u.first = rand()%n+1; u.second = rand()%10000+100; }

        double prefix_total = 0, fenwick_total = 0, seg_total = 0;
        long long p_ops = 0, f_ops = 0, s_ops = 0;

        for (int run = 0; run < runs; run++) {
            // Prefix Sum
            vector<int> s1 = sales;
            auto prefix = prefix_build(s1);
            long long ops = 0;
            clock_t start = clock();
            for (auto [l,r] : queries) { prefix_query(prefix, l, r); ops++; }
            for (auto [pos,val] : updates) { prefix_update(s1, prefix, pos, val); ops += (n - pos + 1); }
            prefix_total += double(clock()-start)/CLOCKS_PER_SEC;
            p_ops = ops;

            // Fenwick Tree
            vector<int> s2 = sales;
            auto bit = fenwick_build(s2);
            ops = 0;
            start = clock();
            for (auto [l,r] : queries) { fenwick_query(bit, l, r); ops += 2; }
            for (auto [pos,val] : updates) { fenwick_point_update(bit, pos, s2[pos-1], val, n); s2[pos-1]=val; ops++; }
            fenwick_total += double(clock()-start)/CLOCKS_PER_SEC;
            f_ops = ops;

            // Segment Tree
            vector<int> s3 = sales;
            vector<long long> tree(4*n, 0);
            seg_build(s3, tree, 1, 1, n);
            ops = 0;
            start = clock();
            for (auto [l,r] : queries) { seg_query(tree, 1, 1, n, l, r); ops++; }
            for (auto [pos,val] : updates) { seg_update(tree, 1, 1, n, pos, val); ops++; }
            seg_total += double(clock()-start)/CLOCKS_PER_SEC;
            s_ops = ops;
        }

        // Correctness check
        vector<int> sc = sales;
        auto pc = prefix_build(sc);
        auto bc = fenwick_build(sc);
        vector<long long> tc(4*n, 0);
        seg_build(sc, tc, 1, 1, n);
        string correct = "PASS";
        for (int i = 0; i < 20; i++) {
            auto [l,r] = queries[i];
            long long exp = brute_force_query(sc, l, r);
            if (prefix_query(pc,l,r)!=exp || fenwick_query(bc,l,r)!=exp || seg_query(tc,1,1,n,l,r)!=exp) {
                correct = "FAIL"; break;
            }
        }

        cout << fixed << setprecision(5)
             << left
             << setw(8)  << n
             << setw(14) << prefix_total/runs
             << setw(14) << fenwick_total/runs
             << setw(14) << seg_total/runs
             << setw(12) << p_ops
             << setw(12) << f_ops
             << setw(12) << s_ops
             << correct << endl;
    }
}

// ============================================================
// MAIN
// ============================================================

int main() {
    cout << "============================================================" << endl;
    cout << "MACHINE / SOFTWARE SETUP" << endl;
    cout << "============================================================" << endl;
    cout << "Language    : C++17" << endl;
    cout << "Compiled    : g++ -O2 -o range_query range_query.cpp" << endl;
    cout << endl;

    run_correctness_tests();
    run_edge_case_tests();
    benchmark({100, 1000, 5000, 10000});

    return 0;
}