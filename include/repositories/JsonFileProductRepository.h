#pragma once
#include <filesystem>

#include "interfaces/IProductRepository.h"

class JsonFileProductRepository : public IProductRepository{
public:
    explicit JsonFileProductRepository(std::filesystem::path filePath);
    void addProduct(const Product& product) override;
    std::vector<Product> getProducts() const override;

private:
    std::filesystem::path m_filePath;
    void saveProducts(const std::vector<Product>& products) const;
};
