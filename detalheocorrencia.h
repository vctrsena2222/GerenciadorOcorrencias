
#ifndef DETALHEOCORRENCIA_H
#define DETALHEOCORRENCIA_H

#include <QDialog>
#include "ocorrencia.h"
#include <QStringList>

class QLabel;
class QLineEdit;
class QSpinBox;
class QDoubleSpinBox;
class QTableWidget;
class QListWidget;
class QVBoxLayout;
class QComboBox;

class DetalheOcorrencia : public QDialog
{
public:
    explicit DetalheOcorrencia(
        Ocorrencia& ocorrencia,
        const QStringList& filiaisDisponiveis,
        QWidget *parent = nullptr
        );

private:

    QStringList filiaisDisponiveis;
    Ocorrencia& ocorrencia;

    // AVARIA
    QComboBox* comboResultadoAvaria = nullptr;

    QLineEdit* campoDescricaoAvaria = nullptr;
    QSpinBox* campoQuantidadeAvariada = nullptr;
    QDoubleSpinBox* campoValorUnitario = nullptr;

    QTableWidget* tabelaItensAvariados = nullptr;
    QLabel* labelTotalAvaria = nullptr;

    // EXTRAVIO - MERCADORIAS
    QLineEdit* campoDescricaoExtravio = nullptr;
    QSpinBox* campoQuantidadeVolumes = nullptr;
    QDoubleSpinBox* campoValorDeclarado = nullptr;

    QTableWidget* tabelaItensExtraviados = nullptr;
    QLabel* labelResumoExtravio = nullptr;

    // EXTRAVIO - SOLICITAÇÕES
    QLineEdit* campoObservacaoSolicitacao = nullptr;
    QListWidget* listaFiliaisPassagem = nullptr;
    QTableWidget* tabelaBuscas = nullptr;

    // INFORMAÇÕES GERAIS
    QLabel* labelStatusGeral = nullptr;

    void montarInterface();
    void montarAreaAvaria(QVBoxLayout* layoutPrincipal);
    void montarAreaExtravio(QVBoxLayout* layoutPrincipal);

    // Avaria
    void adicionarItemAvariado();
    void removerItemAvariado();
    void atualizarTabelaAvariados();
    void atualizarTotalAvaria();

    // Extravio
    void adicionarItemExtraviado();
    void removerItemExtraviado();
    void atualizarTabelaExtraviados();
    void atualizarResumoExtravio();

    void atualizarListaFiliaisPassagem();
    void registrarSolicitacoes();
    void atualizarTabelaBuscas();
    void removerBuscaSelecionada();

    void atualizarStatusGeral();

    QString formatarMoeda(qint64 centavos) const;
};

#endif
