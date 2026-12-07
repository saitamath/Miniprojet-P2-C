#ifndef BRAS_SIMULE_H
#define BRAS_SIMULE_H

#include "bras.h"
#include <QTimer>

class BrasSimule : public Bras
{
    Q_OBJECT
public:
    explicit BrasSimule(QObject *p_parent = nullptr);

    void connecter() override;
    bool deplacerAxes(const Axes &p_consigne) override;
    void arretUrgence() override;
    void rearmer() override;
    Axes positionActuelle() const override;
    bool urgenceActive() const override;

private slots:
    void avancer();

private:
    Axes m_position{};     // position actuelle (tout à 0 au départ)
    Axes m_consigne{};     // position à atteindre
    bool m_urgence = false;
    QTimer *m_timer;
};

#endif
