#include "mainwindow.h"
#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *p_parent) : QMainWindow(p_parent)
{
    m_bras = new BrasSimule(this);

    QWidget *centre = new QWidget(this);
    QVBoxLayout *disposition = new QVBoxLayout(centre);

    for (int i = 0; i < 6; ++i) {
        m_labels[i] = new QLabel(QString("Axe %1 : 0.00 rad").arg(i + 1));
        disposition->addWidget(m_labels[i]);
    }

    m_labelEtat = new QLabel("État : prêt");
    QPushButton *boutonA        = new QPushButton("Aller à la position A");
    QPushButton *boutonZero     = new QPushButton("Retour à zéro");
    QPushButton *boutonUrgence  = new QPushButton("ARRÊT D'URGENCE");
    QPushButton *boutonRearmer  = new QPushButton("Réarmer");

    disposition->addWidget(m_labelEtat);
    disposition->addWidget(boutonA);
    disposition->addWidget(boutonZero);
    disposition->addWidget(boutonUrgence);
    disposition->addWidget(boutonRearmer);
    setCentralWidget(centre);

    connect(boutonA,       &QPushButton::clicked, this,    &MainWindow::allerPositionA);
    connect(boutonZero,    &QPushButton::clicked, this,    &MainWindow::allerZero);
    connect(boutonUrgence, &QPushButton::clicked, m_bras,  &Bras::arretUrgence);
    connect(boutonRearmer, &QPushButton::clicked, m_bras,  &Bras::rearmer);
    connect(m_bras, &Bras::positionMiseAJour, this, &MainWindow::afficherPosition);
    connect(m_bras, &Bras::erreur,            this, &MainWindow::afficherErreur);

    m_bras->connecter();
}

void MainWindow::afficherPosition(Axes p_position)
{
    for (int i = 0; i < 6; ++i)
        m_labels[i]->setText(QString("Axe %1 : %2 rad").arg(i + 1).arg(p_position[i], 0, 'f', 2));
}

void MainWindow::afficherErreur(QString p_message)
{
    m_labelEtat->setText("Alerte : " + p_message);
}

void MainWindow::allerPositionA()
{
    Axes cible = {0.5, -0.5, 0.5, 0.0, 0.5, 0.0};
    if (m_bras->deplacerAxes(cible))
        m_labelEtat->setText("État : déplacement en cours");
}

void MainWindow::allerZero()
{
    Axes zero = {0, 0, 0, 0, 0, 0};
    if (m_bras->deplacerAxes(zero))
        m_labelEtat->setText("État : retour à zéro");
}
