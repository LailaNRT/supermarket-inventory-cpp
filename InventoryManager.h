#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H

#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <iomanip> 

#include "Item.h"
#include "Transaction.h"

using namespace std;

class InventoryManager {
private:
    // Database Vectors
    vector<Item> items;
    vector<Transaction> transactionHistory;

    // Helper functions (Private)
    int findItemIndex(int id);
    int generateTransactionID();

public:
    // Constructor
    InventoryManager();

    // --- SYSTEM UTILITIES (Menu 0 & Startup) ---
    void loadData(); 
    void saveData(); 

    // ------------------------------------------
    //       PUBLIC MENU (Staff & Admin)
    // ------------------------------------------
    
    // Menu 1: View Inventory
    void showAllItems();
    
    // Menu 2: Search Item
    void searchItem(); 

    // Menu 3 (Outbound) & Menu 4 (Inbound): 
    // This single function handles both logic types.
    void processTransaction(string type);

    // ------------------------------------------
    //           ADMIN MENU (Restricted)
    // ------------------------------------------

    // Menu 5: Search Transaction History
    void searchTransaction();

    // Menu 6: View Transaction History
    void showHistory();      

    // Menu 7: Void/Delete Transaction
    void voidTransaction();  

    // Menu 8: Add Item
    void addItem();     

    // Menu 9: Edit Item
    void editItem();    

    // Menu 10: Delete Item
    void deleteItem();  

};

#endif