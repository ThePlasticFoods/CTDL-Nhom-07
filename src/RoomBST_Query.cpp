#include "RoomBST.h"
#include <fstream>
#include <sstream>

void RoomBST::inOrder(BinaryNode* t, std::vector<Room>& out) const {
    if (t == nullptr) {
        return;
    }
    inOrder(t->left, out);
    out.push_back(t->data);
    inOrder(t->right, out);
}

std::vector<Room> RoomBST::getAllInOrder() const {
    std::vector<Room> result;
    result.reserve(nodeCount);
    inOrder(root, result);
    return result;
}

void RoomBST::rangeSearch(BinaryNode* t, int L, int R, int minCap, std::vector<Room>& out) const {
    if (t == nullptr) {
        return;
    }
    compareCount++;
    if (L < t->data.roomNumber) {
        rangeSearch(t->left, L, R, minCap, out);
    }

    compareCount += 2;
    if (t->data.roomNumber >= L && t->data.roomNumber <= R) {
        if (!t->data.isOccupied && t->data.capacity >= minCap) {
            out.push_back(t->data);
        }
    }

    compareCount++;
    if (t->data.roomNumber < R) {
        rangeSearch(t->right, L, R, minCap, out);
    }
}

std::vector<Room> RoomBST::findAvailableInRange(int L, int R, int minCapacity) const {
    std::vector<Room> result;
    if (L > R || minCapacity <= 0) {
        return result;
    }
    rangeSearch(root, L, R, minCapacity, result);
    return result;
}

void RoomBST::collectStats(BinaryNode* t, BSTStats& stats) const {
    if (t == nullptr) {
        return;
    }
    collectStats(t->left, stats);

    const Room& r = t->data;
    stats.totalRooms++;
    if (r.isOccupied) {
        stats.occupiedRooms++;
    }

    if (stats.totalRooms == 1 || r.price < stats.minPrice) {
        stats.minPrice = r.price;
        stats.cheapestRooms.clear();
        stats.cheapestRooms.push_back(r);
    } else if (r.price == stats.minPrice) {
        stats.cheapestRooms.push_back(r);
    }

    bool foundType = false;
    for (size_t i = 0; i < stats.typeCounts.size(); ++i) {
        if (stats.typeCounts[i].roomType == r.roomType) {
            stats.typeCounts[i].totalCount++;
            if (r.isOccupied) {
                stats.typeCounts[i].occupiedCount++;
            }
            foundType = true;
            break;
        }
    }
    if (!foundType) {
        TypeCount tc;
        tc.roomType = r.roomType;
        tc.totalCount = 1;
        tc.occupiedCount = r.isOccupied ? 1 : 0;
        stats.typeCounts.push_back(tc);
    }

    collectStats(t->right, stats);
}

BSTStats RoomBST::computeStats() const {
    BSTStats stats;
    stats.totalRooms = 0;
    stats.occupiedRooms = 0;
    stats.occupancyRate = 0.0;
    stats.minPrice = 0.0;

    collectStats(root, stats);
    if (stats.totalRooms > 0) {
        stats.occupancyRate = (static_cast<double>(stats.occupiedRooms) * 100.0) / stats.totalRooms;
    }
    return stats;
}

RoomBST::BinaryNode* RoomBST::buildBalancedFromSorted(const std::vector<Room>& sortedRooms, int l, int r) {
    if (l > r) {
        return nullptr;
    }
    int mid = l + (r - l) / 2;
    BinaryNode* node = new BinaryNode(sortedRooms[mid]);
    node->left = buildBalancedFromSorted(sortedRooms, l, mid - 1);
    node->right = buildBalancedFromSorted(sortedRooms, mid + 1, r);
    return node;
}

void RoomBST::rebuildBalanced() {
    if (nodeCount <= 1) {
        return;
    }
    std::vector<Room> sorted = getAllInOrder();
    makeEmpty();
    root = buildBalancedFromSorted(sorted, 0, static_cast<int>(sorted.size()) - 1);
    nodeCount = static_cast<int>(sorted.size());
}

bool RoomBST::saveToFile(const std::string& filepath) const {
    std::ofstream out(filepath);
    if (!out.is_open()) {
        return false;
    }
    std::vector<Room> rooms = getAllInOrder();
    for (size_t i = 0; i < rooms.size(); ++i) {
        out << rooms[i].roomNumber << "|"
            << rooms[i].roomType << "|"
            << rooms[i].capacity << "|"
            << rooms[i].price << "|"
            << (rooms[i].isOccupied ? 1 : 0) << "\n";
    }
    return true;
}

bool RoomBST::loadFromFile(const std::string& filepath, int& loadedCount, int& skippedCount) {
    std::ifstream in(filepath);
    if (!in.is_open()) {
        return false;
    }

    makeEmpty();
    loadedCount = 0;
    skippedCount = 0;

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::stringstream ss(line);
        std::string sNum, sType, sCap, sPrice, sOcc;
        if (!std::getline(ss, sNum, '|') ||
            !std::getline(ss, sType, '|') ||
            !std::getline(ss, sCap, '|') ||
            !std::getline(ss, sPrice, '|') ||
            !std::getline(ss, sOcc, '|')) {
            skippedCount++;
            continue;
        }
        try {
            int num = std::stoi(sNum);
            int cap = std::stoi(sCap);
            double price = std::stod(sPrice);
            int occInt = std::stoi(sOcc);
            if ((occInt != 0 && occInt != 1) || !isValidRoomFields(num, sType, cap, price)) {
                skippedCount++;
                continue;
            }
            Room r(num, sType, cap, price, occInt == 1);
            if (insert(r)) {
                loadedCount++;
            } else {
                skippedCount++;
            }
        } catch (...) {
            skippedCount++;
        }
    }
    return true;
}
