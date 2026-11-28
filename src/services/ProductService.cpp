#include <algorithm>
#include "services/ProductService.h"

ProductService::ProductService(std::unique_ptr<IProductRepository> productRepository):
m_productRepository(std::move(productRepository))
{
    if (m_productRepository == nullptr) {
        throw std::runtime_error("product repository is null");
    }
}

std::vector<Product> ProductService::getProducts() const {
    return m_productRepository->getProducts();
}

void ProductService::addProduct(const Product& product) {
    std::vector<Product> products = m_productRepository->getProducts();

    auto duplicateSearch = std::find_if(
        products.begin(),
        products.end(),
         [&product](const Product& originalProduct) {
             return originalProduct.getId() == product.getId();
         }
        );
    if (duplicateSearch != products.end()) {
        throw std::runtime_error("product already exists");
    }
    m_productRepository->addProduct(product);
}