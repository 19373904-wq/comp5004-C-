#include "population_model.hpp"
#include <cmath>

// exponential model calculation

double PopulationModel::exponential(const Species& animal, int targetYear) {
    const double years = targetYear - animal.recordedYear;
    return animal.startingPopulation * std::exp(animal.growthRate * years);
}