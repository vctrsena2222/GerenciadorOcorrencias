#ifndef ITEMEXTRAVIADO_H
#define ITEMEXTRAVIADO_H

#include <QString>
#include <QtGlobal>

class ItemExtraviado
{
public:
    ItemExtraviado();

    void setDescricao(const QString& descricao);
    void setQuantidadeVolumes(int quantidade);
    void setValorDeclaradoCentavos(qint64 valor);

    QString getDescricao() const;
    int getQuantidadeVolumes() const;
    qint64 getValorDeclaradoCentavos() const;

private:
    QString descricao;
    int quantidadeVolumes;
    qint64 valorDeclaradoCentavos;
};

#endif // ITEMEXTRAVIADO_H