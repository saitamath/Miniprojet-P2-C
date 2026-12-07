#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <array>
#include "bras_simule.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *p_parent = nullptr);

private slots:
    void afficherPosition(Axes p_position);
    void afficherErreur(QString p_message);
    void allerPositionA();
    void allerZero();

private:
    BrasSimule *m_bras;
    std::array<QLabel*, 6> m_labels;
    QLabel *m_labelEtat;
};

#endif
