#include "itemavariado.h"

ItemAvariado::ItemAvariado()
    : quantidadeAvariada(0),
    valorUnitarioCentavos(0)
{
}

void ItemAvariado::setDescricao(const QString& descricao)
{
    this->descricao = descricao.trimmed();
}

void ItemAvariado::setQuantidadeAvariada(int quantidade)
{
    if (quantidade <= 0)
        return;

    quantidadeAvariada = quantidade;
}

void ItemAvariado::setValorUnitarioCentavos(qint64 valor)
{
    if (valor < 0)
        return;

    valorUnitarioCentavos = valor;
}

QString ItemAvariado::getDescricao() const
{
    return descricao;
}

int ItemAvariado::getQuantidadeAvariada() const
{
    return quantidadeAvariada;
}

qint64 ItemAvariado::getValorUnitarioCentavos() const
{
    return valorUnitarioCentavos;
}

qint64 ItemAvariado::getSubtotalCentavos() const
{
    return quantidadeAvariada * valorUnitarioCentavos;
}