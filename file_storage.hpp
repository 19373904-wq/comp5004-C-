#pragma once
#include "catalogue.hpp"
#include <string>


// file stprage seperate form the catalogue

class FileStorage {
public:
    static bool save(const Catalogue& catalogue, const std::string& filename);
    static bool load(Catalogue& catalogue, const std::string& filename);
};