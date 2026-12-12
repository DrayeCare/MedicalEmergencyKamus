#pragma once

#include <string>
#include "EasterEgg.hpp"

struct HashNode {
    std::string key;
    std::string translation;
    EasterEgg* gimmick;
    HashNode* next;

    HashNode(const std::string& k, const std::string& t, EasterEgg* g)
        : key(k), translation(t), gimmick(g), next(nullptr) {}
};

class CustomHashMap {
private:
    HashNode** table;
    int capacity;
    int count;

    static int nextPrime(int current) {
        static const int primes[] = {11, 23, 47, 97, 197, 397, 797, 1597, 3203, 6421, 12853, 25717, 51437};
        for (int p : primes) if (p > current) return p;
        return current * 2 + 1;
    }

    static std::string toLower(const std::string& s) {
        std::string r = s;
        for (size_t i = 0; i < r.size(); i++)
            if (r[i] >= 'A' && r[i] <= 'Z') r[i] = r[i] - 'A' + 'a';
        return r;
    }

    static unsigned long djb2(const std::string& s) {
        unsigned long h = 5381;
        for (size_t i = 0; i < s.size(); i++)
            h = ((h << 5) + h) + (unsigned char)s[i];
        return h;
    }

    int indexFor(const std::string& key, int cap) const {
        return (int)(djb2(key) % (unsigned long)cap);
    }

    void allocTable(int cap) {
        table = new HashNode*[cap];
        for (int i = 0; i < cap; i++) table[i] = nullptr;
        capacity = cap;
    }

    void rehash() {
        int oldCap = capacity;
        HashNode** oldTable = table;

        allocTable(nextPrime(oldCap));

        for (int i = 0; i < oldCap; i++) {
            HashNode* cur = oldTable[i];
            while (cur != nullptr) {
                HashNode* nxt = cur->next;
                int idx = indexFor(cur->key, capacity);
                cur->next = table[idx];
                table[idx] = cur;
                cur = nxt;
            }
        }
        delete[] oldTable;
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            HashNode* cur = table[i];
            while (cur != nullptr) {
                HashNode* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
        }
        delete[] table;
        table = nullptr;
    }

public:
    CustomHashMap() : table(nullptr), capacity(0), count(0) {
        allocTable(11);
    }

    ~CustomHashMap() { clear(); }

    CustomHashMap(const CustomHashMap&) = delete;
    CustomHashMap& operator=(const CustomHashMap&) = delete;

    void insert(const std::string& key, const std::string& translation, EasterEgg* gimmick = nullptr) {
        std::string k = toLower(key);
        int idx = indexFor(k, capacity);

        for (HashNode* cur = table[idx]; cur != nullptr; cur = cur->next) {
            if (cur->key == k) {
                cur->translation = translation;
                cur->gimmick = gimmick;
                return;
            }
        }

        HashNode* node = new HashNode(k, translation, gimmick);
        node->next = table[idx];
        table[idx] = node;
        count++;

        if ((double)count / capacity > 0.75) rehash();
    }

    bool search(const std::string& key, std::string& outTranslation, EasterEgg*& outGimmick) {
        std::string k = toLower(key);
        int idx = indexFor(k, capacity);

        for (HashNode* cur = table[idx]; cur != nullptr; cur = cur->next) {
            if (cur->key == k) {
                outTranslation = cur->translation;
                outGimmick = cur->gimmick;
                return true;
            }
        }
        outTranslation.clear();
        outGimmick = nullptr;
        return false;
    }

    int size() const { return count; }
    int bucketCount() const { return capacity; }
    double loadFactor() const { return (double)count / capacity; }

    int chainLength(int i) const {
        int n = 0;
        for (HashNode* cur = table[i]; cur != nullptr; cur = cur->next) n++;
        return n;
    }
    const HashNode* bucketHead(int i) const { return table[i]; }
};
