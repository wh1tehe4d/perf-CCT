#include "parser.h"
#include <fstream>
#include <vector>

bool parse_folded(const char* path, std::vector< std::pair< std::vector < std::string >, long long > >& records) {
    std::ifstream file( path );
    std::string line;
    while ( std::getline( file, line ) ) {
        std::pair< std::vector < std::string >, int > record = { std::vector< std::string >(), -1 };
        std::string function = "";
        for (auto ch : line) {
            if (ch == ';' || ch == ' ') {
                record.first.emplace_back(std::move(function));
                function.clear();
            } else {
                function.insert(function.end(), ch);
            }
        }
        
        record.second = std::stoull(function);
        records.emplace_back(std::move(record));
    }

    return true;
}

std::string record_to_str(std::pair< std::vector < std::string >, long long >& record) {
    std::string result;
    std::size_t size = record.first.size();
    for (std::size_t i = 0; i < size; ++i) {
        result.append(record.first[i]);
        if (i < size - 1)
            result.append(";");
        else
            result.append(" ");
    }

    result.append(std::to_string(record.second));
    return result;
}