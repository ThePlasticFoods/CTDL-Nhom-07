#include "RoomManager.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

static void clearInputLine() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readInt(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            clearInputLine();
            return val;
        }
        std::cout << "Gia tri khong hop le. Vui long nhap so nguyen.\n";
        clearInputLine();
    }
}

static double readDouble(const std::string& prompt) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            clearInputLine();
            return val;
        }
        std::cout << "Gia tri khong hop le. Vui long nhap so thuc.\n";
        clearInputLine();
    }
}

static std::string readLine(const std::string& prompt) {
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    return s;
}

static void printLogs(const std::vector<LogEntry>& logs) {
    if (logs.empty()) {
        std::cout << "Chua co ban ghi nhat ky nao.\n";
        return;
    }
    std::cout << std::left
              << std::setw(6) << "STT"
              << std::setw(10) << "SoPhong"
              << std::setw(14) << "HanhDong"
              << std::setw(22) << "ThoiGian"
              << "GhiChu\n";
    std::cout << std::string(70, '-') << "\n";
    for (size_t i = 0; i < logs.size(); ++i) {
        std::cout << std::left
                  << std::setw(6) << logs[i].seq
                  << std::setw(10) << logs[i].roomNumber
                  << std::setw(14) << logs[i].action
                  << std::setw(22) << logs[i].timestamp
                  << logs[i].note << "\n";
    }
}

static void printMenu() {
    std::cout << "\n========== QUAN LY PHONG LUU TRU (BST - DE 07) ==========\n";
    std::cout << "1. Them phong moi\n";
    std::cout << "2. Sua thong tin phong (giu nguyen so phong)\n";
    std::cout << "3. Xoa phong theo so phong\n";
    std::cout << "4. Tra cuu phong theo so phong\n";
    std::cout << "5. Nhan phong (Check-in)\n";
    std::cout << "6. Tra phong (Check-out)\n";
    std::cout << "7. Liet ke tat ca phong tang dan (In-order)\n";
    std::cout << "8. Tim phong trong trong doan [L, R] du suc chua\n";
    std::cout << "9. Thong ke (theo loai, ty le su dung, don gia thap nhat)\n";
    std::cout << "10. Luu du lieu phong ra file\n";
    std::cout << "11. Nap du lieu phong tu file\n";
    std::cout << "12. Xay dung lai cay can bang tu day In-order\n";
    std::cout << "13. [Mo rong] Xem nhat ky nhan/tra phong (tat ca / theo phong)\n";
    std::cout << "14. [Mo rong] Luu / Nap file nhat ky nhan/tra phong\n";
    std::cout << "0. Thoat\n";
    std::cout << "=========================================================\n";
}

