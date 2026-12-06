#include "file_storage.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>
#include <vector>

//writes each record as a line

bool FileStorage::save(const Catalogue& catalogue,
                       const std::string& filename) {
    std::ofstream file(filename);
    if (!file) {
        return false;
    }

    for (const Species& animal : catalogue.all()) {
        file << std::quoted(animal.id) << ' '
             << std::quoted(animal.scientificName) << ' '
             << std::quoted(animal.commonName) << ' '
             << std::quoted(animal.taxon) << ' '
             << std::quoted(animal.status) << ' '
             << animal.statusYear << ' '
             << std::quoted(animal.description) << ' '
             << animal.startingPopulation << ' '
             << animal.recordedYear << ' '
             << animal.growthRate << '\n';
    }

    return true;
}


bool FileStorage::load(Catalogue& catalogue, const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    Catalogue loaded;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }


        std::istringstream row(line);
        Species animal;


        if (!(row >> std::quoted(animal.id)
                  >> std::quoted(animal.scientificName)
                  >> std::quoted(animal.commonName)
                  >> std::quoted(animal.taxon)
                  >> std::quoted(animal.status)
                  >> animal.statusYear
                  >> std::quoted(animal.description)
                  >> animal.startingPopulation
                  >> animal.recordedYear
                  >> animal.growthRate)) {
            return false;
                  }

        if (!loaded.add(animal)) {
            return false;
        }
    }


    catalogue.replaceAll(loaded.all());
    return true;
}