#include "crow.h"
#include "search_engine.h"
#include "utils.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

// Escape text before embedding it into HTML output.
std::string escapeHtml(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (const char c : text) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            case '\'': out += "&#39;"; break;
            default: out += c;
        }
    }
    return out;
}

}  // namespace

int main() {
    SearchEngine engine;

    // Load documents from the data folder, keeping their real file names.
    std::vector<std::string> names;
    std::vector<std::string> docs;
    for (const auto& filePath : Utils::getFilesInDirectory("./data/")) {
        names.push_back(filePath);
        docs.push_back(Utils::readFile(filePath));
    }
    if (docs.empty()) {
        std::cerr << "No documents found in ./data/ - nothing to search.\n";
        return 1;
    }
    engine.indexDocuments(names, docs);

    crow::SimpleApp app;

    // Search endpoint: GET /search?q=...
    CROW_ROUTE(app, "/search")
        .methods(crow::HTTPMethod::GET)
        ([&engine](const crow::request& req) {
            const char* queryParam = req.url_params.get("q");
            if (queryParam == nullptr) {
                return crow::response(400, "Query parameter 'q' is required");
            }

            const std::string query(queryParam);
            const auto results = engine.search(query);

            std::ostringstream html;
            html << "<html><body><h1>Search Results for \""
                 << escapeHtml(query) << "\"</h1><ul>";
            for (const auto& [doc, score] : results) {
                html << "<li>" << escapeHtml(doc) << " (Score: " << score
                     << ")</li>";
            }
            html << "</ul></body></html>";

            return crow::response(html.str());
        });

    // Launch the web server
    app.port(8080).multithreaded().run();

    return 0;
}
