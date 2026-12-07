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
