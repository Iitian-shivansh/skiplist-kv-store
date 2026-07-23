#pragma once

#include <vector>
#include <utility>
#include <cstddef>

/**
 * @class KVStore
 * @brief Abstract base class defining the interface for a Key-Value store.
 * 
 * This interface allows swapping in alternative backends (e.g., SkipList, AVL Tree, Red-Black Tree)
 * without requiring changes to the CLI or benchmark code. This is a deliberate extensibility choice.
 */
template<typename K, typename V>
class KVStore {
public:
    /**
     * @brief Inserts a key-value pair into the store. If the key exists, its value is updated.
     * @param key The key to insert or update.
     * @param value The value associated with the key.
     */
    virtual void insert(const K& key, const V& value) = 0;

    /**
     * @brief Searches for a key in the store.
     * @param key The key to search for.
     * @param out_value Reference to store the found value if successful.
     * @return true if the key was found, false otherwise.
     */
    virtual bool search(const K& key, V& out_value) const = 0;

    /**
     * @brief Removes a key-value pair from the store.
     * @param key The key to remove.
     * @return true if the key was found and removed, false if it did not exist.
     */
    virtual bool remove(const K& key) = 0;

    /**
     * @brief Retrieves all key-value pairs within the inclusive range [lo, hi].
     * @param lo The lower bound of the range (inclusive).
     * @param hi The upper bound of the range (inclusive).
     * @return A vector containing the key-value pairs within the specified range.
     */
    virtual std::vector<std::pair<K,V>> range(const K& lo, const K& hi) const = 0;

    /**
     * @brief Returns the total number of elements currently in the store.
     * @return The number of elements.
     */
    virtual size_t size() const = 0;

    virtual ~KVStore() = default;
};
