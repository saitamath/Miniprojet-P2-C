#include "bras_simule.h"
#include <cmath>

// Limites provisoires, en radians. À REMPLACER par les valeurs de la doc Niryo.
static const double LIMITE_MIN[6] = {-2.9, -1.8, -1.3, -2.0, -1.9, -2.5};
static const double LIMITE_MAX[6] = { 2.9,  0.6,  1.5,  2.0,  1.9,  2.5};

BrasSimule::BrasSimule(QObject *p_parent) : Bras(p_parent)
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
    for (int i = 0; i < 6; ++i) {
        if (p_consigne[i] < LIMITE_MIN[i] || p_consigne[i] > LIMITE_MAX[i]) {
            emit erreur(QString("Axe %1 hors limites").arg(i + 1));
            return false;
        }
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
