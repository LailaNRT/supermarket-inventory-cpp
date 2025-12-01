#include "InventoryManager.h"
#include <iostream>
#include <fstream>
#include <sstream> // Parsing text files
#include <ctime>   // Used for getting the current date
#include <iomanip> 

using namespace std;

// ------------------------------------------
//          CONSTRUCTOR & HELPERS
// ------------------------------------------

InventoryManager::InventoryManager() {
    // Constructor is empty because loadData() is called manually in main()
}

// Helper: Get Current Date
string getCurrentDate() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    string date = to_string(1900 + ltm->tm_year) + "-" +
                  to_string(1 + ltm->tm_mon) + "-" +
                  to_string(ltm->tm_mday);
    return date;
}

// Helper: Find Index by ID
int InventoryManager::findItemIndex(int id) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].getId() == id) {
            return i;
        }
    }
    return -1; // Not found
}

// Helper: Generate Transaction ID
int InventoryManager::generateTransactionID() {
    if (transactionHistory.empty()) return 1001; // Start at 1001
    return transactionHistory.back().getTransactionID() + 1;
}

// ------------------------------------------
//       SYSTEM UTILITIES (File I/O)
// ------------------------------------------

void InventoryManager::saveData() {
    // 1. Save Items
    ofstream itemFile("database/output_items.txt");
    if (itemFile.is_open()) {
        for (const auto& item : items) {
            itemFile << item.toString() << endl;
        }
        itemFile.close();
    }

    // 2. Save Transactions
    ofstream transFile("database/output_transactions.txt");
    if (transFile.is_open()) {
        for (const auto& trans : transactionHistory) {
            transFile << trans.toString() << endl;
        }
        transFile.close();
    }
}

void InventoryManager::loadData() {
    items.clear();
    transactionHistory.clear();

    // 1. Load Items
    ifstream itemFile("database/input_items.txt");
    string line;
    if (itemFile.is_open()) {
        while (getline(itemFile, line)) {
            stringstream ss(line);
            string segment;
            vector<string> seglist;
            
            while (getline(ss, segment, '|')) {
                seglist.push_back(segment);
            }

            if (seglist.size() == 5) { 
                int id = stoi(seglist[0]);
                string name = seglist[1];
                int qty = stoi(seglist[2]);
                double buy = stod(seglist[3]);
                double sell = stod(seglist[4]);
                
                items.push_back(Item(id, name, qty, buy, sell));
            }
        }
        itemFile.close();
    }
    
    // 2. Load Transactions
    ifstream transFile("database/input_transactions.txt"); 
    if (transFile.is_open()) {
        while (getline(transFile, line)) {
            stringstream ss(line);
            string segment;
            vector<string> seglist;
            
            while (getline(ss, segment, '|')) {
                seglist.push_back(segment);
            }

            if (seglist.size() == 7) { 
                int tID = stoi(seglist[0]);
                int iID = stoi(seglist[1]);
                string iName = seglist[2];
                string type = seglist[3];
                int qty = stoi(seglist[4]);
                double money = stod(seglist[5]);
                string date = seglist[6];
                
                Transaction t(tID, iID, iName, type, qty, money, date);
                transactionHistory.push_back(t);
            }
        }
        transFile.close();
    }
}

// ------------------------------------------
//        PUBLIC MENU (User & Admin)
// ------------------------------------------

// Menu F-01: View Inventory
void InventoryManager::showAllItems() {
    cout << "\n--- DAFTAR STOK GUDANG ---" << endl;
    cout << left << setw(5) << "ID" 
         << left << setw(20) << "Nama Barang" 
         << right << setw(10) << "Stok" 
         << right << setw(15) << "Harga Jual" << endl;
    cout << "--------------------------------------------------" << endl;

    for (const auto& item : items) {
        cout << left << setw(5) << item.getId()
             << left << setw(20) << item.getName()
             << right << setw(10) << item.getQuantity()
             << right << setw(15) << item.getSellPrice() << endl;
    }
}

