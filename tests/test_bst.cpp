#include "../src/RoomManager.h"
#include <cassert>
#include <cstdio>
#include <iostream>
#include <vector>

static void testEmptyAndSingleNode() {
    RoomManager mgr;
    assert(mgr.getSize() == 0);
    assert(mgr.getHeight() == -1);
    assert(mgr.listAllInOrder().empty());
    assert(mgr.findRoom(101) == nullptr);
    assert(mgr.removeRoom(101) == REMOVE_NOT_FOUND);

    std::string err;
    assert(mgr.addRoom(Room(101, "Single", 2, 500000, false), err));
    assert(mgr.getSize() == 1);
    assert(mgr.getHeight() == 0);
    assert(mgr.removeRoom(101) == REMOVE_OK);
    assert(mgr.getSize() == 0);
    assert(mgr.getHeight() == -1);
    std::cout << "[PASS] testEmptyAndSingleNode\n";
}

static void testValidationAndDuplicates() {
    RoomManager mgr;
    std::string err;

    assert(!mgr.addRoom(Room(0, "Single", 2, 500000), err));
    assert(!mgr.addRoom(Room(101, "Single", 0, 500000), err));
    assert(!mgr.addRoom(Room(101, "Single", 2, -100), err));
    assert(!mgr.addRoom(Room(101, "", 2, 500000), err));

    assert(mgr.addRoom(Room(101, "Single", 2, 500000), err));
    assert(!mgr.addRoom(Room(101, "Double", 4, 800000), err));

    assert(!mgr.updateRoom(101, "Double", -1, 800000, err));
    assert(!mgr.updateRoom(101, "Double", 4, -50, err));
    assert(mgr.updateRoom(101, "Double", 4, 800000, err));
    assert(mgr.findRoom(101)->roomType == "Double");
    assert(mgr.findRoom(101)->price == 800000);

    std::cout << "[PASS] testValidationAndDuplicates\n";
}

static void testCheckInOutDeleteAndLogExtension() {
    RoomManager mgr;
    std::string err;
    /*
            200 (goc)
           /   \
         100   300
         / \     \
       50  150   350
    */
    assert(mgr.addRoom(Room(200, "VIP", 4, 1200000, false), err));
    assert(mgr.addRoom(Room(100, "Single", 2, 500000, false), err));
    assert(mgr.addRoom(Room(300, "Double", 3, 700000, false), err));
    assert(mgr.addRoom(Room(50, "Single", 1, 400000, false), err));
    assert(mgr.addRoom(Room(150, "Single", 2, 500000, false), err));
    assert(mgr.addRoom(Room(350, "Family", 6, 1100000, false), err));

    // Check-in / Check-out + Nhat ky
    assert(!mgr.checkOut(200, err));
    assert(mgr.checkIn(200, err, "Khach A"));
    assert(!mgr.checkIn(200, err));
    assert(mgr.removeRoom(200) == REMOVE_OCCUPIED); // Khong xoa phong dang su dung
    assert(mgr.checkOut(200, err, "Khach A tra"));

    // Kiem tra nhat ky
    assert(mgr.getAllLogs().size() == 2);
    assert(mgr.getLogsByRoom(200).size() == 2);
    assert(mgr.getLogsByRoom(200)[0].action == "NHAN_PHONG");
    assert(mgr.getLogsByRoom(200)[1].action == "TRA_PHONG");
    assert(mgr.saveLogsToFile("../data/room_logs_test.txt"));
    int loadedLogs = 0;
    assert(mgr.loadLogsFromFile("../data/room_logs_test.txt", loadedLogs));
    assert(loadedLogs == 2);
    std::remove("../data/room_logs_test.txt");

    // Xoa nut la (50), nut 1 con (300), nut 2 con & nut goc (200)
    assert(mgr.removeRoom(50) == REMOVE_OK);
    assert(mgr.removeRoom(300) == REMOVE_OK);
    assert(mgr.removeRoom(200) == REMOVE_OK);
    assert(mgr.getSize() == 3);

    std::vector<Room> all = mgr.listAllInOrder();
    assert(all.size() == 3);
    assert(all[0].roomNumber == 100);
    assert(all[1].roomNumber == 150);
    assert(all[2].roomNumber == 350);

    std::cout << "[PASS] testCheckInOutDeleteAndLogExtension\n";
}

static void testRangeSearchStatsAndFileIO() {
    RoomManager mgr;
    int loaded = 0, skipped = 0;
    assert(mgr.loadFromFile("../data/rooms.txt", loaded, skipped));
    assert(loaded == 8 && skipped == 0);

    // Tim phong trong trong [100, 210] du suc chua >= 3
    std::vector<Room> res = mgr.findAvailableInRange(100, 210, 3);
    assert(res.size() == 2);
    assert(res[0].roomNumber == 108);
    assert(res[1].roomNumber == 205);

    // Khoang khong co ket qua
    assert(mgr.findAvailableInRange(900, 999, 1).empty());

    // Thong ke
    BSTStats st = mgr.getStats();
    assert(st.totalRooms == 8);
    assert(st.occupiedRooms == 2);
    assert(st.minPrice == 450000);
    assert(st.cheapestRooms.size() == 3);

    // Luu va nap lai
    assert(mgr.saveToFile("../data/rooms_out_test.txt"));
    RoomManager mgr2;
    assert(mgr2.loadFromFile("../data/rooms_out_test.txt", loaded, skipped));
    assert(loaded == 8);
    std::remove("../data/rooms_out_test.txt");

    std::cout << "[PASS] testRangeSearchStatsAndFileIO\n";
}

static void testWorstCaseSkewedAndRebuildBenchmark() {
    RoomManager mgr;
    std::string err;
    const int N = 63;

    // Nhap so phong tang dan -> cay lech hoan toan O(n)
    for (int i = 1; i <= N; ++i) {
        assert(mgr.addRoom(Room(i * 10, (i % 2 == 0 ? "Double" : "Single"), 2, 500000, false), err));
    }
    int hBefore = mgr.getHeight();
    assert(hBefore == N - 1); // 62

    mgr.resetCompareCount();
    for (int i = 1; i <= N; ++i) {
        assert(mgr.findRoom(i * 10) != nullptr);
    }
    for (int q = 0; q < 10; ++q) {
        mgr.findAvailableInRange(200, 400, 2);
    }
    long long cmpBefore = mgr.getCompareCount();

    mgr.rebuildBalanced();
    int hAfter = mgr.getHeight();
    assert(hAfter == 5);

    mgr.resetCompareCount();
    for (int i = 1; i <= N; ++i) {
        assert(mgr.findRoom(i * 10) != nullptr);
    }
    for (int q = 0; q < 10; ++q) {
        mgr.findAvailableInRange(200, 400, 2);
    }
    long long cmpAfter = mgr.getCompareCount();
    assert(cmpAfter < cmpBefore);

    std::cout << "[PASS] testWorstCaseSkewedAndRebuildBenchmark\n";
    std::cout << "       N = " << N << " (nhap tang dan)\n"
              << "       Truoc rebuild: h = " << hBefore << ", tong so sanh = " << cmpBefore << "\n"
              << "       Sau rebuild  : h = " << hAfter << ", tong so sanh = " << cmpAfter << "\n";
}

int main() {
    testEmptyAndSingleNode();
    testValidationAndDuplicates();
    testCheckInOutDeleteAndLogExtension();
    testRangeSearchStatsAndFileIO();
    testWorstCaseSkewedAndRebuildBenchmark();
    std::cout << "\nTat ca test cases De 07 da PASS 100%!\n";
    return 0;
}
