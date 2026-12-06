//storing and managing records
#pragma once

#include "species.hpp"
#include <string>
#include <vector>

class Catalogue {
public:
    bool add(const Species& animal);
    bool update(const std::string& id, const Species& replacement);
    bool remove(const std::string& id);

    const Species* findById(const std::string& id) const;
    std::vector<const Species*> search(const std::string& text) const;

    const std::vector<Species>& all() const;
    void replaceAll(std::vector<Species> animals);

private:
    std::vector<Species> animals;
};


#include "catalogue.hpp"

#include <algorithm>
#include <cctype>

namespace {
std::string lowerCase(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char letter) {
                       return static_cast<char>(std::tolower(letter));
                   });
    return text;
}
}

bool Catalogue::add(const Species& animal) {
    if (findById(animal.id) != nullptr) {
        return false;
    }

    animals.push_back(animal);
    return true;
}

bool Catalogue::update(const std::string& id, const Species& replacement) {
    for (Species& animal : animals) {
        if (animal.id == id) {
            Species updated = replacement;
            updated.id = id;
            animal = updated;
            return true;
        }
    }

    return false;
}

bool Catalogue::remove(const std::string& id) {
    auto found = std::find_if(animals.begin(), animals.end(),
                              [&](const Species& animal) {
                                  return animal.id == id;
                              });

    if (found == animals.end()) {
        return false;
    }

    animals.erase(found);
    return true;
}

const Species* Catalogue::findById(const std::string& id) const {
    for (const Species& animal : animals) {
        if (animal.id == id) {
            return &animal;
        }
    }

    return nullptr;
}

std::vector<const Species*> Catalogue::search(const std::string& text) const {
    std::vector<const Species*> matches;
    const std::string query = lowerCase(text);

    for (const Species& animal : animals) {
        if (lowerCase(animal.id).find(query) != std::string::npos ||
            lowerCase(animal.scientificName).find(query) != std::string::npos ||
            lowerCase(animal.commonName).find(query) != std::string::npos) {
            matches.push_back(&animal);
        }
    }

    return matches;
}

const std::vector<Species>& Catalogue::all() const {
    return animals;
}

void Catalogue::replaceAll(std::vector<Species> newAnimals) {
    animals = std::move(newAnimals);
}