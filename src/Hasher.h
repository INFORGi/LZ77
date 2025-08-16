#pragma once

#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iostream>

struct HashToken {
    size_t offset;
    size_t length;
    char next_char;
};

class Hasher {
public:
    Hasher(size_t window_size = 1024, size_t search_buffer_size = 512, size_t lookahead_buffer_size = 256)
        : window_size_(window_size),
          search_buffer_size_(search_buffer_size),
          lookahead_buffer_size_(lookahead_buffer_size) {}

    void hash(const char* data, size_t length) {
        if (length > window_size_) {
            throw std::out_of_range("Data length exceeds window size (1024)");
        }

        std::vector<char> buffer(data, data + length);
        std::transform(buffer.begin(), buffer.end(), buffer.begin(), [](unsigned char c) { return std::tolower(c); });

        std::vector<HashToken> tokens = compress(buffer.data(), length);
        std::cout << "Compressed " << tokens.size() << " tokens." << std::endl;
        for (const auto& token : tokens) {
            std::cout << "Offset: " << token.offset
                      << ", Length: " << token.length
                      << ", Next Char: '" << (token.next_char ? token.next_char : ' ') << "'" << std::endl;
        }
    }

private:
    size_t window_size_;
    size_t search_buffer_size_;
    size_t lookahead_buffer_size_;
    
    std::vector<HashToken> compress(const char* data, size_t length) {
        std::vector<HashToken> output;
        size_t i = 0;

        while (i < length) {
            size_t match_length = 0;
            size_t match_distance = 0;
            size_t start = (i > search_buffer_size_) ? i - search_buffer_size_ : 0;

            for (size_t j = start; j < i; ++j) {
                size_t current_match_length = 0;
                while (i + current_match_length < length &&
                       data[j + current_match_length] == data[i + current_match_length]) {
                    current_match_length++;
                }
                
                if (current_match_length >= match_length && current_match_length > 0) {
                    match_length = current_match_length;
                    match_distance = i - j;
                }
            }

            if (match_length >= 2) {
                char next_char = (i + match_length < length) ? data[i + match_length] : 0;
                output.push_back({match_distance, match_length, next_char});
                i += match_length + 1;
            } else {
                output.push_back({0, 0, data[i]});
                ++i;
            }
        }

        return output;
    }
};