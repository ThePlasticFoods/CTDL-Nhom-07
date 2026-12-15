#include "RoomBST.h"

RoomBST::RoomBST() : root(nullptr), nodeCount(0), compareCount(0) {}

RoomBST::~RoomBST() {
    makeEmpty();
}

bool RoomBST::isEmpty() const {
    return root == nullptr;
}

int RoomBST::size() const {
    return nodeCount;
}

void RoomBST::resetCompareCount() const {
    compareCount = 0;
}

long long RoomBST::getCompareCount() const {
    return compareCount;
}

void RoomBST::makeEmpty() {
    makeEmpty(root);
    nodeCount = 0;
}

void RoomBST::makeEmpty(BinaryNode*& t) {
    if (t == nullptr) {
        return;
    }
    makeEmpty(t->left);
    makeEmpty(t->right);
    delete t;
    t = nullptr;
}

int RoomBST::height() const {
    return height(root);
}

int RoomBST::height(BinaryNode* t) const {
    if (t == nullptr) {
        return -1;
    }
    int hl = height(t->left);
    int hr = height(t->right);
    return 1 + (hl > hr ? hl : hr);
}

bool RoomBST::insert(const Room& r) {
    if (!isValidRoom(r)) {
        return false;
    }
    return insert(r, root);
}

bool RoomBST::insert(const Room& r, BinaryNode*& t) {
    if (t == nullptr) {
        t = new BinaryNode(r, nullptr, nullptr);
        nodeCount++;
        return true;
    }
    compareCount++;
    if (r.roomNumber < t->data.roomNumber) {
        return insert(r, t->left);
    }
    compareCount++;
    if (r.roomNumber > t->data.roomNumber) {
        return insert(r, t->right);
    }
    return false; // Trung so phong
}

RoomBST::BinaryNode* RoomBST::findMin(BinaryNode* t) const {
    if (t == nullptr) {
        return nullptr;
    }
    while (t->left != nullptr) {
        t = t->left;
    }
    return t;
}

RoomBST::BinaryNode* RoomBST::search(int roomNumber, BinaryNode* t) const {
    if (t == nullptr) {
        return nullptr;
    }
    compareCount++;
    if (roomNumber < t->data.roomNumber) {
        return search(roomNumber, t->left);
    }
    compareCount++;
    if (roomNumber > t->data.roomNumber) {
        return search(roomNumber, t->right);
    }
    return t;
}

const Room* RoomBST::find(int roomNumber) const {
    if (roomNumber <= 0) {
        return nullptr;
    }
    BinaryNode* node = search(roomNumber, root);
    return (node != nullptr) ? &(node->data) : nullptr;
}

bool RoomBST::update(int roomNumber, const std::string& newType, int newCap, double newPrice) {
    if (!isValidRoomFields(roomNumber, newType, newCap, newPrice)) {
        return false;
    }
    BinaryNode* node = search(roomNumber, root);
    if (node == nullptr) {
        return false;
    }
    // Giu nguyen khoa roomNumber
    node->data.roomType = newType;
    node->data.capacity = newCap;
    node->data.price = newPrice;
    return true;
}

RemoveResult RoomBST::remove(int roomNumber) {
    if (roomNumber <= 0) {
        return REMOVE_NOT_FOUND;
    }
    RemoveResult result = REMOVE_NOT_FOUND;
    remove(roomNumber, root, result);
    return result;
}

void RoomBST::remove(int roomNumber, BinaryNode*& t, RemoveResult& result) {
    if (t == nullptr) {
        result = REMOVE_NOT_FOUND;
        return;
    }
    compareCount++;
    if (roomNumber < t->data.roomNumber) {
        remove(roomNumber, t->left, result);
        return;
    }
    compareCount++;
    if (roomNumber > t->data.roomNumber) {
        remove(roomNumber, t->right, result);
        return;
    }

    // Da tim thay nut can xoa
    if (t->data.isOccupied) {
        result = REMOVE_OCCUPIED;
        return;
    }

    if (t->left != nullptr && t->right != nullptr) {
        // Nut 2 con: thay bang nut nho nhat tren cay con phai
        BinaryNode* minRight = findMin(t->right);
        t->data = minRight->data;
        minRight->data.isOccupied = false;
        RemoveResult subRes = REMOVE_NOT_FOUND;
        remove(t->data.roomNumber, t->right, subRes);
        result = REMOVE_OK;
    } else {
        // Nut la hoac nut 1 con
        BinaryNode* old = t;
        t = (t->left != nullptr) ? t->left : t->right;
        delete old;
        nodeCount--;
        result = REMOVE_OK;
    }
}

bool RoomBST::setOccupied(int roomNumber, bool occupied, std::string& errMsg) {
    BinaryNode* node = search(roomNumber, root);
    if (node == nullptr) {
        errMsg = "Khong tim thay phong so " + std::to_string(roomNumber) + ".";
        return false;
    }
    if (occupied && node->data.isOccupied) {
        errMsg = "Phong " + std::to_string(roomNumber) + " dang duoc su dung, khong the nhan phong.";
        return false;
    }
    if (!occupied && !node->data.isOccupied) {
        errMsg = "Phong " + std::to_string(roomNumber) + " dang trong, khong the tra phong.";
        return false;
    }
    node->data.isOccupied = occupied;
    errMsg.clear();
    return true;
}
