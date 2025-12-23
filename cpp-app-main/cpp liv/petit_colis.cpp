#include "petit_colis.h"

// Tarif d'entree reduit pour les petits colis.
PetitColis::PetitColis(std::string description, double poids)
    : Colis(std::move(description), poids, 5.0) {}

// Tarif = base + 0.5 EUR par kilo.
double PetitColis::calculerTarif() const {
    return tarifBase() + 0.5 * poids();
}
