#pragma once

#include <QString>
#include <QVector>
#include <QSqlDatabase>

// Enregistrement stocke dans la base SQLite.
struct ColisRecord {
    int id = 0;
    QString description;
    double poids = 0.0;
    double tarif = 0.0;
};

// Encapsule l'ouverture et la gestion de la table des colis.
class Database {
public:
    Database();
    ~Database();

    // Ouvre (et cree si besoin) la base au chemin donne.
    bool ouvrir(const QString &chemin);
    // Ferme proprement la connexion.
    void fermer();
    // Insere un nouveau colis avec les valeurs calculees.
    bool enregistrer(const QString &description, double poids, double tarif);
    // Retourne tous les colis en base, recents en premier.
    QVector<ColisRecord> tousLesColis();

private:
    // Cree la table si elle n'existe pas.
    bool creerTable();

    QString m_chemin;
    QSqlDatabase m_db;
};