// Menu F-02: Search Item
void InventoryManager::searchItem() {
    string keyword;
    cout << "\n--- CARI BARANG (ITEM) ---" << endl;
    cout << "Masukkan ID atau Nama Barang: ";
    getline(cin, keyword); 

    cout << "\nHasil Pencarian untuk '" << keyword << "':" << endl;
    cout << "--------------------------------------------------" << endl;

    bool found = false;
    for (const auto& item : items) {
        // Check ID
        bool matchID = false;
        try {
            if (isdigit(keyword[0])) {
                int searchID = stoi(keyword);
                if (item.getId() == searchID) matchID = true;
            }
        } catch (...) {}

        // Check Name
        bool matchName = false;
        if (item.getName().find(keyword) != string::npos) {
            matchName = true;
        }

        if (matchID || matchName) {
            cout << left << setw(5) << item.getId()
                 << left << setw(20) << item.getName()
                 << right << setw(10) << item.getQuantity()
                 << right << setw(15) << item.getSellPrice() << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Barang tidak ditemukan." << endl;
    }
}

// Menu F-03 & F-04: Process Transaction (Outbound & Inbound)
void InventoryManager::processTransaction(string type) {
    int id, qty;
    
    cout << "\n--- PROSES TRANSAKSI (" << type << ") ---" << endl;
    cout << "Masukkan ID Barang: ";
    cin >> id;

    int index = findItemIndex(id);
    if (index == -1) {
        cout << "Error: Barang tidak ditemukan!" << endl;
        return;
    }

    cout << "Barang: " << items[index].getName() << endl;
    cout << "Stok Saat Ini: " << items[index].getQuantity() << endl;
    cout << "Masukkan Jumlah (Qty): ";
    cin >> qty;

    if (qty <= 0) {
        cout << "Jumlah harus lebih dari 0!" << endl;
        return;
    }

    // Logic for OUTBOUND (Sale)
    if (type == "OUTBOUND") {
        if (items[index].getQuantity() < qty) {
            cout << "Error: Stok tidak mencukupi!" << endl;
            return;
        }
        int currentQty = items[index].getQuantity();
        items[index].setQuantity(currentQty - qty);
        
        double total = qty * items[index].getSellPrice();
        cout << "Transaksi Berhasil! Total Pendapatan: Rp " << (long)total << endl;

        int tID = generateTransactionID();
        Transaction t(tID, id, items[index].getName(), type, qty, total, getCurrentDate());
        transactionHistory.push_back(t);
    }
    
    // Logic for INBOUND (Restock)
    else if (type == "INBOUND") {
        int currentQty = items[index].getQuantity();
        items[index].setQuantity(currentQty + qty);

        double total = qty * items[index].getBuyPrice();
        cout << "Restock Berhasil! Total Pengeluaran: Rp " << (long)total << endl;

        int tID = generateTransactionID();
        Transaction t(tID, id, items[index].getName(), type, qty, total, getCurrentDate());
        transactionHistory.push_back(t);
    }
}

// ------------------------------------------
//          ADMIN MENU (Restricted)
// ------------------------------------------

// Menu F-05: Search Transaction
void InventoryManager::searchTransaction() {
    string keyword;
    cout << "\n--- CARI RIWAYAT TRANSAKSI ---" << endl;
    cout << "Masukkan ID Transaksi, Tanggal (YYYY-MM-DD), atau ID Barang: ";
    getline(cin, keyword);

    cout << "\nHasil Pencarian Riwayat untuk '" << keyword << "':" << endl;
    cout << left << setw(8) << "T-ID"
         << left << setw(12) << "Tanggal"
         << left << setw(10) << "Tipe"
         << left << setw(15) << "Barang"
         << right << setw(5) << "Qty" << endl;
    cout << "------------------------------------------------------------" << endl;

    bool found = false;
    for (const auto& t : transactionHistory) {
        bool match = false;

        // 1. Cek ID Transaksi
        try {
            if (isdigit(keyword[0])) {
                if (t.getTransactionID() == stoi(keyword)) match = true;
            }
        } catch (...) {}

        // 2. Cek Tanggal
        if (t.getDate().find(keyword) != string::npos) match = true;

        // 3. Cek ID Barang dalam transaksi
         try {
            if (isdigit(keyword[0])) {
                if (t.getItemID() == stoi(keyword)) match = true;
            }
        } catch (...) {}

        if (match) {
             cout << left << setw(8) << t.getTransactionID()
                  << left << setw(12) << t.getDate()
                  << left << setw(10) << t.getType()
                  << left << setw(15) << "ID:" + to_string(t.getItemID())
                  << right << setw(5) << t.getQuantity() << endl;
             found = true;
        }
    }

    if (!found) {
        cout << "Riwayat tidak ditemukan." << endl;
    }
}

// Menu F-06: View History
void InventoryManager::showHistory() {
    cout << "\n--- RIWAYAT TRANSAKSI ---" << endl;
    cout << left << setw(8) << "T-ID"
         << left << setw(12) << "Tanggal"
         << left << setw(10) << "Tipe"
         << left << setw(15) << "Barang"
         << right << setw(5) << "Qty" << endl;
         
    for (const auto& t : transactionHistory) {
        cout << left << setw(8) << t.getTransactionID()
             << left << setw(12) << t.getDate()
             << left << setw(10) << t.getType()
             << left << setw(15) << "ID:" + to_string(t.getItemID())
             << right << setw(5) << t.getQuantity() << endl;
    }
}

// Menu 7: Void Transaction
void InventoryManager::voidTransaction() {
    int tID;
    cout << "\n--- BATALKAN TRANSAKSI (VOID) ---" << endl;
    cout << "Masukkan ID Transaksi yang akan dihapus: ";
    cin >> tID;

    int transIndex = -1;
    for (size_t i = 0; i < transactionHistory.size(); i++) {
        if (transactionHistory[i].getTransactionID() == tID) {
            transIndex = i;
            break;
        }
    }

    if (transIndex == -1) {
        cout << "Transaksi tidak ditemukan." << endl;
        return;
    }

    Transaction toVoid = transactionHistory[transIndex];
    int itemIdx = findItemIndex(toVoid.getItemID());

    if (itemIdx != -1) {
        int currentQty = items[itemIdx].getQuantity();
        
        if (toVoid.getType() == "INBOUND") {
            items[itemIdx].setQuantity(currentQty - toVoid.getQuantity());
            cout << "Reversing Inbound... Stok dikurangi." << endl;
        } 
        else if (toVoid.getType() == "OUTBOUND") {
            items[itemIdx].setQuantity(currentQty + toVoid.getQuantity());
            cout << "Reversing Outbound... Stok dikembalikan." << endl;
        }
    } else {
        cout << "Peringatan: Barang sudah dihapus dari database, hanya menghapus log transaksi." << endl;
    }

    transactionHistory.erase(transactionHistory.begin() + transIndex);
    cout << "Transaksi " << tID << " berhasil dibatalkan (VOID)." << endl;
}

// Menu F-08: Add Item
void InventoryManager::addItem() {
    int id;
    string name;
    double buyPrice, sellPrice;

    cout << "\n--- TAMBAH BARANG BARU ---" << endl;
    cout << "Masukkan ID Barang (Angka): ";
    cin >> id;
    cin.ignore(); 

    if (findItemIndex(id) != -1) {
        cout << "Error: ID Barang sudah ada!" << endl;
        return;
    }

    cout << "Nama Barang: ";
    getline(cin, name);
    cout << "Harga Beli (Modal): Rp ";
    cin >> buyPrice;
    cout << "Harga Jual: Rp ";
    cin >> sellPrice;

    Item newItem(id, name, 0, buyPrice, sellPrice);
    items.push_back(newItem);

    cout << "Sukses! Barang berhasil ditambahkan ke database." << endl;
}

// Menu F-09: Edit Item
void InventoryManager::editItem() {
    int id;
    cout << "Masukkan ID Barang yang akan diedit: ";
    cin >> id;
    cin.ignore();

    int index = findItemIndex(id);
    if (index == -1) {
        cout << "Barang tidak ditemukan!" << endl;
        return;
    }

    string newName;
    double newBuy, newSell;

    cout << "Mengedit: " << items[index].getName() << endl;
    cout << "Nama Baru (kosongkan jika tidak ubah): ";
    getline(cin, newName);
    if (!newName.empty()) items[index].setName(newName);

    cout << "Harga Beli Baru: ";
    cin >> newBuy;
    items[index].setBuyPrice(newBuy);

    cout << "Harga Jual Baru: ";
    cin >> newSell;
    items[index].setSellPrice(newSell);

    cout << "Data barang berhasil diperbarui!" << endl;
}

// Menu F-10: Delete Item
void InventoryManager::deleteItem() {
    int id;
    cout << "Masukkan ID Barang yang akan dihapus: ";
    cin >> id;

    int index = findItemIndex(id);
    if (index != -1) {
        items.erase(items.begin() + index);
        cout << "Barang telah dihapus permanen." << endl;
    } else {
        cout << "Barang tidak ditemukan." << endl;
    }
}