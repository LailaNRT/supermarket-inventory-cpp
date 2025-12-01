# Sistem Inventori Supermarket

![Language](https://img.shields.io/badge/language-C%2B%2B-blue.svg)
![Status](https://img.shields.io/badge/status-Selesai-success.svg)

Aplikasi berbasis Console (CLI) yang dirancang untuk mengelola stok supermarket, transaksi, dan log audit secara efisien. Sistem ini dibangun menggunakan prinsip **Object-Oriented Programming (OOP)** dan menggunakan **File I/O** untuk penyimpanan data yang persisten.

---
##  Anggota Tim
1. 22/493835/TK/54127  | Annisa Nabila
2. 22/494095/TK/54174  | Awaliya Shabrina
3. 22/493690/TK/54095  | Laila Nur Rizqi Tasnimiyah
---

##  Fitur Aplikasi & Desain Sistem

Sistem ini dirancang berdasarkan pemodelan berorientasi objek yang membagi hak akses menjadi dua level utama: **Staff (User)** dan **Admin (Supervisor)**.

### Use Case Diagram
![Use Case Diagram](assets/usecase_diagram.png)

*Gambar: Visualisasi hak akses antara Staff dan Admin.*

---

###  Fitur Publik (Staff/Kasir & Admin)
* **Lihat Inventori (F-01):** Menampilkan tabel *real-time* berisi semua produk, stok terkini, dan harga jual.
* **Cari Barang (F-02):** Fitur pencarian pintar berdasarkan **ID** atau **Nama Produk**.
* **Transaksi Keluar (F-03):** Memproses penjualan ke pelanggan (Mengurangi stok, menghitung pendapatan).
* **Cari Transaksi (F-05):** Melacak riwayat transaksi masa lalu berdasarkan ID atau Tanggal.

###  Fitur Khusus Admin (Supervisor)
* **Transaksi Masuk (F-04):** Mengelola *restock* dari supplier (Menambah stok, menghitung pengeluaran modal).
* **Riwayat Audit Lengkap (F-06):** Melihat log lengkap setiap transaksi beserta waktu dan ID uniknya.
* **Batalkan Transaksi / Void (F-7):** Fitur keamanan untuk membatalkan kesalahan input. Sistem otomatis mengembalikan hitungan stok (Reverse Logic) dan menghapus log yang salah.
* **Manajemen Master Data:**
    * **Tambah Barang (F-08):** Mendaftarkan produk baru ke dalam sistem.
    * **Edit Barang (F-09):** Memperbarui nama atau harga produk.
    * **Hapus Barang (F-10):** Menghapus produk yang sudah tidak dijual (*discontinued*).
* **Simpan & Keluar (F-11):** Menyimpan data ke dalam dua file output yaitu `output_items.txt` dan `output_transactions.txt` sebelum keluar dari aplikasi.

---

###  Class Diagram (UML)
Struktur kode dibangun menggunakan prinsip OOP dengan relasi antar-kelas sebagai berikut:

![Class Diagram UML](assets/class_diagram.png)

*Gambar: Hubungan antara InventoryManager, Item, dan Transaction.*

---

##  Implementasi Teknis

### Tech Stack
* **Bahasa:** C++ (Standar 11 atau lebih baru)
* **Paradigma:** Object-Oriented Programming (OOP)
* **Penyimpanan Data:** File Teks `.txt` (File Stream)

### Struktur File
```text
├── database/               # Folder berisi file data
│   ├── input_items.txt
│   └── input_transactions.txt
├── assets/                 # Gambar untuk README ini
├── main.cpp                # Entry point aplikasi & logika Menu
├── InventoryManager.h/cpp  # Logika bisnis utama & File Handling
├── Item.h/cpp              # Struktur data Produk (Object Model)
├── Transaction.h/cpp       # Struktur data Riwayat (Object Model)
└── README.md               # Dokumentasi Proyek
````

-----

##  Cara Menjalankan

1.  **Clone repositori ini**
    ```bash
    git clone [https://github.com/LailaNRT/supermarket-inventory-cpp.git](https://github.com/UsernameAnda/supermarket-inventory-cpp.git)
    ```
2.  **Compile kode program**
    Gunakan g++ (MinGW) atau compiler C++ lainnya.
    ```bash
    g++ main.cpp InventoryManager.cpp Item.cpp Transaction.cpp -o main
    ```
3.  **Jalankan aplikasi**
    ```bash
    ./main
    ```
    *(Catatan: Pastikan file `input_items.txt` sudah ada di dalam folder `database/` sebelum menjalankan program)*

-----

##  Format Data Input/Output

Sistem menggunakan format pemisah pipa (`|`) untuk menjaga integritas pembacaan data.

**Data Barang (`output_items.txt`):**

```text
ID | Nama | Qty | Harga Beli | Harga Jual
101|Indomie|50|2500.00|3500.00
```

**Log Transaksi (`output_transactions.txt`):**

```text
TransID | ItemID | Nama | Tipe | Qty | Total Uang | Tanggal
1001|101|Indomie|INBOUND|100|250000.00|2025-12-01
```

-----

##  Tangkapan Layar

### Menu Utama & Pemilihan Role
![Antarmuka Pemilihan Role](assets/pemilihan_role.png)

![Antarmuka Menu Utama](assets/main_menu.png)

### View Inventory
![View Inventory](assets/view_inventory.png)

### Proses Transaksi (Masuk/Keluar)
![Proses Transaksi Inbound](assets/transaction_inbound.png)
![Proses Transaksi Outbound](assets/transaction_outbound.png)

### Log Riwayat Audit
![Riwayat Log](assets/history.png)

-----

**Proyek Mata Kuliah Pemrograman Dasar (2025)**
**Universitas Gadjah Mada**
