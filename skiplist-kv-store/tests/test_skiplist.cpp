#include "skiplist.hpp"
#include "kv_store.hpp"
#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <algorithm>

void test_basic() {
    SkipList<int, std::string> sl;
    
    // insert + search
    sl.insert(1, "one");
    sl.insert(2, "two");
    sl.insert(3, "three");
    
    assert(sl.size() == 3);
    
    std::string val;
    assert(sl.search(2, val) == true);
    assert(val == "two");
    
    // search for missing key
    assert(sl.search(4, val) == false);
    
    // update existing key
    sl.insert(2, "two_updated");
    assert(sl.search(2, val) == true);
    assert(val == "two_updated");
    assert(sl.size() == 3);
    
    // delete then search
    assert(sl.remove(2) == true);
    assert(sl.size() == 2);
    assert(sl.search(2, val) == false);
    
    // delete missing
    assert(sl.remove(5) == false);
    assert(sl.size() == 2);
    
    std::cout << "Basic tests passed.\n";
}

void test_stress() {
    SkipList<int, int> sl;
    const int num_elements = 10000;
    
    std::mt19937 gen(1337);
    std::uniform_int_distribution<int> dist(1, 1000000);
    
    std::vector<int> inserted_keys;
    for (int i = 0; i < num_elements; ++i) {
        int key = dist(gen);
        sl.insert(key, key * 2);
        inserted_keys.push_back(key);
    }
    
    // Verify all are searchable
    for (int key : inserted_keys) {
        int val;
        assert(sl.search(key, val) == true);
        assert(val == key * 2);
    }
    
    // Test size
    // Note: Due to random duplicates, size might be <= 10000. 
    // We should count unique keys to verify size correctly.
    std::vector<int> unique_keys = inserted_keys;
    std::sort(unique_keys.begin(), unique_keys.end());
    unique_keys.erase(std::unique(unique_keys.begin(), unique_keys.end()), unique_keys.end());
    
    assert(sl.size() == unique_keys.size());
    
    std::cout << "Stress test inserted and searched " << num_elements << " elements (unique: " << unique_keys.size() << ").\n";
}

void test_range() {
    SkipList<int, std::string> sl;
    KVStore<int, std::string>* kv = &sl;
    
    // empty list
    auto r1 = kv->range(1, 10);
    assert(r1.empty());
    
    kv->insert(5, "five");
    kv->insert(1, "one");
    kv->insert(10, "ten");
    kv->insert(7, "seven");
    kv->insert(3, "three");
    
    // known small dataset, exact expected output
    auto r2 = kv->range(3, 7);
    assert(r2.size() == 3);
    assert(r2[0].first == 3 && r2[0].second == "three");
    assert(r2[1].first == 5 && r2[1].second == "five");
    assert(r2[2].first == 7 && r2[2].second == "seven");
    
    // bounds not matching existing keys
    auto r3 = kv->range(2, 6);
    assert(r3.size() == 2);
    assert(r3[0].first == 3);
    assert(r3[1].first == 5);
    
    auto r4 = kv->range(0, 2);
    assert(r4.size() == 1);
    assert(r4[0].first == 1);
    
    auto r5 = kv->range(8, 20);
    assert(r5.size() == 1);
    assert(r5[0].first == 10);
    
    // completely outside range
    auto r6 = kv->range(15, 20);
    assert(r6.empty());
    
    auto r7 = kv->range(-10, -5);
    assert(r7.empty());
    
    // invalid bounds
    auto r8 = kv->range(10, 1);
    assert(r8.empty());
    
    // covering entire dataset
    auto r9 = kv->range(0, 15);
    assert(r9.size() == 5);
    assert(r9[0].first == 1);
    assert(r9[1].first == 3);
    assert(r9[2].first == 5);
    assert(r9[3].first == 7);
    assert(r9[4].first == 10);
    
    std::cout << "Range tests passed.\n";
}

int main() {
    test_basic();
    test_stress();
    test_range();
    std::cout << "All tests passed successfully.\n";
    return 0;
}
