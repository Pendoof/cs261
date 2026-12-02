#include "hash.h"

#include <new>

// The constructor initializes the hash table.
hashTable::hashTable(int size) {
  capacity = getPrime(size);
  filled = 0;
  data.resize(capacity);
}

// Inserts the specified key into the hash table.
// Returns 0 on success,
// 1 if key already exists in hash table,
// 2 if rehash fails.
int hashTable::insert(const std::string &key) {
  if (this->contains(key)) {
    return 1;
  }

  // Keep load factor at or below 0.5 so linear probing stays fast.
  if (2 * (filled + 1) > capacity) {
    if (!rehash()) {
      return 2;
    }
  }

  unsigned int pos = hash(key);
  // Linear probing: if the slot is occupied, try the next one, wrapping around to the start of the table.
  while (data[pos].isOccupied) {
    pos = (pos + 1) % capacity;
  }

  data[pos].key = key;
  data[pos].isOccupied = true;
  data[pos].isDeleted = false;
  filled++;
  return 0;
}

// Checks if the specified key is in the hash table.
// If so, returns true; otherwise, returns false.
bool hashTable::contains(const std::string &key) {
  return findPos(key) != -1;
}

// djb2 string hash
unsigned int hashTable::hash(const std::string &key) {
  unsigned int h = 5381;
  for (unsigned char c : key) {
    h = h * 33 + c;
  }
  return h % capacity;
}

// Searches for an item with the specified key and not deleted.
// Returns the position if found, -1 otherwise.
int hashTable::findPos(const std::string &key) {
  unsigned int pos = hash(key);
  while (data[pos].isOccupied) {
    if (!data[pos].isDeleted && data[pos].key == key) {
      return pos;
    }
    pos = (pos + 1) % capacity;
  }
  return -1;
}

// Rehashes the hash table to about double its size.
// Returns true on success, false if memory allocation fails or no larger prime is available.
bool hashTable::rehash() {
  int newCapacity = getPrime(2 * capacity);
  if (newCapacity <= capacity) {
    return false; // ran out of primes
  }

  // Swap instead of copy: oldData takes the items, data is left empty.
  std::vector<hashItem> oldData;
  oldData.swap(data);
  try {
    data.assign(newCapacity, hashItem());
  } catch (const std::bad_alloc &) {
    data.swap(oldData);
    return false;
  }

  // Reinsert all occupied items into the new table.
  capacity = newCapacity;
  filled = 0;
  for (const hashItem &item : oldData) {
    if (item.isOccupied && !item.isDeleted) {
      insert(item.key);
    }
  }
  return true;
}

// Returns a prime number at least as large as the specified size.
unsigned int hashTable::getPrime(int size) {
  // Each prime is roughly double the previous one, so each rehash about doubles the table size.
  static const unsigned int primes[] = {
    53, 97, 193, 389, 769, 1543, 3079, 6151, 12289, 24593, 49157, 98317,
    196613, 393241, 786433, 1572869, 3145739, 6291469, 12582917, 25165843,
    50331653, 100663319, 201326611, 402653189, 805306457, 1610612741
  };

  for (unsigned int p : primes) {
    if (p >= (unsigned int)size) {
      return p;
    }
  }
  return primes[sizeof(primes) / sizeof(primes[0]) - 1];
}
