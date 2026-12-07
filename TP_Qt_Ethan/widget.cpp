#include "widget.h"
#include <QPushButton>
#include <QVBoxLayout>

Widget::Widget(QWidget *p_parent) : QWidget(p_parent)
{
    m_labelCompteur = new QLabel("Compteur : 0");
    QPushButton *boutonAjouter = new QPushButton("Ajouter 1");

    QVBoxLayout *disposition = new QVBoxLayout(this);   // range les widgets verticalement
    disposition->addWidget(m_labelCompteur);
    disposition->addWidget(boutonAjouter);

    // A COMPLETER : remplacez les ______
   connect(boutonAjouter, &QPushButton::clicked, this, &Widget::incrementer);

   void Widget::incrementer()
   {
       m_compteur++;
       m_labelCompteur->setText("Compteur : " + QString::number(m_compteur));
   }
