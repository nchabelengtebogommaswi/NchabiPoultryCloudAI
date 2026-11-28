#pragma once

#include <filesystem>
#include "interfaces/IProductRepository.h"

class TextFileProductRepository: public IProductRepository {
public:
    explicit TextFileProductRepository(std::filesystem::path filePath);
    void addProduct(const Product& product) override;
    std::vector<Product> getProducts() const override;

private:
    std::filesystem::path m_filePath;
    void saveProducts(const std::vector<Product>& products) const;
};