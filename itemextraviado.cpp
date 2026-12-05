#include "itemextraviado.h"

ItemExtraviado::ItemExtraviado()
    : quantidadeVolumes(0),
    valorDeclaradoCentavos(0)
{
}

void ItemExtraviado::setDescricao(const QString& descricao)
{
    this->descricao = descricao.trimmed();
}
void ItemExtraviado::setQuantidadeVolumes(int quantidade)
{
    if (quantidade <= 0)
        return;

    quantidadeVolumes = quantidade;
}

void ItemExtraviado::setValorDeclaradoCentavos(qint64 valor)
{
    if (valor < 0)
        return;

    valorDeclaradoCentavos = valor;
}

QString ItemExtraviado::getDescricao() const
{
    return descricao;
}

int ItemExtraviado::getQuantidadeVolumes() const
{
    return quantidadeVolumes;
}

qint64 ItemExtraviado::getValorDeclaradoCentavos() const
{
    return valorDeclaradoCentavos;
}