// Unit tests for the search engine core (no external test framework).
// Built and run by run_tests.sh / `make test`.

#include "indexer.h"
#include "search_engine.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

namespace {

bool approxEqual(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

void testTokenizer() {
    Indexer idx;
    const auto tokens = idx.tokenize("Hello, WORLD!!! 123 --- ...");
    assert((tokens == std::vector<std::string>{"hello", "world", "123"}));
}

void testIndexDedupesPostings() {
    Indexer idx;
    const auto index = idx.createInvertedIndex({"the the the", "the cat"});
    // One posting per document even when the term repeats inside it.
    assert(index.at("the").size() == 2);
    assert(index.at("cat").size() == 1);
}

void testTfidfRankingAndQueries() {
    SearchEngine engine;
    engine.indexDocuments(
        {"a.txt", "b.txt", "c.txt"},
        {"the quick brown fox jumps over the lazy dog",
         "the quick blue fox",
         "dogs and cats"});

    // Both docs match "quick fox"; b.txt has a higher combined TF-IDF.
    const auto results = engine.search("quick fox");
    assert(results.size() == 2);
    assert(results[0].first == "b.txt");
    assert(results[1].first == "a.txt");
    assert(results[0].second > results[1].second);
    assert(results[0].second > 0.0);  // smooth IDF keeps scores positive

    // Single-term query ranks by term density.
    const auto fox = engine.search("fox");
    assert(fox.size() == 2 && fox[0].first == "b.txt");

    // Unknown / empty / punctuation-only queries return nothing.
    assert(engine.search("zzz").empty());
    assert(engine.search("").empty());
    assert(engine.search("!!! ???").empty());
}

void testPhraseSearch() {
    SearchEngine engine;
    engine.indexDocuments(
        {"a.txt", "b.txt", "c.txt"},
        {"the quick brown fox jumps over the lazy dog",
         "the quick blue fox",
         "dogs and cats"});

    // Case-insensitive exact phrase match.
    const auto phrase = engine.search("\"QUICK BROWN\"");
    assert(phrase.size() == 1);
    assert(phrase[0].first == "a.txt");
    assert(approxEqual(phrase[0].second, 1.0));

    // Phrase that matches nothing.
    assert(engine.search("\"purple elephant\"").empty());

    // Empty quoted phrase.
    assert(engine.search("\"\"").empty());
}

void testDefaultNamesOverload() {
    SearchEngine engine;
    engine.indexDocuments({"alpha beta", "gamma"});
    const auto r = engine.search("alpha");
    assert(r.size() == 1 && r[0].first == "doc0.txt");
}

void testDeterministicTieBreak() {
    SearchEngine engine;
    engine.indexDocuments({"b.txt", "a.txt"}, {"same words", "same words"});
    const auto r = engine.search("words");
    assert(r.size() == 2);
    assert(approxEqual(r[0].second, r[1].second));
    assert(r[0].first == "a.txt" && r[1].first == "b.txt");
}

}  // namespace

int main() {
    testTokenizer();
    testIndexDedupesPostings();
    testTfidfRankingAndQueries();
    testPhraseSearch();
    testDefaultNamesOverload();
    testDeterministicTieBreak();
    std::cout << "all engine tests passed\n";
    return 0;
}
