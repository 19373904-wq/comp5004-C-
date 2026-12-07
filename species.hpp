#pragma once
#include <string>


class Species {
public:
    std::string id;
    std::string scientificName;
    std::string commonName;
    std::string taxon;
    std::string status;
    int statusYear;
    std::string description;
    double startingPopulation;
    int recordedYear;
    double growthRate;
};