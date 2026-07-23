#include "skiplist.hpp"
#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <random>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std::chrono;

struct BenchmarkResult {
    std::string structure;
    std::string operation;
    size_t N;
    double time_ms;
};

std::vector<BenchmarkResult> all_results;
volatile size_t dummy_sum = 0;

void run_benchmark(size_t N) {
    std::mt19937 gen(42); // Fixed seed
    std::uniform_int_distribution<int> dist(0, N * 10);
    
    std::vector<int> keys;
    keys.reserve(N);
    for (size_t i = 0; i < N; ++i) {
        keys.push_back(dist(gen));
    }
    
    std::string val = "val123";

    SkipList<int, std::string> sl;
    std::map<int, std::string> m;
    std::unordered_map<int, std::string> um;

    // --- INSERTION ---
    auto start = high_resolution_clock::now();
    for (int k : keys) sl.insert(k, val);
    auto end = high_resolution_clock::now();
    all_results.push_back({"SkipList", "Insert", N, duration<double, std::milli>(end - start).count()});

    start = high_resolution_clock::now();
    for (int k : keys) m[k] = val;
    end = high_resolution_clock::now();
    all_results.push_back({"std::map", "Insert", N, duration<double, std::milli>(end - start).count()});

    start = high_resolution_clock::now();
    for (int k : keys) um[k] = val;
    end = high_resolution_clock::now();
    all_results.push_back({"std::unordered_map", "Insert", N, duration<double, std::milli>(end - start).count()});

    // --- LOOKUP ---
    size_t lookup_count = N / 10;
    std::vector<int> lookup_keys;
    lookup_keys.reserve(lookup_count);
    
    std::vector<int> shuffled_keys = keys;
    std::shuffle(shuffled_keys.begin(), shuffled_keys.end(), gen);
    for (size_t i = 0; i < lookup_count; ++i) {
        lookup_keys.push_back(shuffled_keys[i]);
    }

    std::string out_val;
    
    start = high_resolution_clock::now();
    for (int k : lookup_keys) {
        if (sl.search(k, out_val)) {
            dummy_sum += out_val.size();
        }
    }
    end = high_resolution_clock::now();
    all_results.push_back({"SkipList", "Lookup", N, duration<double, std::milli>(end - start).count()});

    start = high_resolution_clock::now();
    for (int k : lookup_keys) {
        auto it = m.find(k);
        if (it != m.end()) {
            dummy_sum += it->second.size();
        }
    }
    end = high_resolution_clock::now();
    all_results.push_back({"std::map", "Lookup", N, duration<double, std::milli>(end - start).count()});

    start = high_resolution_clock::now();
    for (int k : lookup_keys) {
        auto it = um.find(k);
        if (it != um.end()) {
            dummy_sum += it->second.size();
        }
    }
    end = high_resolution_clock::now();
    all_results.push_back({"std::unordered_map", "Lookup", N, duration<double, std::milli>(end - start).count()});

    // --- RANGE QUERIES ---
    int max_key = N * 10;
    int range_size = max_key / 100; // ~1% of key space
    
    std::vector<std::pair<int, int>> range_queries;
    std::uniform_int_distribution<int> range_dist(0, max_key - range_size);
    for (int i = 0; i < 100; ++i) {
        int lo = range_dist(gen);
        int hi = lo + range_size;
        range_queries.push_back({lo, hi});
    }

    start = high_resolution_clock::now();
    for (const auto& q : range_queries) {
        auto res = sl.range(q.first, q.second);
        dummy_sum += res.size();
    }
    end = high_resolution_clock::now();
    all_results.push_back({"SkipList", "Range(100)", N, duration<double, std::milli>(end - start).count()});

    start = high_resolution_clock::now();
    for (const auto& q : range_queries) {
        std::vector<std::pair<int, std::string>> res;
        auto it_lo = m.lower_bound(q.first);
        auto it_hi = m.upper_bound(q.second);
        for (auto it = it_lo; it != it_hi; ++it) {
            res.push_back(*it);
        }
        dummy_sum += res.size();
    }
    end = high_resolution_clock::now();
    all_results.push_back({"std::map", "Range(100)", N, duration<double, std::milli>(end - start).count()});
}

int main() {
    std::cout << "Running benchmark...\n";
    run_benchmark(100000);
    run_benchmark(1000000);

    std::cout << "\n";
    std::cout << std::left << std::setw(20) << "Structure"
              << std::setw(15) << "Operation"
              << std::setw(12) << "N"
              << "Time (ms)" << "\n";
    std::cout << std::string(60, '-') << "\n";
    for (const auto& r : all_results) {
        std::cout << std::left << std::setw(20) << r.structure
                  << std::setw(15) << r.operation
                  << std::setw(12) << r.N
                  << std::fixed << std::setprecision(3) << r.time_ms << "\n";
    }

    std::ofstream csv("results.csv");
    csv << "structure,operation,N,time_ms\n";
    for (const auto& r : all_results) {
        csv << r.structure << "," << r.operation << "," << r.N << "," << r.time_ms << "\n";
    }
    csv.close();

    std::cout << "\nResults also written to results.csv\n";
    std::cout << "Checksum: " << dummy_sum << "\n";
    
    return 0;
}
