
#include "ocorrencia.h"

Ocorrencia::Ocorrencia()
    : id(0),
    tipo(TipoOcorrencia::NaoDefinido),
    status("Pendente"),
    orientacaoOrigem(OrientacaoOrigem::NaoInformada)
{
}

// =====================================================
// SETTERS
// =====================================================

void Ocorrencia::setId(qint64 id)
{
    this->id = id;
}

void Ocorrencia::setNumeroNF(const QString& numero)
{
    numeroNF = numero;
}

void Ocorrencia::setOrigem(const QString& origem)
{
    this->origem = origem;
}

void Ocorrencia::setTipo(TipoOcorrencia tipo)
{
    this->tipo = tipo;

    if (tipo == TipoOcorrencia::Avaria)
    {
        status = "Não informada";
    }
    else if (tipo == TipoOcorrencia::Extravio)
    {
        atualizarStatusExtravio();
    }
}

void Ocorrencia::setDestino(const QString& destino)
{
    this->destino = destino;
}

void Ocorrencia::setData(const QDate& data)
{
    this->data = data;
}

void Ocorrencia::setStatus(const QString& status)
{
    this->status = status;
}

void Ocorrencia::setOrientacaoOrigem(OrientacaoOrigem orientacao)
{
    // A orientação da origem é independente do resultado da avaria.
    orientacaoOrigem = orientacao;
}

void Ocorrencia::setResultadoAvaria(ResultadoAvaria resultado)
{
    switch (resultado)
    {
    case ResultadoAvaria::NaoInformada:
        status = "Não informada";
        break;

    case ResultadoAvaria::EmTratativa:
        status = "Em tratativa";
        break;

    case ResultadoAvaria::EntregueComRessalva:
        status = "Entregue com ressalva";
        break;

    case ResultadoAvaria::EntregueSemRessalva:
        status = "Entregue sem ressalva";
        break;
    }
}

void Ocorrencia::setObservacaoSolicitacaoBusca(
    const QString& observacao
    )
{
    observacaoSolicitacaoBusca = observacao;
}

// =====================================================
// GETTERS
// =====================================================

qint64 Ocorrencia::getId() const
{
    return id;
}

QString Ocorrencia::getNumeroNF() const
{
    return numeroNF;
}

QString Ocorrencia::getOrigem() const
{
    return origem;
}

TipoOcorrencia Ocorrencia::getTipo() const
{
    return tipo;
}

QString Ocorrencia::getTipoDescricao() const
{
    switch (tipo)
    {
    case TipoOcorrencia::Extravio:
        return "Extravio";

    case TipoOcorrencia::Avaria:
        return "Avaria";

    case TipoOcorrencia::NaoDefinido:
        return "Não definido";
    }

    return "Não definido";
}

QString Ocorrencia::getDestino() const
{
    return destino;
}

QDate Ocorrencia::getData() const
{
    return data;
}

QString Ocorrencia::getStatus() const
{
    return status;
}

OrientacaoOrigem Ocorrencia::getOrientacaoOrigem() const
{
    return orientacaoOrigem;
}

QString Ocorrencia::getOrientacaoOrigemDescricao() const
{
    switch (orientacaoOrigem)
    {
    case OrientacaoOrigem::NaoInformada:
        return "Não informada";

    case OrientacaoOrigem::EntregaParcialAutorizada:
        return "Entrega parcial autorizada";

    case OrientacaoOrigem::EntregaParaAnaliseDoCliente:
        return "Entrega para análise do cliente";

    case OrientacaoOrigem::Devolucao:
        return "Devolução";
    }

    return "Não informada";
}

ResultadoAvaria Ocorrencia::getResultadoAvaria() const
{
    if (status == "Em tratativa")
        return ResultadoAvaria::EmTratativa;

    if (status == "Entregue com ressalva")
        return ResultadoAvaria::EntregueComRessalva;

    if (status == "Entregue sem ressalva")
        return ResultadoAvaria::EntregueSemRessalva;

    // Também trata registros antigos com status "Pendente".
    return ResultadoAvaria::NaoInformada;
}

QString Ocorrencia::getResultadoAvariaDescricao() const
{
    switch (getResultadoAvaria())
    {
    case ResultadoAvaria::NaoInformada:
        return "Não informada";

    case ResultadoAvaria::EmTratativa:
        return "Em tratativa";

    case ResultadoAvaria::EntregueComRessalva:
        return "Entregue com ressalva";

    case ResultadoAvaria::EntregueSemRessalva:
        return "Entregue sem ressalva";
    }

    return "Não informada";
}

