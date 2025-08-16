#include <iostream>
#include <cstring>
#include "Hasher.h"

int main() {
    try {
        Hasher hasher;
        const char* data = "Hello, hello, hello, hello";
        size_t length = strlen(data);
        hasher.hash(data, length);

        std::cout << "LZ77 Compression Algorithm" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }

    return 0;
}
