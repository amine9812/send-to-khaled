#include "database.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

namespace {
// Nom partage pour reutiliser la connexion Qt.
constexpr auto ConnectionName = "colis_connection";
}

Database::Database() = default;

Database::~Database() {
    fermer();
}

bool Database::ouvrir(const QString &chemin) {
    // Selectionne ou cree la connexion Qt pour SQLite.
    m_chemin = chemin;
    if (QSqlDatabase::contains(ConnectionName)) {
        m_db = QSqlDatabase::database(ConnectionName);
    } else {
        m_db = QSqlDatabase::addDatabase("QSQLITE", ConnectionName);
    }
    m_db.setDatabaseName(chemin);
    // Tente l'ouverture physique du fichier SQLite.
    if (!m_db.open()) {
        qWarning() << "Impossible d'ouvrir la base de donnees:" << m_db.lastError().text();
        return false;
    }
    return creerTable();
}

void Database::fermer() {
    // Ferme et libere la connexion partagee.
    if (m_db.isOpen()) {
        m_db.close();
    }
    bool hadConnection = QSqlDatabase::contains(ConnectionName);
    m_db = QSqlDatabase();
    if (hadConnection) {
        QSqlDatabase::removeDatabase(ConnectionName);
    }
}

bool Database::enregistrer(const QString &description, double poids, double tarif) {
    // Re-ouvre si besoin puis insere l'enregistrement.
    if (!m_db.isOpen() && !ouvrir(m_chemin)) {
        return false;
    }
    QSqlQuery query(m_db);
    query.prepare(QStringLiteral(
        "INSERT INTO colis (description, poids, tarif) "
        "VALUES (:description, :poids, :tarif);"));
    query.bindValue(":description", description);
    query.bindValue(":poids", poids);
    query.bindValue(":tarif", tarif);
    if (!query.exec()) {
        qWarning() << "Erreur lors de l'insertion:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::creerTable() {
    // Cree la table colis si elle n'existe pas deja.
    QSqlQuery query(m_db);
    if (!query.exec(QStringLiteral(
            "CREATE TABLE IF NOT EXISTS colis ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "description TEXT NOT NULL,"
            "poids REAL NOT NULL,"
            "tarif REAL NOT NULL);"))) {
        qWarning() << "Echec de la creation de la table colis:" << query.lastError().text();
        return false;
    }
    return true;
}

QVector<ColisRecord> Database::tousLesColis() {
    // Charge tous les colis en memoire en ordre decroissant d'id.
    QVector<ColisRecord> resultat;
    if (!m_db.isOpen() && !ouvrir(m_chemin)) {
        return resultat;
    }
    QSqlQuery query(m_db);
    if (!query.exec(QStringLiteral("SELECT id, description, poids, tarif FROM colis ORDER BY id DESC;"))) {
        qWarning() << "Erreur lors de la lecture des colis:" << query.lastError().text();
        return resultat;
    }
    while (query.next()) {
        ColisRecord record;
        record.id = query.value(0).toInt();
        record.description = query.value(1).toString();
        record.poids = query.value(2).toDouble();
        record.tarif = query.value(3).toDouble();
        resultat.push_back(record);
    }
    return resultat;
}
