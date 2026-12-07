#include "catalogue.hpp"
#include "file_storage.hpp"
#include "population_model.hpp"
#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>

// connecting all the classes tp the menu

std::string ask(const std::string& prompt) {
    std::string answer;
    std::cout << prompt;
    std::getline(std::cin, answer);
    return answer;
}



int askInt(const std::string& prompt) {
    while (true) {
        std::string answer = ask(prompt);
        try {
            std::size_t used = 0;
            int number = std::stoi(answer, &used);
            if (used == answer.size()) {
                return number;
            }
        } catch (...) {
        }

        std::cout << "Enter a whole number.\n";
    }
}

double askNumber(const std::string& prompt) {
    while (true) {
        std::string answer = ask(prompt);
        try {
            std::size_t used = 0;
            double number = std::stod(answer, &used);
            if (used == answer.size() && std::isfinite(number)) {
                return number;
            }
        } catch (...) {
        }

        std::cout << "Enter a valid number.\n";
    }
}

//user choice menu
Species readSpecies(const std::string& id) {
    Species animal;
    animal.id = id;
    animal.scientificName = ask("Scientific name: ");
    animal.commonName = ask("Common name: ");
    animal.taxon = ask("Taxon: ");
    animal.status = ask("Conservation status: ");
    animal.statusYear = askInt("Year assessed: ");
    animal.description = ask("Description: ");
    animal.startingPopulation = askNumber("Starting population: ");
    animal.recordedYear = askInt("Year recorded: ");
    animal.growthRate = askNumber("Annual growth rate (0.1 means 10%): ");
    return animal;
}

void show(const Species& animal) {
    std::cout << "\n" << animal.id << " | " << animal.scientificName
              << " | " << animal.commonName << " | " << animal.taxon
              << "\nStatus: " << animal.status << " (" << animal.statusYear << ")"
              << "\nDescription: " << animal.description
              << "\nN0: " << animal.startingPopulation
              << " in " << animal.recordedYear
              << ", r = " << animal.growthRate << '\n';
}

//demo records
void addDemoRecords(Catalogue& catalogue) {
    catalogue.replaceAll({
        {"S1", "Panthera tigris", "tiger", "mammal", "EN", 2024,
         "Demo record", 100, 2020, 0.10},
        {"S2", "Neridia argentea", "silver reed", "mollusc", "EN", 2024,
         "Fictional demo record", 100, 2020, 0.10},
        {"S3", "Chelonia mydas", "green turtle", "reptile", "EN", 2024,
         "Demo record", 250, 2021, -0.02},
        {"S4", "Balaenoptera musculus", "blue whale", "mammal", "EN", 2024,
         "Demo record", 80, 2019, 0.01},
        {"S5", "Pongo abelii", "Sumatran orangutan", "mammal", "CR", 2024,
         "Demo record", 120, 2022, -0.01},
        {"S6", "Ailuropoda melanoleuca", "giant panda", "mammal", "VU", 2024,
         "Demo record", 300, 2020, 0.02},
        {"S7", "Loxodonta africana", "African elephant", "mammal", "EN", 2024,
         "Demo record", 500, 2021, -0.03},
        {"S8", "Phoenicopterus roseus", "greater flamingo", "bird", "LC", 2024,
         "Demo record", 900, 2018, 0.00},
        {"S9", "Rhinoceros unicornis", "Indian rhinoceros", "mammal", "VU", 2024,
         "Demo record", 150, 2020, 0.04},
        {"S10", "Dermochelys coriacea", "leatherback turtle", "reptile", "VU", 2024,
         "Demo record", 60, 2022, -0.02}
    });
}

int main() {
    Catalogue catalogue;
    const std::string defaultFile = "species.txt";

    if (std::filesystem::exists(defaultFile)) {
        if (!FileStorage::load(catalogue, defaultFile)) {
            std::cout << "Could not load " << defaultFile << ".\n";
        }
    } else {
        addDemoRecords(catalogue);
        FileStorage::save(catalogue, defaultFile);
    }

    bool running = true;
    while (running) {
        std::cout << "\n1 List  2 Add  3 Update  4 Delete\n"
                  << "5 Search  6 Predict  7 Save  8 Load  0 Save and quit\n";

        int choice = askInt("Choice: ");

        if (choice == 1) {
            for (const Species& animal : catalogue.all()) {
                show(animal);
            }
        } else if (choice == 2) {
            std::string id = ask("New ID: ");
            Species animal = readSpecies(id);
            std::cout << (catalogue.add(animal) ? "Added.\n" : "That ID already exists.\n");
        } else if (choice == 3) {
            std::string id = ask("ID to update: ");
            if (catalogue.findById(id) == nullptr) {
                std::cout << "No record with that ID.\n";
            } else {
                catalogue.update(id, readSpecies(id));
                std::cout << "Updated.\n";
            }
        } else if (choice == 4) {
            std::string id = ask("ID to delete: ");
            std::cout << (catalogue.remove(id) ? "Deleted.\n" : "No record with that ID.\n");
        } else if (choice == 5) {
            std::string text = ask("ID or name to search for: ");
            auto matches = catalogue.search(text);
            for (const Species* animal : matches) {
                show(*animal);
            }
            if (matches.empty()) {
                std::cout << "No matches.\n";
            }
        } else if (choice == 6) {
            std::string id = ask("Species ID: ");
            const Species* animal = catalogue.findById(id);

            if (animal == nullptr) {
                std::cout << "No record with that ID.\n";
            } else {
                int year = askInt("Year to predict: ");
                if (year < animal->recordedYear) {
                    std::cout << "Choose a year at or after the recorded year.\n";
                } else {
                    double estimate = PopulationModel::exponential(*animal, year);
                    std::cout << "Estimated population: " << estimate << '\n';
                }
            }
        } else if (choice == 7) {
            std::string filename = ask("File name to save: ");
            std::cout << (FileStorage::save(catalogue, filename)
                          ? "Saved.\n" : "Could not save the file.\n");
        } else if (choice == 8) {
            std::string filename = ask("File name to load: ");
            std::cout << "Loading replaces the current records.\n";
            std::cout << (FileStorage::load(catalogue, filename)
                          ? "Loaded.\n" : "Could not load the file.\n");
        } else if (choice == 0) {
            FileStorage::save(catalogue, defaultFile);
            running = false;
        } else {
            std::cout << "Unknown option.\n";
        }
    }
}