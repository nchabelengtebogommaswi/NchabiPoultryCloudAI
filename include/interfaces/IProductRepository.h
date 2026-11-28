#pragma once
#include <vector>

#include "domain/Product.h"

class IProductRepository {
public:
    virtual ~IProductRepository() = default;
    virtual void addProduct(const Product& product) = 0;
    virtual std::vector<Product> getProducts() const = 0;
};