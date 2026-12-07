#include "catalogue.hpp"
#include <stdexcept>
#include <utility>

//adding updating managing and removing records

static std::string lowerCase(std::string text) {
    for (char& letter : text) {
        letter = static_cast<char>(
            std::tolower(static_cast<unsigned char>(letter)));
    }
    return text;
}

Catalogue::~Catalogue() {
    clear();
}

void Catalogue::clear() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
}

bool Catalogue::add(const Species& animal) {
    if (findById(animal.id) != nullptr) {
        return false;
    }

    Node* node = new Node{animal};
    if (tail == nullptr) {
        head = node;
    } else {
        tail->next = node;
    }
    tail = node;
    return true;
}

bool Catalogue::update(const std::string& id, const Species& replacement) {
    for (Node* node = head; node != nullptr; node = node->next) {
        if (node->species.id == id) {
            Species updated = replacement;
            updated.id = id;
            node->species = std::move(updated);
            return true;
        }
    }
    return false;
}

bool Catalogue::remove(const std::string& id) {
    Node* previous = nullptr;
    Node* current = head;

    while (current != nullptr && current->species.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    if (current == tail) {
        tail = previous;
    }

    delete current;
    return true;
}

const Species* Catalogue::findById(const std::string& id) const {
    for (const Node* node = head; node != nullptr; node = node->next) {
        if (node->species.id == id) {
            return &node->species;
        }
    }
    return nullptr;
}

std::vector<const Species*> Catalogue::search(const std::string& text) const {
    std::vector<const Species*> matches;
    const std::string query = lowerCase(text);

    for (const Node* node = head; node != nullptr; node = node->next) {
        const Species& animal = node->species;
        if (lowerCase(animal.id).find(query) != std::string::npos ||
            lowerCase(animal.scientificName).find(query) != std::string::npos ||
            lowerCase(animal.commonName).find(query) != std::string::npos) {
            matches.push_back(&animal);
        }
    }
    return matches;
}

std::vector<Species> Catalogue::all() const {
    std::vector<Species> records;
    for (const Node* node = head; node != nullptr; node = node->next) {
        records.push_back(node->species);
    }
    return records;
}

void Catalogue::replaceAll(std::vector<Species> animals) {
    Catalogue replacement;
    for (const Species& animal : animals) {
        if (!replacement.add(animal)) {
            throw std::invalid_argument("Duplicate species ID: " + animal.id);
        }
    }


    std::swap(head, replacement.head);
    std::swap(tail, replacement.tail);
}