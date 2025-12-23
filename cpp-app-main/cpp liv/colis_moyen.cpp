#include "colis_moyen.h"

// Applique un tarif de base fixe pour ce type.
ColisMoyen::ColisMoyen(std::string description, double poids)
    : Colis(std::move(description), poids, 10.0) {}

// Tarif = base + 1 EUR par kilo.
double ColisMoyen::calculerTarif() const {
    return tarifBase() + 1.0 * poids();
}
