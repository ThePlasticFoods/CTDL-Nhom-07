#ifndef ROOMBST_H
#define ROOMBST_H

#include "Room.h"
#include <string>
#include <vector>

enum RemoveResult {
    REMOVE_OK = 0,
    REMOVE_NOT_FOUND = 1,
    REMOVE_OCCUPIED = 2
};

struct TypeCount {
    std::string roomType;
    int totalCount;
    int occupiedCount;
};

struct BSTStats {
    int totalRooms;
    int occupiedRooms;
    double occupancyRate; // phan tram [0..100]
    double minPrice;
    std::vector<Room> cheapestRooms;
    std::vector<TypeCount> typeCounts;
};

/**
 * Cay nhi phan tim kiem (BST) tu cai dat voi khoa la so phong.
 * Khong su dung std::map hay std::set thay the cay.
 */
class RoomBST {
private:
    struct BinaryNode {
        Room data;
        BinaryNode* left;
        BinaryNode* right;

        BinaryNode(const Room& r, BinaryNode* l = nullptr, BinaryNode* rgt = nullptr)
            : data(r), left(l), right(rgt) {}
    };

    BinaryNode* root;
    int nodeCount;
    mutable long long compareCount;

    // --- Nguoi 1: Cac ham tro giup cot loi ---
    void makeEmpty(BinaryNode*& t);
    bool insert(const Room& r, BinaryNode*& t);
    BinaryNode* findMin(BinaryNode* t) const;
    BinaryNode* search(int roomNumber, BinaryNode* t) const;
    void remove(int roomNumber, BinaryNode*& t, RemoveResult& result);
    int height(BinaryNode* t) const;

    // --- Nguoi 2: Cac ham tro giup truy van, thong ke, can bang ---
    void inOrder(BinaryNode* t, std::vector<Room>& out) const;
    void rangeSearch(BinaryNode* t, int L, int R, int minCap, std::vector<Room>& out) const;
    void collectStats(BinaryNode* t, BSTStats& stats) const;
    BinaryNode* buildBalancedFromSorted(const std::vector<Room>& sortedRooms, int l, int r);

public:
    RoomBST();
    ~RoomBST();

    RoomBST(const RoomBST&) = delete;
    RoomBST& operator=(const RoomBST&) = delete;

    // --- Nguoi 1: Giao dien cot loi ---
    bool isEmpty() const;
    int size() const;
    int height() const; // Cay rong tra ve -1, cay 1 nut tra ve 0
    void makeEmpty();

    void resetCompareCount() const;
    long long getCompareCount() const;

    bool insert(const Room& r);
    bool update(int roomNumber, const std::string& newType, int newCap, double newPrice);
    RemoveResult remove(int roomNumber);
    const Room* find(int roomNumber) const;
    bool setOccupied(int roomNumber, bool occupied, std::string& errMsg);

    // --- Nguoi 2: Giao dien truy van, thong ke, File I/O & Can bang ---
    std::vector<Room> getAllInOrder() const;
    std::vector<Room> findAvailableInRange(int L, int R, int minCapacity) const;
    BSTStats computeStats() const;
    void rebuildBalanced();

    bool saveToFile(const std::string& filepath) const;
    bool loadFromFile(const std::string& filepath, int& loadedCount, int& skippedCount);
};

#endif
