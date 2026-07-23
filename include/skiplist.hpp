#pragma once

#include <vector>
#include <random>
#include <chrono>
#include <cstdint>
#include "kv_store.hpp"

/**
 * @class SkipList
 * @brief A probabilistic key-value store implementing the KVStore interface.
 * 
 * A Skip List uses a randomized coin-flip approach for level promotion to maintain
 * probabilistic balancing. This provides O(log n) expected time for operations
 * without the complex rotation logic required by balanced trees (like AVL or Red-Black).
 */
template <typename K, typename V>
class SkipList : public KVStore<K, V> {
public:
    static constexpr int MAX_LEVEL = 16;

    struct Node {
        K key;
        V value;
        Node** forward;

        Node(K k, V v, int level) 
            : key(std::move(k)), value(std::move(v)) {
            forward = new Node*[level]();
        }
        ~Node() {
            delete[] forward;
        }
    };

    /**
     * @brief Default constructor for the SkipList.
     * Initializes the random number generator and an empty header node.
     */
    SkipList() 
        : current_level_(1), size_(0) {
        
        header_ = new Node(K(), V(), MAX_LEVEL);
        
        unsigned seed = static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count());
        generator_.seed(seed);
    }

    /**
     * @brief Destructor.
     * Iterates through the bottom level and frees all allocated nodes.
     */
    ~SkipList() {
        Node* current = header_;
        while (current != nullptr) {
            Node* next = current->forward[0];
            delete current;
            current = next;
        }
    }

    // Disable copy for simplicity
    SkipList(const SkipList&) = delete;
    SkipList& operator=(const SkipList&) = delete;

    /**
     * @brief Inserts a key-value pair or updates an existing key.
     * Time Complexity: O(log n) expected.
     * @param key The key to insert or update.
     * @param value The value associated with the key.
     */
    void insert(const K& key, const V& value) override {
        Node* update[MAX_LEVEL];
        for (int i = 0; i < MAX_LEVEL; ++i) update[i] = nullptr;
        
        Node* current = header_;

        for (int i = current_level_ - 1; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->key < key) {
                current = current->forward[i];
            }
            update[i] = current;
        }

        current = current->forward[0];

        if (current != nullptr && !(current->key < key) && !(key < current->key)) {
            current->value = value;
        } else {
            int random_level = generateRandomLevel();

            if (random_level > current_level_) {
                for (int i = current_level_; i < random_level; i++) {
                    update[i] = header_;
                }
                current_level_ = random_level;
            }

            Node* new_node = new Node(key, value, random_level);
            for (int i = 0; i < random_level; i++) {
                new_node->forward[i] = update[i]->forward[i];
                update[i]->forward[i] = new_node;
            }
            size_++;
        }
    }

    /**
     * @brief Searches for a key in the SkipList.
     * Time Complexity: O(log n) expected.
     * @param key The key to search for.
     * @param out_value Reference to store the found value if successful.
     * @return true if found, false otherwise.
     */
    bool search(const K& key, V& out_value) const override {
        Node* current = header_;

        for (int i = current_level_ - 1; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->key < key) {
                current = current->forward[i];
            }
        }

        current = current->forward[0];

        if (current != nullptr && !(current->key < key) && !(key < current->key)) {
            out_value = current->value;
            return true;
        }
        return false;
    }

    /**
     * @brief Removes a key-value pair from the SkipList.
     * Time Complexity: O(log n) expected.
     * @param key The key to remove.
     * @return true if the key was found and removed, false otherwise.
     */
    bool remove(const K& key) override {
        Node* update[MAX_LEVEL];
        for (int i = 0; i < MAX_LEVEL; ++i) update[i] = nullptr;
        
        Node* current = header_;

        for (int i = current_level_ - 1; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->key < key) {
                current = current->forward[i];
            }
            update[i] = current;
        }

        current = current->forward[0];

        if (current != nullptr && !(current->key < key) && !(key < current->key)) {
            for (int i = 0; i < current_level_; i++) {
                if (update[i]->forward[i] != current) {
                    break;
                }
                update[i]->forward[i] = current->forward[i];
            }

            delete current;
            size_--;

            while (current_level_ > 1 && header_->forward[current_level_ - 1] == nullptr) {
                current_level_--;
            }

            return true;
        }
        return false;
    }

    /**
     * @brief Retrieves all key-value pairs within the inclusive range [lo, hi].
     * Time Complexity: O(log n + k) expected, where k is the number of elements in the range.
     * @param lo The lower bound of the range (inclusive).
     * @param hi The upper bound of the range (inclusive).
     * @return A vector containing the key-value pairs within the specified range.
     */
    std::vector<std::pair<K,V>> range(const K& lo, const K& hi) const override {
        std::vector<std::pair<K,V>> result;
        if (hi < lo) return result;

        Node* current = header_;

        for (int i = current_level_ - 1; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->key < lo) {
                current = current->forward[i];
            }
        }

        current = current->forward[0];

        while (current != nullptr && !(hi < current->key)) {
            result.push_back({current->key, current->value});
            current = current->forward[0];
        }

        return result;
    }

    /**
     * @brief Returns the total number of elements currently in the store.
     * Time Complexity: O(1).
     * @return The number of elements.
     */
    size_t size() const override {
        return size_;
    }

private:
    int current_level_;
    size_t size_;
    Node* header_;
    std::mt19937 generator_;

    int generateRandomLevel() {
        int level = 1;
        uint32_t bits = generator_();
        while ((bits & 1) && level < MAX_LEVEL) {
            level++;
            bits >>= 1;
        }
        return level;
    }
};
