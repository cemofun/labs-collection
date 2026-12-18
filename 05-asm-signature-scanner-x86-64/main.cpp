#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

extern "C" std::int64_t asm_find_signature(
    const std::uint8_t* data,
    std::int64_t dataSize,
    const std::uint8_t* signature,
    std::int64_t signatureSize);

namespace {
constexpr std::array<std::uint8_t, 8> kSignature = {
    0xDE, 0xAD, 0xBE, 0xEF, 'L', 'A', 'B', '1'
};
constexpr std::size_t kChunkSize = 64 * 1024;

std::int64_t scanFile(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return -2;

    std::vector<std::uint8_t> buffer(kChunkSize + kSignature.size() - 1);
    std::size_t carried = 0;
    std::uint64_t bytesBeforeChunk = 0;

    while (true) {
        input.read(reinterpret_cast<char*>(buffer.data() + carried),
                   static_cast<std::streamsize>(kChunkSize));
        const std::streamsize amount = input.gcount();
        if (amount < 0 || input.bad()) return -2;
        if (amount == 0) break;

        const std::size_t available = carried + static_cast<std::size_t>(amount);
        const std::int64_t found = asm_find_signature(
            buffer.data(), static_cast<std::int64_t>(available),
            kSignature.data(), static_cast<std::int64_t>(kSignature.size()));
        if (found >= 0) {
            return static_cast<std::int64_t>(bytesBeforeChunk - carried) + found;
        }

        bytesBeforeChunk += static_cast<std::uint64_t>(amount);
        carried = std::min(kSignature.size() - 1, available);
        std::memmove(buffer.data(), buffer.data() + available - carried, carried);
    }

    return -1;
}

void reportResult(const fs::path& path, std::int64_t result) {
    if (result >= 0) {
        std::cout << "[DETECTED] " << path.string() << " (offset 0x"
                  << std::hex << result << std::dec << ")\n";
    } else if (result == -1) {
        std::cout << "[clean] " << path.string() << '\n';
    } else {
        std::cout << "[error] " << path.string() << '\n';
    }
}

int scanDirectory(const fs::path& directory) {
    std::error_code error;
    std::vector<fs::path> files;
    for (fs::directory_iterator it(directory, error), end; !error && it != end; it.increment(error)) {
        std::error_code entryError;
        if (it->is_regular_file(entryError) && !entryError) files.push_back(it->path());
    }
    if (error) {
        std::cerr << "Cannot read directory: " << error.message() << '\n';
        return 1;
    }

    std::sort(files.begin(), files.end());
    std::size_t infected = 0;
    for (const fs::path& file : files) {
        const std::int64_t result = scanFile(file);
        reportResult(file, result);
        if (result >= 0) ++infected;
    }
    std::cout << "Infected files: " << infected << '\n';
    return 0;
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: sigscan.exe <file|directory>\n";
        return 1;
    }

    std::error_code error;
    const fs::file_status status = fs::status(argv[1], error);
    if (error || !fs::exists(status)) {
        std::cerr << "Cannot access path: " << argv[1] << '\n';
        return 1;
    }

    if (fs::is_directory(status)) return scanDirectory(argv[1]);
    reportResult(argv[1], scanFile(argv[1]));
    return 0;
}