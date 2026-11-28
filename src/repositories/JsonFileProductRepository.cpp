#include <fstream>
#include <nlohmann/json.hpp>
#include "repositories/JsonFileProductRepository.h"

JsonFileProductRepository::JsonFileProductRepository(std::filesystem::path filePath):
m_filePath(std::move(filePath))
{
}

std::vector<Product> JsonFileProductRepository::getProducts() const {
    std::vector<Product> products;

    if (!std::filesystem::exists(m_filePath)) {
        return products;
    }

    std::ifstream inputFile(m_filePath);
    if (!inputFile.is_open()) {
        throw std::runtime_error("Could not open file for reading");
    }

    nlohmann::json jsonData;
    inputFile >> jsonData;
    if (!jsonData.is_array()) {
        throw std::runtime_error("Could not parse JSON file, file must be an array");
    }

    for (const auto& productJson : jsonData) {
        Product product(
            productJson.at("id").get<std::string>(),
            productJson.at("name").get<std::string>(),
            productJson.at("price").get<double>(),
            productJson.at("quantity").get<int>()
        );
        products.push_back(product);
    }

    return products;
}

void JsonFileProductRepository::addProduct(const Product& product) {
    std::vector<Product> products = getProducts();
    products.push_back(product);
    saveProducts(products);
}

void JsonFileProductRepository::saveProducts(const std::vector<Product>& products) const {
    if (!m_filePath.parent_path().empty()) {
        std::filesystem::create_directories(m_filePath.parent_path());
    }

    std::ofstream outputFile(m_filePath);
    if (!outputFile.is_open()) {
        throw std::runtime_error("Could not open file for writing");
    }

    nlohmann::json jsonData = nlohmann::json::array();
    for (const auto& product : products) {

        nlohmann::json jsonProduct;
        jsonProduct["id"] = product.getId();
        jsonProduct["name"] = product.getName();
        jsonProduct["price"] = product.getPrice();
        jsonProduct["quantity"] = product.getQuantity();

        jsonData.push_back(jsonProduct);
    }

    outputFile << jsonData.dump(5);
    if (!outputFile) {
        throw std::runtime_error("Could not write to json file");
    }
}