#include "RoomLog.h"
#include <ctime>
#include <fstream>
#include <sstream>

std::string RoomLog::currentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm localTm{};
#if defined(_WIN32)
    localtime_s(&localTm, &now);
#else
    localtime_r(&now, &localTm);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &localTm);
    return std::string(buf);
}

void RoomLog::clear() {
    entries.clear();
}

int RoomLog::size() const {
    return static_cast<int>(entries.size());
}

void RoomLog::addEntry(int roomNumber, const std::string& action, const std::string& note) {
    LogEntry e;
    e.seq = static_cast<int>(entries.size()) + 1;
    e.roomNumber = roomNumber;
    e.action = action;
    e.timestamp = currentTimestamp();
    e.note = note;
    entries.push_back(e);
}

const std::vector<LogEntry>& RoomLog::getAll() const {
    return entries;
}

std::vector<LogEntry> RoomLog::getByRoom(int roomNumber) const {
    std::vector<LogEntry> result;
    for (size_t i = 0; i < entries.size(); ++i) {
        if (entries[i].roomNumber == roomNumber) {
            result.push_back(entries[i]);
        }
    }
    return result;
}

bool RoomLog::saveToFile(const std::string& filepath) const {
    std::ofstream out(filepath);
    if (!out.is_open()) {
        return false;
    }
    for (size_t i = 0; i < entries.size(); ++i) {
        out << entries[i].seq << "|"
            << entries[i].roomNumber << "|"
            << entries[i].action << "|"
            << entries[i].timestamp << "|"
            << entries[i].note << "\n";
    }
    return true;
}

bool RoomLog::loadFromFile(const std::string& filepath, int& loadedCount) {
    std::ifstream in(filepath);
    if (!in.is_open()) {
        return false;
    }
    entries.clear();
    loadedCount = 0;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::stringstream ss(line);
        std::string sSeq, sRoom, sAct, sTime, sNote;
        if (!std::getline(ss, sSeq, '|') ||
            !std::getline(ss, sRoom, '|') ||
            !std::getline(ss, sAct, '|') ||
            !std::getline(ss, sTime, '|')) {
            continue;
        }
        std::getline(ss, sNote); // note co the rong
        try {
            LogEntry e;
            e.seq = std::stoi(sSeq);
            e.roomNumber = std::stoi(sRoom);
            e.action = sAct;
            e.timestamp = sTime;
            e.note = sNote;
            entries.push_back(e);
            loadedCount++;
        } catch (...) {
            continue;
        }
    }
    return true;
}
