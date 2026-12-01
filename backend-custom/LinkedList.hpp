#pragma once
#include <cstdint>
#include "BlockPool.hpp"
#include <stdexcept>
#include <string>

class LinkedList{
public:
    using KeyType = int;
    using ValueType = int;

    struct Node{
        uint32_t prev;
        uint32_t next;
        KeyType key;
        ValueType value;
    };

    explicit LinkedList(uint32_t capacity);

    ~LinkedList() = default;

    // Just like the BlockPool class, theres no reason to have this list be copyable. not for this project.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // If this is ever needed then shoudl probably implement move ctor and move operator= for BlockPool before.
    // Not implemented because YAGNI.
    LinkedList(LinkedList&&) = delete;
    LinkedList& operator= (LinkedList&&) = delete;

    bool full() const { return m_blockPool.full(); }
    
    uint32_t getTailIndex() const { return this->getNode(m_tailSentinelIndex).prev; }
    uint32_t getHeadIndex() const { return this->getNode(m_headSentinelIndex).next; }
    
    Node& getNode(uint32_t blockIndex) { return m_blockPool.getBlock(blockIndex).payload; }
    const Node& getNode(uint32_t blockIndex) const { return m_blockPool.getBlock(blockIndex).payload; }

    uint32_t createNode(KeyType key, ValueType value);

    void detachNode(uint32_t blockIndex);

    // void push_back(uint32_t blockIndex); code is below. commented out. reasons also below.
    
    void pushToFront(uint32_t blockIndex);

    uint32_t createAtFront(KeyType key, ValueType value);

private:
    uint32_t m_headSentinelIndex;
    uint32_t m_tailSentinelIndex;
    BlockPool<Node> m_blockPool;

    static uint32_t checkedPoolSize(uint32_t capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("capacity must be greater than 0");
        }
        if (capacity > BlockPool<Node>::MAX_CAPACITY - 2) {
            throw std::invalid_argument("capacity exceeds maximum supported size which is " + std::to_string(BlockPool<Node>::MAX_CAPACITY - 2));
        }
        return capacity + 2;
    }
};

inline LinkedList::LinkedList(uint32_t capacity) : m_blockPool(checkedPoolSize(capacity)){
    m_headSentinelIndex = m_blockPool.allocBlock();
    m_tailSentinelIndex = m_blockPool.allocBlock();

    auto& head = getNode(m_headSentinelIndex);
    auto& tail = getNode(m_tailSentinelIndex);

    head.prev = BLOCK_NULLPTR;
    head.next = m_tailSentinelIndex;

    tail.prev = m_headSentinelIndex;
    tail.next = BLOCK_NULLPTR;
}


inline uint32_t LinkedList::createNode(KeyType key, ValueType value){
    auto blockIndex = m_blockPool.allocBlock();
    if(blockIndex == BLOCK_NULLPTR) return BLOCK_NULLPTR;

    Node& node = getNode(blockIndex);
    node.prev = BLOCK_NULLPTR;
    node.key = key;
    node.value = value;
    node.next = BLOCK_NULLPTR;
    
    return blockIndex;
}


inline void LinkedList::detachNode(uint32_t blockIndex){
    // this function assumes that the block at blockIndex is allocated.
    auto& node = getNode(blockIndex);
    getNode(node.prev).next = node.next;
    getNode(node.next).prev = node.prev;
}

inline void LinkedList::pushToFront(uint32_t blockIndex){
    Node& node = getNode(blockIndex);
    uint32_t oldHeadIndex = getNode(m_headSentinelIndex).next;

    node.prev = m_headSentinelIndex;
    node.next = oldHeadIndex;

    getNode(oldHeadIndex).prev = blockIndex;
    getNode(m_headSentinelIndex).next = blockIndex;

}

inline uint32_t LinkedList::createAtFront(KeyType key, ValueType value){
    // this function assumes that the LL is NOT full
    auto blockIndex = m_blockPool.allocBlock();

    Node& node = getNode(blockIndex);
    node.key = key;
    node.value = value;

    pushToFront(blockIndex);
    return blockIndex;
}