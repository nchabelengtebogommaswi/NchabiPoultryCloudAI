#pragma once

#include <memory>
#include "interfaces/IProductRepository.h"

class ProductService {
public:
    explicit ProductService(std::unique_ptr<IProductRepository> productRepository);
    void addProduct(const Product& product);
    std::vector<Product> getProducts() const;

private:
    std::unique_ptr<IProductRepository> m_productRepository;
};
