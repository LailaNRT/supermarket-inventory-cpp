#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>

using namespace std;

class Item {
private:
    int id;
    string name;
    int quantity;       // Current stock level
    double buyPrice;    // Modal (Harga Beli)
    double sellPrice;   // Harga Jual

public:
    // Constructor
    Item(int id, string name, int quantity, double buyPrice, double sellPrice);

    // Getters (To read private data)
    int getId() const;
    string getName() const;
    int getQuantity() const;
    double getBuyPrice() const;
    double getSellPrice() const;

    // Setters (To modify data securely)
    void setQuantity(int newQty);
    void setName(string newName);
    void setBuyPrice(double newPrice);
    void setSellPrice(double newPrice);

    // Helper: Formats item info as a single string (useful for saving to file)
    // Format: "ID|Name|Qty|Buy|Sell"
    string toString() const;
};

#endif