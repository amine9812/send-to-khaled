#pragma once

#include <memory>

#include <QMainWindow>

#include "database.h"

class Colis;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// Fenetre principale de l'application de suivi des colis.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // Declenche l'ajout d'un colis apres validation des champs.
    void onAjouterClicked();
    // Recharge la table des colis depuis la base.
    void onAfficherClicked();
    // Recalcule le tarif a la saisie du poids ou changement de type.
    void mettreAJourTarif();

private:
    // Calcule un tarif en fonction du type et du poids.
    double calculerTarifPourType(const QString &type, double poids) const;
    // Fabrique un colis concret selon le type choisi.
    std::unique_ptr<Colis> creerColisSelonType(const QString &type, const QString &description,
                                              double poids) const;
    // Alimente le tableau de l'UI avec les donnees de la base.
    void mettreAJourTable();

    Ui::MainWindow *ui;
    Database m_database;
};
