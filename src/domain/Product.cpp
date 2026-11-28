#include <iostream>
#include <stdexcept>
#include "domain/Product.h"

Product::Product(const std::string& p_id, const std::string& p_name, double p_price, int p_quantity):
m_id(p_id), m_name(p_name), m_price(p_price),m_quantity(p_quantity)
{
    if (m_id.empty()) {
        throw std::invalid_argument("Product ID cannot be empty");
    }

    if (m_name.empty()) {
        throw std::invalid_argument("Product Name cannot be empty");
    }

    if (m_price < 0.0) {
        throw std::invalid_argument("Product Price cannot be negative");
    }

    if (m_quantity < 0) {
        throw std::invalid_argument("Product Quantity cannot be negative");
    }
}

std::string Product::getId() const {
    return m_id;
}

std::string Product::getName() const {
    return m_name;
}

double Product::getPrice() const {
    return m_price;
}

int Product::getQuantity() const {
    return m_quantity;
}

void Product::displayProduct() const {
    std::cout << "Product ID: " << m_id << std::endl;
    std::cout << "Product Name: " << m_name << std::endl;
    std::cout << "Product Price: " << m_price << std::endl;
    std::cout << "Product Quantity: " << m_quantity << std::endl;
    std::cout << std::endl;
}
