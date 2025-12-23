#include "colis.h"

// Initialise un colis avec description, poids et tarif de base commun.
Colis::Colis(std::string description, double poids, double tarifBase)
    : m_description(std::move(description)), m_poids(poids), m_tarifBase(tarifBase) {}

// Poids reel du colis.
double Colis::poids() const {
    return m_poids;
}

// Texte descriptif du contenu.
const std::string &Colis::description() const {
    return m_description;
}

// Tarif de base associe a ce type de colis.
double Colis::tarifBase() const {
    return m_tarifBase;
}
