#pragma once

#include "colis.h"

// Variante pour les petits colis legers.
class PetitColis : public Colis {
public:
    PetitColis(std::string description, double poids);
    double calculerTarif() const override;
};