QString Ocorrencia::getObservacaoSolicitacaoBusca() const
{
    return observacaoSolicitacaoBusca;
}

// =====================================================
// SITUAÇÃO GERAL
// =====================================================

bool Ocorrencia::estaConcluida() const
{
    if (tipo == TipoOcorrencia::Avaria)
    {
        return status == "Entregue com ressalva" ||
               status == "Entregue sem ressalva";
    }

    if (tipo == TipoOcorrencia::Extravio)
    {
        return status == "Localizado" ||
               status == "Não localizado";
    }

    return false;
}

QString Ocorrencia::getSituacaoGeralDescricao() const
{
    return estaConcluida() ? "Concluída" : "Não concluída";
}

// =====================================================
// ITENS AVARIADOS
// =====================================================

void Ocorrencia::adicionarItemAvariado(const ItemAvariado& item)
{
    itensAvariados.append(item);
}

bool Ocorrencia::removerItemAvariado(int indice)
{
    if (indice < 0 || indice >= itensAvariados.size())
        return false;

    itensAvariados.removeAt(indice);
    return true;
}

const QList<ItemAvariado>& Ocorrencia::getItensAvariados() const
{
    return itensAvariados;
}

qint64 Ocorrencia::getValorTotalAvariadoCentavos() const
{
    qint64 total = 0;

    for (const ItemAvariado& item : itensAvariados)
        total += item.getSubtotalCentavos();

    return total;
}

// =====================================================
// ITENS EXTRAVIADOS
// =====================================================

void Ocorrencia::adicionarItemExtraviado(const ItemExtraviado& item)
{
    itensExtraviados.append(item);
}

bool Ocorrencia::removerItemExtraviado(int indice)
{
    if (indice < 0 || indice >= itensExtraviados.size())
        return false;

    itensExtraviados.removeAt(indice);
    return true;
}

const QList<ItemExtraviado>& Ocorrencia::getItensExtraviados() const
{
    return itensExtraviados;
}

int Ocorrencia::getQuantidadeTotalVolumesExtraviados() const
{
    int total = 0;

    for (const ItemExtraviado& item : itensExtraviados)
        total += item.getQuantidadeVolumes();

    return total;
}

qint64 Ocorrencia::getValorTotalDeclaradoExtraviadoCentavos() const
{
    qint64 total = 0;

    for (const ItemExtraviado& item : itensExtraviados)
        total += item.getValorDeclaradoCentavos();

    return total;
}

// =====================================================
// BUSCAS POR FILIAL
// =====================================================

bool Ocorrencia::adicionarBuscaFilial(const BuscaFilial& busca)
{
    if (tipo != TipoOcorrencia::Extravio ||
        busca.getFilial().trimmed().isEmpty())
    {
        return false;
    }

    for (const BuscaFilial& existente : buscasFiliais)
    {
        if (existente.getFilial().compare(
                busca.getFilial(),
                Qt::CaseInsensitive) == 0)
        {
            return false;
        }
    }

    buscasFiliais.append(busca);
    atualizarStatusExtravio();

    return true;
}

bool Ocorrencia::removerBuscaFilial(int indice)
{
    if (indice < 0 || indice >= buscasFiliais.size())
        return false;

    buscasFiliais.removeAt(indice);
    atualizarStatusExtravio();

    return true;
}

const QList<BuscaFilial>& Ocorrencia::getBuscasFiliais() const
{
    return buscasFiliais;
}

bool Ocorrencia::registrarRespostaBusca(
    int indice,
    StatusBusca resultado,
    const QString& observacao
    )
{
    if (indice < 0 || indice >= buscasFiliais.size())
        return false;

    bool sucesso = buscasFiliais[indice].registrarResposta(
        resultado,
        observacao
        );

    if (!sucesso)
        return false;

    atualizarStatusExtravio();

    return true;
}

// =====================================================
// ATUALIZAR STATUS GERAL DO EXTRAVIO
// =====================================================

void Ocorrencia::atualizarStatusExtravio()
{
    if (tipo != TipoOcorrencia::Extravio)
        return;

    if (buscasFiliais.isEmpty())
    {
        status = "Pendente";
        return;
    }

    bool todasConcluidas = true;

    for (const BuscaFilial& busca : buscasFiliais)
    {
        if (busca.getStatus() == StatusBusca::Localizado)
        {
            status = "Localizado";
            return;
        }

        if (busca.getStatus() == StatusBusca::AguardandoResposta)
        {
            todasConcluidas = false;
        }
    }

    status = todasConcluidas ? "Não localizado" : "Em busca";
}
