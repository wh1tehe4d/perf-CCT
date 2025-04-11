#include <vector>
#include <string>

#ifndef PARSER_H
#define PARSER_H


bool parse_folded(const char* path, std::vector< std::pair< std::vector < std::string >, long long > >& records);

std::string record_to_str(std::pair< std::vector < std::string >, long long >&);

#endif
