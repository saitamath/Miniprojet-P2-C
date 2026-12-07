#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QLabel>

class Widget : public QWidget
{
    Q_OBJECT
public:
    Widget(QWidget *p_parent = nullptr);

  private slots:
      void incrementer();

  private:
      QLabel *m_labelCompteur;
      int m_compteur = 0;
  };

  #endif
