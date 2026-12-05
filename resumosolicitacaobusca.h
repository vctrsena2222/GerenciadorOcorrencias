
#ifndef RESUMOSOLICITACAOBUSCA_H
#define RESUMOSOLICITACAOBUSCA_H

#include <QDialog>

#include "ocorrencia.h"

class QLabel;
class QTableWidget;
class QComboBox;
class QLineEdit;
class QGroupBox;

class ResumoSolicitacaoBusca : public QDialog
{
public:
    explicit ResumoSolicitacaoBusca(
        Ocorrencia& ocorrencia,
        QWidget *parent = nullptr
        );

private:
    Ocorrencia& ocorrencia;

    QTableWidget* tabelaMercadorias = nullptr;
    QTableWidget* tabelaFiliais = nullptr;

    QLabel* labelTotalVolumes = nullptr;
    QLabel* labelValorTotal = nullptr;
    QLabel* labelStatusGeral = nullptr;
    QLabel* labelOrientacaoOrigem = nullptr;

    QComboBox* comboResultado = nullptr;
    QLineEdit* campoObservacao = nullptr;

    QGroupBox* grupoMercadorias = nullptr;
    QGroupBox* grupoFiliais = nullptr;
    QGroupBox* grupoOrientacao = nullptr;

    void montarInterface();

    void carregarMercadorias();
    void carregarFiliais();
    void carregarItensAvariados();

    void registrarRespostaSelecionada();

    void atualizarStatusGeral();

    QString formatarMoeda(qint64 centavos) const;
};

#endif // RESUMOSOLICITACAOBUSCA_H
