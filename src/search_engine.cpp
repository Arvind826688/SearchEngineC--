#include "search_engine.h"

#include <algorithm>
#include <cctype>
#include <cmath>

#include "indexer.h"

namespace {

std::string trim(const std::string& s) {
    const auto begin = s.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) return "";
    const auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(begin, end - begin + 1);
}

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

}  // namespace

// Index documents with generated default names ("docN.txt").
void SearchEngine::indexDocuments(const std::vector<std::string>& docs) {
    std::vector<std::string> names;
    names.reserve(docs.size());
    for (std::size_t i = 0; i < docs.size(); ++i) {
        names.push_back("doc" + std::to_string(i) + ".txt");
    }
    indexDocuments(names, docs);
}

// Index documents keeping their real names.
void SearchEngine::indexDocuments(const std::vector<std::string>& names,
                                  const std::vector<std::string>& contents) {
    documentNames = names;
    documents = contents;
    buildInvertedIndex();
    buildTermFrequencies();
    buildLoweredDocuments();

    // Precompute the IDF score of every indexed term.
    for (const auto& entry : invertedIndex) {
        idfScores[entry.first] = calculateIDF(entry.first);
    }
}

void SearchEngine::buildInvertedIndex() {
    Indexer indexer;
    invertedIndex = indexer.createInvertedIndex(documents);
}

void SearchEngine::buildTermFrequencies() {
    Indexer indexer;
    termFrequencies.clear();
    termFrequencies.reserve(documents.size());
    for (const auto& doc : documents) {
        const auto tokens = indexer.tokenize(doc);
        std::unordered_map<std::string, double> tf;
        if (!tokens.empty()) {
            for (const auto& token : tokens) {
                tf[token] += 1.0;
            }
            for (auto& [term, count] : tf) {
                count /= static_cast<double>(tokens.size());
            }
        }
        termFrequencies.push_back(std::move(tf));
    }
}

void SearchEngine::buildLoweredDocuments() {
    loweredDocuments.clear();
    loweredDocuments.reserve(documents.size());
    for (const auto& doc : documents) {
        loweredDocuments.push_back(toLower(doc));
    }
}

// TF for a term in one document, normalized by document length (O(1) lookup).
double SearchEngine::calculateTF(const std::string& term, int docId) const {
    if (docId < 0 || static_cast<std::size_t>(docId) >= termFrequencies.size()) {
        return 0.0;
    }
    const auto& tfMap = termFrequencies[static_cast<std::size_t>(docId)];
    const auto it = tfMap.find(term);
    return it == tfMap.end() ? 0.0 : it->second;
}

// Smooth IDF (always positive): ln(1 + N / (1 + df)).
double SearchEngine::calculateIDF(const std::string& term) const {
    const double docCount = static_cast<double>(documents.size());
    const auto it = invertedIndex.find(term);
    const double docsWithTerm =
        it == invertedIndex.end() ? 0.0 : static_cast<double>(it->second.size());
    return std::log(1.0 + docCount / (1.0 + docsWithTerm));
}

std::vector<std::pair<std::string, double>> SearchEngine::search(
    const std::string& query) {
    std::vector<std::pair<std::string, double>> results;

    // Phrase search: a query wrapped in double quotes.
    const std::string trimmed = trim(query);
    if (trimmed.size() >= 2 && trimmed.front() == '"' && trimmed.back() == '"') {
        const std::string phrase = toLower(trimmed.substr(1, trimmed.size() - 2));
        if (!phrase.empty()) {
            for (std::size_t docId = 0; docId < loweredDocuments.size(); ++docId) {
                if (loweredDocuments[docId].find(phrase) != std::string::npos) {
                    results.emplace_back(documentNames[docId], 1.0);
                }
            }
        }
        return results;
    }

    // Word-based search using TF-IDF.
    Indexer indexer;
    const auto queryTerms = indexer.tokenize(query);
    std::unordered_map<int, double> docScores;

    for (const auto& term : queryTerms) {
        const auto it = invertedIndex.find(term);
        if (it == invertedIndex.end()) {
            continue;  // term is not indexed anywhere
        }
        for (const int docId : it->second) {
            const double tf = calculateTF(term, docId);
            docScores[docId] += tf * idfScores.at(term);
        }
    }

    for (const auto& [docId, score] : docScores) {
        results.emplace_back(documentNames[static_cast<std::size_t>(docId)], score);
    }

    std::sort(results.begin(), results.end(),
              [](const auto& a, const auto& b) {
                  if (a.second != b.second) return a.second > b.second;
                  return a.first < b.first;  // deterministic tie-break
              });
    return results;
}
