#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QCoreApplication>
#include <QAbstractItemView>
#include <QDoubleValidator>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

#include "petit_colis.h"
#include "colis_moyen.h"
#include "gros_colis.h"

// Construit la fenetre et initialise les dependances UI/DB.
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    // Configuration initiale des widgets d'entree/sortie.
    ui->setupUi(this);
    ui->tarifLineEdit->setReadOnly(true);
    ui->poidsLineEdit->setValidator(new QDoubleValidator(0, 10000, 2, this));

    ui->colisTableWidget->setColumnCount(4);
    ui->colisTableWidget->setHorizontalHeaderLabels(
        {tr("ID"), tr("Description"), tr("Poids (kg)"), tr("Tarif (EUR)")});
    ui->colisTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->colisTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Connexions des boutons et champs aux slots de traitement.
    connect(ui->ajouterButton, &QPushButton::clicked, this, &MainWindow::onAjouterClicked);
    connect(ui->afficherButton, &QPushButton::clicked, this, &MainWindow::onAfficherClicked);
    connect(ui->poidsLineEdit, &QLineEdit::textChanged, this, &MainWindow::mettreAJourTarif);
    connect(ui->typeComboBox, &QComboBox::currentTextChanged, this, &MainWindow::mettreAJourTarif);

    // Ouvre la base SQLite situee a cote de l'executable et charge les donnees.
    const QString chemin = QCoreApplication::applicationDirPath() + "/colis.db";
    if (!m_database.ouvrir(chemin)) {
        QMessageBox::warning(this, tr("Base de donnees"),
                             tr("Impossible d'ouvrir la base de donnees SQLite."));
    }
    mettreAJourTable();
}

// Nettoie les allocations generees par l'UI.
MainWindow::~MainWindow() {
    delete ui;
}

// Slot: ajoute un colis apres validation des saisies.
void MainWindow::onAjouterClicked() {
    // Valide les champs saisis.
    const QString description = ui->descriptionLineEdit->text().trimmed();
    bool poidsOk = false;
    const double poids = ui->poidsLineEdit->text().toDouble(&poidsOk);
    if (description.isEmpty()) {
        QMessageBox::warning(this, tr("Validation"), tr("Veuillez saisir une description."));
        return;
    }
    if (!poidsOk || poids <= 0.0) {
        QMessageBox::warning(this, tr("Validation"), tr("Le poids doit etre un nombre positif."));
        return;
    }

    const QString type = ui->typeComboBox->currentText();
    const auto colis = creerColisSelonType(type, description, poids);
    if (!colis) {
        QMessageBox::warning(this, tr("Validation"), tr("Type de colis inconnu."));
        return;
    }

    // Calcule le tarif et enregistre le colis.
    const double tarif = colis->calculerTarif();
    if (!m_database.enregistrer(description, poids, tarif)) {
        QMessageBox::warning(this, tr("Base de donnees"), tr("Erreur lors de l'enregistrement."));
        return;
    }

    QMessageBox::information(this, tr("Colis"),
                             tr("Colis enregistre (tarif calcule: %1 EUR).").arg(QString::number(tarif, 'f', 2)));
    ui->descriptionLineEdit->clear();
    ui->poidsLineEdit->clear();
    ui->tarifLineEdit->clear();

    mettreAJourTable();
}

// Slot: force le rafraichissement de la liste.
void MainWindow::onAfficherClicked() {
    mettreAJourTable();
}

// Slot: met a jour l'aperçu du tarif quand l'entree change.
void MainWindow::mettreAJourTarif() {
    // Recalcule le tarif en temps reel lors des changements d'entree.
    bool poidsOk = false;
    const double poids = ui->poidsLineEdit->text().toDouble(&poidsOk);
    if (!poidsOk || poids <= 0.0) {
        ui->tarifLineEdit->clear();
        return;
    }
    const double tarif = calculerTarifPourType(ui->typeComboBox->currentText(), poids);
    ui->tarifLineEdit->setText(QString::number(tarif, 'f', 2));
}

// Calcule un tarif sans enregistrer, pour affichage instantane.
double MainWindow::calculerTarifPourType(const QString &type, double poids) const {
    const auto colis = creerColisSelonType(type, QString(), poids);
    return colis ? colis->calculerTarif() : 0.0;
}

// Cree une instance du type de colis correspondant au choix de l'utilisateur.
std::unique_ptr<Colis> MainWindow::creerColisSelonType(const QString &type, const QString &description,
                                                      double poids) const {
    // Instancie le bon derive selon la selection utilisateur.
    if (type == QStringLiteral("Petit Colis")) {
        return std::make_unique<PetitColis>(description.toStdString(), poids);
    }
    if (type == QStringLiteral("Colis Moyen")) {
        return std::make_unique<ColisMoyen>(description.toStdString(), poids);
    }
    if (type == QStringLiteral("Gros Colis")) {
        return std::make_unique<GrosColis>(description.toStdString(), poids);
    }
    return nullptr;
}

// Repopule la vue table avec les enregistrements courants.
void MainWindow::mettreAJourTable() {
    // Recharge les donnees depuis la base et remplit le tableau.
    const auto colis = m_database.tousLesColis();
    ui->colisTableWidget->setRowCount(colis.size());
    for (int row = 0; row < colis.size(); ++row) {
        const auto &record = colis.at(row);
        QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(record.id));
        QTableWidgetItem *descriptionItem = new QTableWidgetItem(record.description);
        QTableWidgetItem *poidsItem = new QTableWidgetItem(QString::number(record.poids, 'f', 2));
        QTableWidgetItem *tarifItem = new QTableWidgetItem(QString::number(record.tarif, 'f', 2));

        ui->colisTableWidget->setItem(row, 0, idItem);
        ui->colisTableWidget->setItem(row, 1, descriptionItem);
        ui->colisTableWidget->setItem(row, 2, poidsItem);
        ui->colisTableWidget->setItem(row, 3, tarifItem);
    }
}
