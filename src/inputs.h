#pragma once

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>

// The generators write packed little-endian data into the ignored build folder.
// Report a missing or incomplete file before its contents can reach the GPU.
class Input {
    std::string path;
    std::ifstream file;

    [[noreturn]] void fail() const {
        throw std::runtime_error("Missing or invalid " + path +
                                 ". Run make setup from the project root.");
    }

  public:
    explicit Input(const char *name)
        : path(std::string("build/assets/") + name), file(path, std::ios::binary) {
        if (!file)
            fail();
    }
    void read(void *dst, size_t n) {
        if (n && !file.read(static_cast<char *>(dst), n))
            fail();
    }
    size_t count(uint32_t limit) {
        uint32_t n;
        read(&n, sizeof(n));
        if (n > limit)
            fail();
        return n;
    }
    void finish() {
        if (file.peek() != std::char_traits<char>::eof() || file.bad())
            fail();
    }
};
