/* Project Pemrograman Dasar Semester Ganjil 2025/2026
Dibuat oleh:
1. 22/493835/TK/54127  | Annisa Nabila
2. 22/494095/TK/54174  | Awaliya Shabrina
3. 22/493690/TK/54095  | Laila Nur Rizqi Tasnimiyah
*/
#include <iostream>
#include <string>
#include <cstdlib> 

#include "InventoryManager.h"

using namespace std;

void showMenu(bool isAdmin) {
    system("cls"); // Clears screen for clean UI
    cout << "--------------------------------------------" << endl;
    cout << "        SISTEM INVENTORI SUPERMARKET        " << endl;
    cout << "--------------------------------------------" << endl;
    
    // --- MENU PUBLIC (Staff & Admin) ---
    cout << "1. Tampilkan Semua Barang (View Inventory)" << endl;
    cout << "2. Cari Barang (Search Item)" << endl;
    cout << "3. Transaksi Keluar (Outbound - Penjualan)" << endl;
    
    // --- MENU ADMIN ONLY ---
    if (isAdmin) {
        cout << "--- MENU ADMIN ---" << endl;
        cout << "4. Transaksi Masuk (Inbound - Restock)" << endl;
        cout << "5. Cari Transaksi (Search Transaction History)" << endl;
        cout << "6. Lihat Riwayat Transaksi (History)" << endl;
        cout << "7. Batalkan Transaksi (Void/Delete Transaction)" << endl;
        cout << "8. Tambah Barang Baru (Add Item)" << endl;
        cout << "9. Edit Data Barang (Edit Item Details)" << endl;
        cout << "10. Hapus Barang (Delete Item)" << endl;
    }

    // Use Case #9: Simpan ke output file
    cout << "0. Simpan & Keluar (Save & Exit)" << endl;
    cout << "--------------------------------------------" << endl;
    cout << "Pilih menu: ";
}

int main() {
    // 1. Setup System
    InventoryManager inventory;
    
    // Load data automatically on startup 
    cout << "Memuat data database..." << endl;
    inventory.loadData(); 

    // 2. Role Selection 
    bool isAdmin = false;
    int roleChoice;
    
    cout << "LOGIN SEBAGAI:" << endl;
    cout << "1. Admin (Supervisor)" << endl;
    cout << "2. Staff (Kasir/Gudang)" << endl;
    cout << "Pilihan: ";
    cin >> roleChoice;
    
    if (roleChoice == 1) {
        isAdmin = true;
    }

    // 3. Main Application Loop
    int choice;
    do {
        showMenu(isAdmin);
        cin >> choice;
        cin.ignore(); // Fixes getline bugs

        switch (choice) {
        case 1:
            // View Inventory
            inventory.showAllItems();
            break;
            
        case 2:
            // Search Item 
            inventory.searchItem();
            break;

        case 3:
            // Outbound Transaction (Sale)
            inventory.processTransaction("OUTBOUND");
            break;

        case 4:
            // Inbound Transaction (Restock) - Admin
            if (!isAdmin) { cout << "Akses Ditolak! Butuh Admin."; break; }
            inventory.processTransaction("INBOUND");
            break;
            
        case 5:
            // Search Transaction - Admin
            if (!isAdmin) { cout << "Akses Ditolak! Butuh Admin."; break; }
            inventory.searchTransaction();
            break;

        case 6:
            // View History - Admin
            if (!isAdmin) { cout << "Akses Ditolak! Butuh Admin."; break; }
            inventory.showHistory();
            break;

        case 7:
            // Void Transaction - Admin
            if (!isAdmin) { cout << "Akses Ditolak! Butuh Admin."; break; }
            inventory.voidTransaction();
            break;

        case 8:
            // Add Item - Admin
            if (!isAdmin) { cout << "Akses Ditolak! Butuh Admin."; break; }
            inventory.addItem();
            break;

        case 9:
            // Edit Item - Admin
            if (!isAdmin) { cout << "Akses Ditolak! Butuh Admin."; break; }
            inventory.editItem();
            break;

        case 10:
            // Delete Item - Admin
            if (!isAdmin) { cout << "Akses Ditolak! Butuh Admin."; break; }
            inventory.deleteItem();
            break;

        case 0:
            // Save Data
            inventory.saveData();
            cout << "Data berhasil disimpan. Sampai jumpa!" << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
        }

        if (choice != 0) {
            cout << "\nTekan Enter untuk kembali ke menu...";
            cin.get(); 
        }

    } while (choice != 0);

    return 0;
}