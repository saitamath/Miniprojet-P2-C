#include "bras_simule.h"
#include <cmath>

BrasSimule::BrasSimule(QObject *p_parent)
    : Bras(p_parent), m_limites(LimitesArticulaires::parDefautNed())
{
    m_timer = new QTimer(this);
    m_timer->setInterval(50);                       // toutes les 50 ms
    connect(m_timer, &QTimer::timeout, this, &BrasSimule::avancer);
}

void BrasSimule::connecter()
{
    m_timer->start();                               // le "robot" se met à vivre
}

bool BrasSimule::deplacerAxes(const Axes &p_consigne)
{
    if (m_urgence) {
        emit erreur("Arrêt d'urgence actif : mouvement refusé");
        return false;
    }

    int axe = m_limites.premierAxeHorsLimites(p_consigne);
    if (axe >= 0) {
        emit erreur(QString("Axe %1 hors limites").arg(axe + 1));
        return false;
    }

    m_consigne = p_consigne;
    return true;
}

void BrasSimule::arretUrgence()
{
    m_urgence = true;
    m_consigne = m_position;                        // on s'arrête là où on est
    emit erreur("Arrêt d'urgence déclenché");
}

void BrasSimule::rearmer()
{
    m_urgence = false;
}

Axes BrasSimule::positionActuelle() const
{
    return m_position;
}

bool BrasSimule::urgenceActive() const
{
    return m_urgence;
}

void BrasSimule::avancer()
{
    const double pas = 0.02;                        // 0,02 rad toutes les 50 ms
    for (int i = 0; i < 6; ++i) {
        double ecart = m_consigne[i] - m_position[i];
        if (std::abs(ecart) <= pas)
            m_position[i] = m_consigne[i];          // arrivé
        else
            m_position[i] += std::copysign(pas, ecart);   // un petit pas vers la consigne
    }
    emit positionMiseAJour(m_position);
}
