#include "cct.h"
#include "parser.h"
#include <iostream>
#include <string>

int main() {
    std::vector< std::pair< std::vector < std::string >, long long > > records;
    parse_folded("./small.txt", records);
    CCT tree = CCT_build_tree(records);
    for (auto record : tree) {
        std::cout << record_to_str(record) << std::endl;
    }

    return 0;
}