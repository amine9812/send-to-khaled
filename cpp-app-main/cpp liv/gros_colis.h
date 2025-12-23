#pragma once

#include "colis.h"

// Variante pour les colis volumineux.
class GrosColis : public Colis {
public:
    GrosColis(std::string description, double poids);
    double calculerTarif() const override;
};
