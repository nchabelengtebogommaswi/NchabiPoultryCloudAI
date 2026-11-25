#include <iostream>
#include <exception>
#include "domain/Product.h"

int main() {

    try {
        Product chicken(
        "CHK001",
        "Broiler Chicken",
        95.00,
        50
        );

        chicken.displayProduct();
        std::cout << "application completed successfully" << std::endl;
    }catch (std::exception& except) {
        std::cerr << "application error: " << except.what() << std::endl;
        return 1;
    }
    return 0;
}
