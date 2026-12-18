#include "search_engine.h"
#include "utils.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

std::string trim(const std::string& s) {
    const auto begin = s.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) return "";
    const auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(begin, end - begin + 1);
}

}  // namespace

int main() {
    const std::vector<std::string> filePaths = Utils::getFilesInDirectory("./data/");
    if (filePaths.empty()) {
        std::cerr << "No documents found in ./data/ - create the folder, add "
                     "text files, and rerun.\n";
        return 1;
    }

    std::vector<std::string> names;
    std::vector<std::string> docs;
    names.reserve(filePaths.size());
    docs.reserve(filePaths.size());
    for (const auto& filePath : filePaths) {
        names.push_back(filePath);
        docs.push_back(Utils::readFile(filePath));
    }

    SearchEngine engine;
    engine.indexDocuments(names, docs);

    std::cout << "Indexed " << docs.size() << " document(s) from ./data/\n";
    std::cout << "Type a search query (wrap it in \"quotes\" for phrase "
                 "search), or :quit to exit.\n";

    std::string query;
    while (true) {
        std::cout << "\nsearch> " << std::flush;
        if (!std::getline(std::cin, query)) {
            break;
        }
        const std::string trimmed = trim(query);
        if (trimmed.empty()) {
            continue;
        }
        if (trimmed == ":quit" || trimmed == ":q" || trimmed == "quit" ||
            trimmed == "exit") {
            break;
        }

        const auto results = engine.search(trimmed);
        if (results.empty()) {
            std::cout << "No results found.\n";
        } else {
            std::cout << results.size() << " result(s):\n";
            for (const auto& [doc, score] : results) {
                std::cout << "  " << doc << " | score: " << score << "\n";
            }
        }
    }

    std::cout << "Bye!\n";
    return 0;
}
