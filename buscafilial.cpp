#include "buscafilial.h"

BuscaFilial::BuscaFilial(const QString& filial)
    : filial(filial.trimmed()),
    status(StatusBusca::AguardandoResposta)
{
}

// GETTERS

QString BuscaFilial::getFilial() const
{
    return filial;
}

StatusBusca BuscaFilial::getStatus() const
{
    return status;
}

QString BuscaFilial::getObservacao() const
{
    return observacao;
}

QDate BuscaFilial::getDataResposta() const
{
    return dataResposta;
}

QString BuscaFilial::getStatusDescricao() const
{
    switch (status)
    {
    case StatusBusca::AguardandoResposta:
        return "Aguardando resposta";

    case StatusBusca::Localizado:
        return "Localizado";

    case StatusBusca::NaoLocalizado:
        return "Não localizado";
    }

    return "Desconhecido";
}

// REGISTRAR RESPOSTA

bool BuscaFilial::registrarResposta(
    StatusBusca resultado,
    const QString& observacao
    )
{
    if (resultado == StatusBusca::AguardandoResposta)
    {
        return false;
    }

    status = resultado;
    this->observacao = observacao.trimmed();
    dataResposta = QDate::currentDate();

    return true;
}

// RESTAURAR ESTADO ARMAZENADO

void BuscaFilial::restaurarEstado(
    StatusBusca status,
    const QDate& dataResposta,
    const QString& observacao
    )
{
    this->status = status;
    this->dataResposta = dataResposta;
    this->observacao = observacao;
}