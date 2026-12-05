
#ifndef OCORRENCIA_H
#define OCORRENCIA_H

#include <QString>
#include <QDate>
#include <QList>
#include <QtGlobal>

#include "itemavariado.h"
#include "itemextraviado.h"
#include "buscafilial.h"

enum class TipoOcorrencia
{
    NaoDefinido,
    Extravio,
    Avaria
};

enum class OrientacaoOrigem
{
    NaoInformada,
    EntregaParcialAutorizada,
    EntregaParaAnaliseDoCliente,
    Devolucao
};

enum class ResultadoAvaria
{
    NaoInformada,
    EmTratativa,
    EntregueComRessalva,
    EntregueSemRessalva
};

class Ocorrencia
{
public:
    Ocorrencia();

    // SETTERS
    void setId(qint64 id);
    void setNumeroNF(const QString& numero);
    void setOrigem(const QString& origem);
    void setTipo(TipoOcorrencia tipo);
    void setDestino(const QString& destino);
    void setData(const QDate& data);
    void setStatus(const QString& status);
    void setOrientacaoOrigem(OrientacaoOrigem orientacao);
    void setResultadoAvaria(ResultadoAvaria resultado);

    void setObservacaoSolicitacaoBusca(const QString& observacao);

    // GETTERS
    qint64 getId() const;
    QString getNumeroNF() const;
    QString getOrigem() const;
    TipoOcorrencia getTipo() const;
    QString getTipoDescricao() const;
    QString getDestino() const;
    QDate getData() const;
    QString getStatus() const;

    OrientacaoOrigem getOrientacaoOrigem() const;
    QString getOrientacaoOrigemDescricao() const;

    ResultadoAvaria getResultadoAvaria() const;
    QString getResultadoAvariaDescricao() const;

    QString getObservacaoSolicitacaoBusca() const;

    // SITUAÇÃO GERAL
    bool estaConcluida() const;
    QString getSituacaoGeralDescricao() const;

    // ITENS AVARIADOS
    void adicionarItemAvariado(const ItemAvariado& item);
    bool removerItemAvariado(int indice);
    const QList<ItemAvariado>& getItensAvariados() const;
    qint64 getValorTotalAvariadoCentavos() const;

    // ITENS EXTRAVIADOS
    void adicionarItemExtraviado(const ItemExtraviado& item);
    bool removerItemExtraviado(int indice);
    const QList<ItemExtraviado>& getItensExtraviados() const;
    int getQuantidadeTotalVolumesExtraviados() const;
    qint64 getValorTotalDeclaradoExtraviadoCentavos() const;

    // BUSCAS POR FILIAL
    bool adicionarBuscaFilial(const BuscaFilial& busca);
    bool removerBuscaFilial(int indice);
    const QList<BuscaFilial>& getBuscasFiliais() const;

    bool registrarRespostaBusca(
        int indice,
        StatusBusca resultado,
        const QString& observacao
        );

private:
    qint64 id;
    QString numeroNF;
    QString origem;
    TipoOcorrencia tipo;
    QString destino;
    QDate data;
    QString status;

    OrientacaoOrigem orientacaoOrigem;
    QString observacaoSolicitacaoBusca;

    QList<ItemAvariado> itensAvariados;
    QList<ItemExtraviado> itensExtraviados;
    QList<BuscaFilial> buscasFiliais;

    void atualizarStatusExtravio();
};

#endif // OCORRENCIA_H
