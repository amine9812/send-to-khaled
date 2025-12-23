#pragma once

#include "colis.h"

// Variante pour les colis de taille moyenne.
class ColisMoyen : public Colis {
public:
    ColisMoyen(std::string description, double poids);
    double calculerTarif() const override;
};