int main() {
    RoomManager manager;
    std::string defaultRoomFile = "../data/rooms.txt";
    std::string defaultLogFile = "../data/room_logs.txt";

    int choice = -1;
    while (choice != 0) {
        printMenu();
        std::cout << "[Cay BST: " << manager.getSize()
                  << " phong | Chieu cao h = " << manager.getHeight()
                  << " | Nhat ky: " << manager.getAllLogs().size() << " ban ghi]\n";
        choice = readInt("Chon chuc nang: ");

        switch (choice) {
            case 1: {
                int num = readInt("So phong (> 0): ");
                std::string type = readLine("Loai phong (VD: Single, Double, VIP): ");
                int cap = readInt("Suc chua (> 0): ");
                double price = readDouble("Don gia (>= 0): ");
                std::string err;
                if (manager.addRoom(Room(num, type, cap, price, false), err)) {
                    std::cout << "Them phong " << num << " thanh cong.\n";
                } else {
                    std::cout << "Loi: " << err << "\n";
                }
                break;
            }
            case 2: {
                int num = readInt("Nhap so phong can sua: ");
                std::string type = readLine("Loai phong moi: ");
                int cap = readInt("Suc chua moi (> 0): ");
                double price = readDouble("Don gia moi (>= 0): ");
                std::string err;
                if (manager.updateRoom(num, type, cap, price, err)) {
                    std::cout << "Cap nhat phong " << num << " thanh cong.\n";
                } else {
                    std::cout << "Loi: " << err << "\n";
                }
                break;
            }
            case 3: {
                int num = readInt("Nhap so phong can xoa: ");
                RemoveResult res = manager.removeRoom(num);
                if (res == REMOVE_OK) {
                    std::cout << "Da xoa phong " << num << ".\n";
                } else if (res == REMOVE_OCCUPIED) {
                    std::cout << "Tu choi xoa: Phong " << num << " dang duoc su dung.\n";
                } else {
                    std::cout << "Khong tim thay phong " << num << ".\n";
                }
                break;
            }
            case 4: {
                int num = readInt("Nhap so phong can tra cuu: ");
                manager.resetCompareCount();
                const Room* r = manager.findRoom(num);
                if (r != nullptr) {
                    printRoomHeader();
                    printRoomRow(*r);
                } else {
                    std::cout << "Khong tim thay phong " << num << ".\n";
                }
                std::cout << "(So phep so sanh khoa: " << manager.getCompareCount() << ")\n";
                break;
            }
            case 5: {
                int num = readInt("Nhap so phong nhan (Check-in): ");
                std::string note = readLine("Ghi chu (co the Enter bo qua): ");
                std::string err;
                if (manager.checkIn(num, err, note)) {
                    std::cout << "Nhan phong " << num << " thanh cong (da ghi nhat ky).\n";
                } else {
                    std::cout << "Tu choi: " << err << "\n";
                }
                break;
            }
            case 6: {
                int num = readInt("Nhap so phong tra (Check-out): ");
                std::string note = readLine("Ghi chu (co the Enter bo qua): ");
                std::string err;
                if (manager.checkOut(num, err, note)) {
                    std::cout << "Tra phong " << num << " thanh cong (da ghi nhat ky).\n";
                } else {
                    std::cout << "Tu choi: " << err << "\n";
                }
                break;
            }
            case 7: {
                std::vector<Room> list = manager.listAllInOrder();
                if (list.empty()) {
                    std::cout << "Danh sach phong dang rong.\n";
                } else {
                    printRoomHeader();
                    for (size_t i = 0; i < list.size(); ++i) {
                        printRoomRow(list[i]);
                    }
                }
                break;
            }
            case 8: {
                int L = readInt("Nhap L: ");
                int R = readInt("Nhap R: ");
                int minCap = readInt("Suc chua toi thieu (> 0): ");
                manager.resetCompareCount();
                std::vector<Room> res = manager.findAvailableInRange(L, R, minCap);
                if (res.empty()) {
                    std::cout << "Khong co phong trong nao thoa man trong [" << L << ", " << R << "].\n";
                } else {
                    printRoomHeader();
                    for (size_t i = 0; i < res.size(); ++i) {
                        printRoomRow(res[i]);
                    }
                }
                std::cout << "(So phep so sanh khoa: " << manager.getCompareCount() << ")\n";
                break;
            }
            case 9: {
                BSTStats st = manager.getStats();
                std::cout << "Tong so phong: " << st.totalRooms << "\n";
                std::cout << "Dang su dung: " << st.occupiedRooms
                          << " (" << std::fixed << std::setprecision(2) << st.occupancyRate << "%)\n";
                std::cout << "\nThong ke theo loai phong:\n";
                for (size_t i = 0; i < st.typeCounts.size(); ++i) {
                    std::cout << " - " << st.typeCounts[i].roomType
                              << ": " << st.typeCounts[i].totalCount << " phong"
                              << " (Dang su dung: " << st.typeCounts[i].occupiedCount << ")\n";
                }
                if (!st.cheapestRooms.empty()) {
                    std::cout << "\nCac phong co don gia thap nhat (" << std::setprecision(0) << st.minPrice << "):\n";
                    printRoomHeader();
                    for (size_t i = 0; i < st.cheapestRooms.size(); ++i) {
                        printRoomRow(st.cheapestRooms[i]);
                    }
                }
                break;
            }
            case 10: {
                std::string path = readLine("Duong dan file luu (Enter de dung " + defaultRoomFile + "): ");
                if (path.empty()) path = defaultRoomFile;
                if (manager.saveToFile(path)) {
                    std::cout << "Da luu du lieu thanh cong vao " << path << "\n";
                } else {
                    std::cout << "Khong the mo file de ghi.\n";
                }
                break;
            }
            case 11: {
                std::string path = readLine("Duong dan file nap (Enter de dung " + defaultRoomFile + "): ");
                if (path.empty()) path = defaultRoomFile;
                int loaded = 0, skipped = 0;
                if (manager.loadFromFile(path, loaded, skipped)) {
                    std::cout << "Nap thanh cong " << loaded << " phong (bo qua " << skipped << " dong loi/trung).\n";
                } else {
                    std::cout << "Khong the mo file de doc.\n";
                }
                break;
            }
            case 12: {
                int oldH = manager.getHeight();
                manager.rebuildBalanced();
                int newH = manager.getHeight();
                std::cout << "Da xay dung lai cay can bang. Chieu cao h: " << oldH << " -> " << newH << "\n";
                break;
            }
            case 13: {
                int sub = readInt("1. Xem tat ca nhat ky | 2. Loc theo so phong: ");
                if (sub == 1) {
                    printLogs(manager.getAllLogs());
                } else if (sub == 2) {
                    int num = readInt("Nhap so phong can xem nhat ky: ");
                    printLogs(manager.getLogsByRoom(num));
                } else {
                    std::cout << "Lua chon khong hop le.\n";
                }
                break;
            }
            case 14: {
                int sub = readInt("1. Luu nhat ky ra file | 2. Nap nhat ky tu file: ");
                if (sub != 1 && sub != 2) {
                    std::cout << "Lua chon khong hop le.\n";
                    break;
                }
                std::string path = readLine("Duong dan file (Enter de dung " + defaultLogFile + "): ");
                if (path.empty()) path = defaultLogFile;
                if (sub == 1) {
                    if (manager.saveLogsToFile(path)) {
                        std::cout << "Da luu nhat ky vao " << path << "\n";
                    } else {
                        std::cout << "Khong mo duoc file.\n";
                    }
                } else {
                    int cnt = 0;
                    if (manager.loadLogsFromFile(path, cnt)) {
                        std::cout << "Da nap " << cnt << " ban ghi nhat ky.\n";
                    } else {
                        std::cout << "Khong mo duoc file.\n";
                    }
                }
                break;
            }
            case 0:
                std::cout << "Tam biet!\n";
                break;
            default:
                std::cout << "Lua chon khong hop le.\n";
                break;
        }
    }
    return 0;
}
