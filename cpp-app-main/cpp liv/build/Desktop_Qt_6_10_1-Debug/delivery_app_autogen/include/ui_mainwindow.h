/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox;
    QFormLayout *formLayout;
    QLabel *labelDescription;
    QLineEdit *descriptionLineEdit;
    QLabel *labelPoids;
    QLineEdit *poidsLineEdit;
    QLabel *labelType;
    QComboBox *typeComboBox;
    QLabel *labelTarif;
    QLineEdit *tarifLineEdit;
    QHBoxLayout *buttonLayout;
    QPushButton *ajouterButton;
    QSpacerItem *horizontalSpacer;
    QPushButton *afficherButton;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout_2;
    QTableWidget *colisTableWidget;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(700, 460);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName("groupBox");
        formLayout = new QFormLayout(groupBox);
        formLayout->setObjectName("formLayout");
        labelDescription = new QLabel(groupBox);
        labelDescription->setObjectName("labelDescription");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, labelDescription);

        descriptionLineEdit = new QLineEdit(groupBox);
        descriptionLineEdit->setObjectName("descriptionLineEdit");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, descriptionLineEdit);

        labelPoids = new QLabel(groupBox);
        labelPoids->setObjectName("labelPoids");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, labelPoids);

        poidsLineEdit = new QLineEdit(groupBox);
        poidsLineEdit->setObjectName("poidsLineEdit");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, poidsLineEdit);

        labelType = new QLabel(groupBox);
        labelType->setObjectName("labelType");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, labelType);

        typeComboBox = new QComboBox(groupBox);
        typeComboBox->addItem(QString());
        typeComboBox->addItem(QString());
        typeComboBox->addItem(QString());
        typeComboBox->setObjectName("typeComboBox");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, typeComboBox);

        labelTarif = new QLabel(groupBox);
        labelTarif->setObjectName("labelTarif");

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, labelTarif);

        tarifLineEdit = new QLineEdit(groupBox);
        tarifLineEdit->setObjectName("tarifLineEdit");

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, tarifLineEdit);

        buttonLayout = new QHBoxLayout();
        buttonLayout->setObjectName("buttonLayout");
        ajouterButton = new QPushButton(groupBox);
        ajouterButton->setObjectName("ajouterButton");

        buttonLayout->addWidget(ajouterButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonLayout->addItem(horizontalSpacer);

        afficherButton = new QPushButton(groupBox);
        afficherButton->setObjectName("afficherButton");

        buttonLayout->addWidget(afficherButton);


        formLayout->setLayout(4, QFormLayout::ItemRole::SpanningRole, buttonLayout);


        verticalLayout->addWidget(groupBox);

        groupBox_2 = new QGroupBox(centralwidget);
        groupBox_2->setObjectName("groupBox_2");
        verticalLayout_2 = new QVBoxLayout(groupBox_2);
        verticalLayout_2->setObjectName("verticalLayout_2");
        colisTableWidget = new QTableWidget(groupBox_2);
        colisTableWidget->setObjectName("colisTableWidget");
        colisTableWidget->setColumnCount(4);
        colisTableWidget->setRowCount(0);

        verticalLayout_2->addWidget(colisTableWidget);


        verticalLayout->addWidget(groupBox_2);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Gestion des colis", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "Ajouter un colis", nullptr));
        labelDescription->setText(QCoreApplication::translate("MainWindow", "Description", nullptr));
        labelPoids->setText(QCoreApplication::translate("MainWindow", "Poids (kg)", nullptr));
        labelType->setText(QCoreApplication::translate("MainWindow", "Type", nullptr));
        typeComboBox->setItemText(0, QCoreApplication::translate("MainWindow", "Petit Colis", nullptr));
        typeComboBox->setItemText(1, QCoreApplication::translate("MainWindow", "Colis Moyen", nullptr));
        typeComboBox->setItemText(2, QCoreApplication::translate("MainWindow", "Gros Colis", nullptr));

        labelTarif->setText(QCoreApplication::translate("MainWindow", "Tarif (EUR)", nullptr));
        ajouterButton->setText(QCoreApplication::translate("MainWindow", "Ajouter", nullptr));
        afficherButton->setText(QCoreApplication::translate("MainWindow", "Afficher tous les colis", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("MainWindow", "Colis enregistres", nullptr));
        colisTableWidget->setHorizontalHeaderLabels(QStringList{
            QCoreApplication::translate("MainWindow", "ID", nullptr),
            QCoreApplication::translate("MainWindow", "Description", nullptr),
            QCoreApplication::translate("MainWindow", "Poids (kg)", nullptr),
            QCoreApplication::translate("MainWindow", "Tarif (EUR)", nullptr)});
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
