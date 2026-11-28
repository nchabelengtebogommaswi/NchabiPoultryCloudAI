#include <fstream>
#include "repositories/TextFileProductRepository.h"

#include <iostream>

TextFileProductRepository::TextFileProductRepository(std::filesystem::path filePath):
m_filePath(std::move(filePath))
{
}

std::vector<Product> TextFileProductRepository::getProducts() const {
    std::vector<Product> products;

    if (!std::filesystem::exists(m_filePath)) {
        return products;
    }

    std::ifstream inputFile(m_filePath);
    if (!inputFile.is_open()) {
        throw std::runtime_error("failed to open input product file");
    }

    std::string line;
    while (std::getline(inputFile, line)) {
        if (line.empty()) {
            continue;
        }

        std::string strId;
        std::string strName;
        std::string strPrice;
        std::string strQuantity;

        std::stringstream lineStream(line);
        std::getline(lineStream, strId, '|');
        std::getline(lineStream, strName, '|');
        std::getline(lineStream, strPrice, '|');
        std::getline(lineStream, strQuantity, '|');

        if (!strId.empty() && !strName.empty() && !strPrice.empty() && !strQuantity.empty()) {
            try {
                double price = std::stod(strPrice);
                int quantity = std::stoi(strQuantity);
                products.push_back({strId, strName, price, quantity});
            } catch (std::exception& e) {
                std::cerr << e.what() << std::endl;
            }
        }
    }

    return products;
}

void TextFileProductRepository::addProduct(const Product &product) {
    std::vector<Product> products = getProducts();
    products.push_back(product);
    saveProducts(products);
}

void TextFileProductRepository::saveProducts(const std::vector<Product>& products) const {
    if (!m_filePath.parent_path().empty()) {
        std::filesystem::create_directories(m_filePath.parent_path());
    }

    std::ofstream outputFile(m_filePath);
    if (!outputFile.is_open()) {
        throw std::runtime_error("failed to open output product file");
    }

    std::stringstream lineStream;
    for (const auto& product : products) {
        lineStream << product.getId() << "|";
        lineStream << product.getName() << "|";
        lineStream << product.getPrice() << "|";
        lineStream << product.getQuantity() << std::endl;
    }

    outputFile << lineStream.str();
    if (!outputFile) {
        throw std::runtime_error("failed to write output product file");
    }
}