#pragma once

#include <string>

// Classe de base pour les differents types de colis.
class Colis {
public:
    Colis(std::string description, double poids, double tarifBase);
    virtual ~Colis() = default;

    // Accesseurs communs aux derives.
    double poids() const;
    const std::string &description() const;
    double tarifBase() const;

    // Calcule le tarif selon le type concret.
    virtual double calculerTarif() const = 0;

protected:
    std::string m_description;
    double m_poids;
    double m_tarifBase;
};
