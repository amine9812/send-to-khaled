#include "gros_colis.h"

// Tarif de base plus eleve pour les gros volumes.
GrosColis::GrosColis(std::string description, double poids)
    : Colis(std::move(description), poids, 20.0) {}

// Tarif = base + 2 EUR par kilo.
double GrosColis::calculerTarif() const {
    return tarifBase() + 2.0 * poids();
}
