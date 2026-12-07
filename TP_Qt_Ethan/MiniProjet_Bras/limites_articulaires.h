#ifndef LIMITES_ARTICULAIRES_H
#define LIMITES_ARTICULAIRES_H

#include "axes.h"

class LimitesArticulaires
{
public:
    LimitesArticulaires(const Axes &p_min, const Axes &p_max);

    static LimitesArticulaires parDefautNed();

    bool estValide(const Axes &p_consigne) const;
    int premierAxeHorsLimites(const Axes &p_consigne) const;   // -1 si tout est bon

private:
    Axes m_min;
    Axes m_max;
};

#endif
