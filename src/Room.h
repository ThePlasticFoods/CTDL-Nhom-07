#ifndef ROOM_H
#define ROOM_H

#include <iomanip>
#include <iostream>
#include <string>

/**
 * Cau truc du lieu cho mot phong trong khu luu tru.
 * Khoa chinh trong BST la roomNumber (so phong nguyen duong).
 */
struct Room {
    int roomNumber;
    std::string roomType;
    int capacity;
    double price;
    bool isOccupied;

    Room()
        : roomNumber(0), roomType(""), capacity(0), price(0.0), isOccupied(false) {}

    Room(int num, const std::string& type, int cap, double p, bool occupied = false)
        : roomNumber(num), roomType(type), capacity(cap), price(p), isOccupied(occupied) {}
};

inline bool isValidRoomFields(int roomNumber, const std::string& roomType, int capacity, double price) {
    return roomNumber > 0 && !roomType.empty() && capacity > 0 && price >= 0.0;
}

inline bool isValidRoom(const Room& r) {
    return isValidRoomFields(r.roomNumber, r.roomType, r.capacity, r.price);
}

inline void printRoomHeader() {
    std::cout << std::left
              << std::setw(10) << "So phong"
              << std::setw(15) << "Loai phong"
              << std::setw(12) << "Suc chua"
              << std::setw(15) << "Don gia"
              << std::setw(18) << "Trang thai" << "\n";
    std::cout << std::string(70, '-') << "\n";
}

inline void printRoomRow(const Room& r) {
    std::cout << std::left
              << std::setw(10) << r.roomNumber
              << std::setw(15) << r.roomType
              << std::setw(12) << r.capacity
              << std::setw(15) << std::fixed << std::setprecision(0) << r.price
              << std::setw(18) << (r.isOccupied ? "Dang su dung" : "Trong") << "\n";
}

#endif
