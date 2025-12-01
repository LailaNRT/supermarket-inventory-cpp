#include "Item.h"

// --- CONSTRUCTOR ---
// Initializes a new Item object with the provided data
Item::Item(int id, string name, int quantity, double buyPrice, double sellPrice) {
    this->id = id;
    this->name = name;
    this->quantity = quantity;
    this->buyPrice = buyPrice;
    this->sellPrice = sellPrice;
}

// --- GETTERS (Read Data) ---
int Item::getId() const { return id; }
string Item::getName() const { return name; }
int Item::getQuantity() const { return quantity; }
double Item::getBuyPrice() const { return buyPrice; }
double Item::getSellPrice() const { return sellPrice; }

// --- SETTERS (Write Data) ---
void Item::setQuantity(int newQty) { this->quantity = newQty; }
void Item::setName(string newName) { this->name = newName; }
void Item::setBuyPrice(double newPrice) { this->buyPrice = newPrice; }
void Item::setSellPrice(double newPrice) { this->sellPrice = newPrice; }

// --- FILE HELPER ---
// Example Output: "101|Indomie Goreng|50|2500.00|3500.00"
string Item::toString() const {
    return to_string(id) + "|" + 
           name + "|" + 
           to_string(quantity) + "|" + 
           to_string(buyPrice) + "|" + 
           to_string(sellPrice);
}