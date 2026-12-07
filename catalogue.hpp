
//storing and managing records as a linked list


#pragma once
#include "species.hpp"
#include <string>
#include <vector>

class Catalogue {
public:

    Catalogue() = default;
    ~Catalogue();

    Catalogue(const Catalogue&) = delete;
    Catalogue& operator=(const Catalogue&) = delete;

    bool add(const Species& animal);
    bool update(const std::string& id, const Species& replacement);
    bool remove(const std::string& id);

    const Species* findById(const std::string& id) const;
    std::vector<const Species*> search(const std::string& text) const;

    std::vector<Species> all() const;
    void replaceAll(std::vector<Species> animals);


private:
    struct Node {
        Species species;
        Node* next = nullptr;
    };


    Node* head = nullptr;
    Node* tail = nullptr;

    void clear();
};