#include "Transaction.h"

// --- CONSTRUCTOR ---
Transaction::Transaction(int tID, int iID, string iName, string type, int qty, double money, string date) {
    this->transactionID = tID;
    this->itemID = iID;
    this->itemName = iName;
    this->type = type;         // "INBOUND" or "OUTBOUND"
    this->quantity = qty;
    this->totalMoney = money;
    this->dateString = date;
}

// --- GETTERS ---
string Transaction::getItemName() const { return itemName; }
int Transaction::getTransactionID() const { return transactionID; }
string Transaction::getType() const { return type; }
string Transaction::getDate() const { return dateString; }
int Transaction::getItemID() const { return itemID; }
int Transaction::getQuantity() const { return quantity; }
double Transaction::getTotalMoney() const { return totalMoney; }

// --- FILE HELPER ---
// Example Output: "5001|101|Indomie|OUTBOUND|5|17500.00|2025-10-30"
string Transaction::toString() const {
    return to_string(transactionID) + "|" +
           to_string(itemID) + "|" +
           itemName + "|" +
           type + "|" +
           to_string(quantity) + "|" +
           to_string(totalMoney) + "|" +
           dateString;
}