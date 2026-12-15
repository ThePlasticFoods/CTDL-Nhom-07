#ifndef ROOMLOG_H
#define ROOMLOG_H

#include <string>
#include <vector>

struct LogEntry {
    int seq;
    int roomNumber;
    std::string action;    // "NHAN_PHONG" hoac "TRA_PHONG"
    std::string timestamp; // YYYY-MM-DD HH:MM:SS
    std::string note;
};

/**
 * Phan mo rong (Phuong an A): Luu nhat ky nhan/tra phong.
 * Su dung Vector luu danh sach ban ghi, ho tro loc theo so phong va luu/nap file.
 */
class RoomLog {
private:
    std::vector<LogEntry> entries;
    static std::string currentTimestamp();

public:
    void clear();
    int size() const;

    void addEntry(int roomNumber, const std::string& action, const std::string& note = "");
    const std::vector<LogEntry>& getAll() const;
    std::vector<LogEntry> getByRoom(int roomNumber) const;

    bool saveToFile(const std::string& filepath) const;
    bool loadFromFile(const std::string& filepath, int& loadedCount);
};

#endif
