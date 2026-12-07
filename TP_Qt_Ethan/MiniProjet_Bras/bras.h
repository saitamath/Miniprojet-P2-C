#ifndef BRAS_H
#define BRAS_H

#include <QObject>
#include <QString>
#include <array>

using Axes = std::array<double, 6>;   // les 6 angles, en radians

class Bras : public QObject
{
    Q_OBJECT
public:
    explicit Bras(QObject *p_parent = nullptr) : QObject(p_parent) {}
    virtual ~Bras() = default;

    virtual void connecter() = 0;
    virtual bool deplacerAxes(const Axes &p_consigne) = 0;
    virtual void arretUrgence() = 0;
    virtual void rearmer() = 0;
    virtual Axes positionActuelle() const = 0;
    virtual bool urgenceActive() const = 0;

signals:
    void positionMiseAJour(Axes p_position);
    void erreur(QString p_message);
};

#endif
