#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <exception>
#include "domain/Product.h"
#include "repositories/JsonFileProductRepository.h"
#include "repositories/TextFileProductRepository.h"
#include "services/ProductService.h"

int main() {

    try {
        const char* testPath = "data/product_inventory.json";
        std::filesystem::path filePath(testPath);

        auto jsonFileProductRepository = std::make_unique<JsonFileProductRepository>(filePath);
        ProductService productService(std::move(jsonFileProductRepository));
        auto currentProducts = productService.getProducts();

        if (currentProducts.empty()) {
            productService.addProduct({"CHK-B001", "broiler chicken", 49.99, 50});
            productService.addProduct({"CHK-L001", "layer chicken", 49.99, 50});
            productService.addProduct({"EGG001", "EGGS", 25.50, 20});
        }

        productService.addProduct({"TUR001", "Free Range Turkey", 180.00, 15});

        for (auto& product: productService.getProducts()) {
            product.displayProduct();
        }

    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
