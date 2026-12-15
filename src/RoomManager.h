#ifndef ROOMMANAGER_H
#define ROOMMANAGER_H

#include "RoomBST.h"
#include "RoomLog.h"
#include <string>
#include <vector>

/**
 * Lop dieu phoi nghiep vu (Nguoi 3):
 * - Ket hop RoomBST va RoomLog (luu nhat ky nhan/tra phong).
 */
class RoomManager {
private:
    RoomBST bst;
    RoomLog log;

public:
    bool addRoom(const Room& r, std::string& errMsg);
    bool updateRoom(int roomNumber, const std::string& newType, int newCap, double newPrice, std::string& errMsg);
    RemoveResult removeRoom(int roomNumber);
    const Room* findRoom(int roomNumber) const;

    bool checkIn(int roomNumber, std::string& errMsg, const std::string& note = "");
    bool checkOut(int roomNumber, std::string& errMsg, const std::string& note = "");

    std::vector<Room> listAllInOrder() const;
    std::vector<Room> findAvailableInRange(int L, int R, int minCap) const;
    BSTStats getStats() const;
    void rebuildBalanced();

    bool saveToFile(const std::string& filepath) const;
    bool loadFromFile(const std::string& filepath, int& loadedCount, int& skippedCount);

    // Mo rong: Nhat ky nhan/tra phong
    const std::vector<LogEntry>& getAllLogs() const;
    std::vector<LogEntry> getLogsByRoom(int roomNumber) const;
    bool saveLogsToFile(const std::string& filepath) const;
    bool loadLogsFromFile(const std::string& filepath, int& loadedCount);

    // Ham do hieu nang
    int getHeight() const;
    int getSize() const;
    void resetCompareCount() const;
    long long getCompareCount() const;
    void clearAll();
};

#endif
