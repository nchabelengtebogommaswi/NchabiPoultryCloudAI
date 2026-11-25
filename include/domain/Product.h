#pragma once

#include <string>

class Product {
private:
    std::string m_id;
    std::string m_name;
    double m_price;
    int m_quantity;

public:
    Product(const std::string& p_id, const std::string& p_name, double p_price, int p_quantity);
    std::string getId() const;
    std::string getName() const;
    double getPrice() const;
    int getQuantity() const;
    void displayProduct() const;
};