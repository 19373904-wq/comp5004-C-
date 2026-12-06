#pragma once

#include "species.hpp"

class PopulationModel {
public:
    static double exponential(const Species& animal, int targetYear);
};