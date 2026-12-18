#include "utils.h"

#include <algorithm>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

// Read a file's content into a string (empty string on failure).
std::string Utils::readFile(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file) {
        return "";
    }
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    return content;
}

// Get the regular files in a directory (sorted for deterministic order).
// A missing or non-directory path yields an empty list instead of throwing.
std::vector<std::string> Utils::getFilesInDirectory(const std::string& dirPath) {
    std::vector<std::string> filePaths;
    if (!fs::exists(dirPath) || !fs::is_directory(dirPath)) {
        return filePaths;
    }
    for (const auto& entry : fs::directory_iterator(dirPath)) {
        if (entry.is_regular_file()) {
            filePaths.push_back(entry.path().string());
        }
    }
    std::sort(filePaths.begin(), filePaths.end());
    return filePaths;
}
