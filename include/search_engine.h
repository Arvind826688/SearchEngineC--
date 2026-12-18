#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <string>
#include <unordered_map>
#include <vector>

// Inverted-index TF-IDF search engine over an in-memory document set.
class SearchEngine {
public:
    SearchEngine() = default;
    ~SearchEngine() = default;

    // Index documents with generated names ("doc0.txt", "doc1.txt", ...).
    void indexDocuments(const std::vector<std::string>& docs);

    // Index documents keeping their real names (order matches *names*).
    void indexDocuments(const std::vector<std::string>& names,
                        const std::vector<std::string>& contents);

    // Ranked search. Word queries are scored with TF-IDF (smooth IDF);
    // a query wrapped in double quotes is an exact case-insensitive
    // phrase match (score 1.0). Returns (document name, score) pairs
    // sorted by descending score (ties broken by document name).
    std::vector<std::pair<std::string, double>> search(const std::string& query);

private:
    std::vector<std::string> documentNames;
    std::vector<std::string> documents;         // raw document text
    std::vector<std::string> loweredDocuments;  // lowercased text (phrase search)
    std::vector<std::unordered_map<std::string, double>> termFrequencies;

    // term -> sorted list of document ids containing the term (deduped)
    std::unordered_map<std::string, std::vector<int>> invertedIndex;
    std::unordered_map<std::string, double> idfScores;

    void buildInvertedIndex();
    void buildTermFrequencies();
    void buildLoweredDocuments();
    double calculateTF(const std::string& term, int docId) const;
    double calculateIDF(const std::string& term) const;
};

#endif // SEARCH_ENGINE_H
