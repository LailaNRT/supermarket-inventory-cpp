#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime> 

using namespace std;

class Transaction {
private:
    int transactionID;
    int itemID;         
    string itemName;    
    string type;        
    int quantity;
    double totalMoney;  
    string dateString;  

public:
    // Constructor
    Transaction(int tID, int iID, string iName, string type, int qty, double money, string date);

    // Getters
    int getTransactionID() const;
    string getType() const;
    string getDate() const;
    int getItemID() const;
    string getItemName() const; 
    int getQuantity() const;
    double getTotalMoney() const;
    
    string toString() const;
};

#endif