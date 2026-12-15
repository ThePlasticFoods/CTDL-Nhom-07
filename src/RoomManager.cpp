#include "RoomManager.h"

bool RoomManager::addRoom(const Room& r, std::string& errMsg) {
    if (!isValidRoom(r)) {
        errMsg = "Du lieu phong khong hop le (so phong > 0, suc chua > 0, don gia >= 0, loai phong khong rong).";
        return false;
    }
    if (!bst.insert(r)) {
        errMsg = "So phong " + std::to_string(r.roomNumber) + " da ton tai trong he thong.";
        return false;
    }
    errMsg.clear();
    return true;
}

bool RoomManager::updateRoom(int roomNumber, const std::string& newType, int newCap, double newPrice, std::string& errMsg) {
    if (!isValidRoomFields(roomNumber, newType, newCap, newPrice)) {
        errMsg = "Thong tin cap nhat khong hop le (suc chua > 0, don gia >= 0, loai phong khong rong).";
        return false;
    }
    if (bst.find(roomNumber) == nullptr) {
        errMsg = "Khong tim thay phong so " + std::to_string(roomNumber) + ".";
        return false;
    }
    if (!bst.update(roomNumber, newType, newCap, newPrice)) {
        errMsg = "Cap nhat that bai.";
        return false;
    }
    errMsg.clear();
    return true;
}

RemoveResult RoomManager::removeRoom(int roomNumber) {
    return bst.remove(roomNumber);
}

const Room* RoomManager::findRoom(int roomNumber) const {
    return bst.find(roomNumber);
}

bool RoomManager::checkIn(int roomNumber, std::string& errMsg, const std::string& note) {
    if (!bst.setOccupied(roomNumber, true, errMsg)) {
        return false;
    }
    log.addEntry(roomNumber, "NHAN_PHONG", note);
    return true;
}

bool RoomManager::checkOut(int roomNumber, std::string& errMsg, const std::string& note) {
    if (!bst.setOccupied(roomNumber, false, errMsg)) {
        return false;
    }
    log.addEntry(roomNumber, "TRA_PHONG", note);
    return true;
}

std::vector<Room> RoomManager::listAllInOrder() const {
    return bst.getAllInOrder();
}

std::vector<Room> RoomManager::findAvailableInRange(int L, int R, int minCap) const {
    return bst.findAvailableInRange(L, R, minCap);
}

BSTStats RoomManager::getStats() const {
    return bst.computeStats();
}

void RoomManager::rebuildBalanced() {
    bst.rebuildBalanced();
}

bool RoomManager::saveToFile(const std::string& filepath) const {
    return bst.saveToFile(filepath);
}

bool RoomManager::loadFromFile(const std::string& filepath, int& loadedCount, int& skippedCount) {
    return bst.loadFromFile(filepath, loadedCount, skippedCount);
}

const std::vector<LogEntry>& RoomManager::getAllLogs() const {
    return log.getAll();
}

std::vector<LogEntry> RoomManager::getLogsByRoom(int roomNumber) const {
    return log.getByRoom(roomNumber);
}

bool RoomManager::saveLogsToFile(const std::string& filepath) const {
    return log.saveToFile(filepath);
}

bool RoomManager::loadLogsFromFile(const std::string& filepath, int& loadedCount) {
    return log.loadFromFile(filepath, loadedCount);
}

int RoomManager::getHeight() const {
    return bst.height();
}

int RoomManager::getSize() const {
    return bst.size();
}

void RoomManager::resetCompareCount() const {
    bst.resetCompareCount();
}

long long RoomManager::getCompareCount() const {
    return bst.getCompareCount();
}

void RoomManager::clearAll() {
    bst.makeEmpty();
    log.clear();
}
