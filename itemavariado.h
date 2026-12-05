#ifndef ITEMAVARIADO_H
#define ITEMAVARIADO_H

#include <QString>
#include <QtGlobal>

class ItemAvariado
{
public:
    ItemAvariado();

    void setDescricao(const QString& descricao);
    void setQuantidadeAvariada(int quantidade);
    void setValorUnitarioCentavos(qint64 valor);

    QString getDescricao() const;
    int getQuantidadeAvariada() const;
    qint64 getValorUnitarioCentavos() const;

    qint64 getSubtotalCentavos() const;

private:
    QString descricao;
    int quantidadeAvariada;
    qint64 valorUnitarioCentavos;
};

#endif