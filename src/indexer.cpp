#include "indexer.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <unordered_set>

// Create an inverted index from a list of documents.
// Each posting list contains every document id at most once.
std::unordered_map<std::string, std::vector<int>> Indexer::createInvertedIndex(
    const std::vector<std::string>& docs) {
    std::unordered_map<std::string, std::vector<int>> invertedIndex;

    for (std::size_t docId = 0; docId < docs.size(); ++docId) {
        std::unordered_set<std::string> uniqueTokens;
        for (const auto& token : tokenize(docs[docId])) {
            uniqueTokens.insert(token);
        }
        for (const auto& token : uniqueTokens) {
            invertedIndex[token].push_back(static_cast<int>(docId));
        }
    }

    return invertedIndex;
}

// Tokenize a document into lowercase words with punctuation stripped.
// Pure-punctuation tokens ("!!!", "---") are dropped.
std::vector<std::string> Indexer::tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::stringstream ss(text);
    std::string word;

    while (ss >> word) {
        word.erase(std::remove_if(word.begin(), word.end(),
                                  [](unsigned char c) { return !std::isalnum(c); }),
                   word.end());
        std::transform(word.begin(), word.end(), word.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (!word.empty()) {
            tokens.push_back(word);
        }
    }

    return tokens;
}
