#include "limites_articulaires.h"

LimitesArticulaires::LimitesArticulaires(const Axes &p_min, const Axes &p_max)
    : m_min(p_min), m_max(p_max)
{
}

LimitesArticulaires LimitesArticulaires::parDefautNed()
{
    // Valeurs PROVISOIRES en radians : à remplacer par tes relevés sur le robot.
    return LimitesArticulaires(Axes{{-2.9, -1.8, -1.3, -2.0, -1.9, -2.5}},
                               Axes{{ 2.9,  0.6,  1.5,  2.0,  1.9,  2.5}});
}

int LimitesArticulaires::premierAxeHorsLimites(const Axes &p_consigne) const
{
    for (int i = 0; i < 6; ++i) {
        // La forme "!(a >= min && a <= max)" refuse aussi une valeur NaN.
        if (!(p_consigne[i] >= m_min[i] && p_consigne[i] <= m_max[i]))
            return i;
    }
    return -1;
}

bool LimitesArticulaires::estValide(const Axes &p_consigne) const
{
    return premierAxeHorsLimites(p_consigne) == -1;
}
