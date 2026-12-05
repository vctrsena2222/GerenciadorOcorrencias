
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QtGlobal>

#include "ocorrencia.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QResizeEvent;
class BancoDeDados;
class QStackedWidget;
class QTableWidget;
class QComboBox;
class QLineEdit;
class QDateEdit;
class QLabel;
class QListWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(
        const QList<Ocorrencia>& ocorrenciasCarregadas,
        BancoDeDados& bancoDados,
        QWidget *parent = nullptr
        );

    ~MainWindow() override;

private:
    Ui::MainWindow *ui = nullptr;

    BancoDeDados* bancoDados = nullptr;

    QList<Ocorrencia> ocorrencias;

    // =====================================================
    // NAVEGAÇÃO E PÁGINAS
    // =====================================================

    QStackedWidget* stackedPaginas = nullptr;

    void configurarPaginas();

    QWidget* criarPaginaMinhasSolicitacoes();
    QWidget* criarPaginaRelatorios();
    QWidget* criarPaginaConfiguracoes();

    void navegarParaInicio();
    void navegarParaMinhasSolicitacoes(bool apenasAbertas);
    void navegarParaRelatorios();
    void navegarParaConfiguracoes();

    // =====================================================
    // CONFIGURAÇÕES
    // =====================================================

    QListWidget* listaFiliaisConfiguracoes = nullptr;

    void carregarListaFiliaisConfiguracoes();

    void adicionarFilialConfiguracoes();
    void renomearFilialConfiguracoes();
    void excluirFilialConfiguracoes();

    // =====================================================
    // MINHAS SOLICITAÇÕES
    // =====================================================

    QTableWidget* tabelaMinhasSolicitacoes = nullptr;

    QLineEdit* campoBuscaSolicitacoes = nullptr;

    QComboBox* filtroTipoSolicitacoes = nullptr;
    QComboBox* filtroSituacaoSolicitacoes = nullptr;

    void aplicarFiltrosSolicitacoes();

    // =====================================================
    // RELATÓRIOS
    // =====================================================

    QDateEdit* filtroDataInicioRelatorio = nullptr;
    QDateEdit* filtroDataFimRelatorio = nullptr;

    QComboBox* filtroTipoRelatorio = nullptr;

    QLabel* lblTotalRelatorio = nullptr;
    QLabel* lblAbertasRelatorio = nullptr;
    QLabel* lblConcluidasRelatorio = nullptr;
    QLabel* lblAvariasRelatorio = nullptr;
    QLabel* lblExtraviosRelatorio = nullptr;

    QTableWidget* tabelaRelatorioFiliais = nullptr;

    QList<Ocorrencia> obterOcorrenciasFiltradasRelatorio() const;

    void atualizarRelatorios();
    void exportarRelatorioCsv();

    // =====================================================
    // OCORRÊNCIAS
    // =====================================================

    void abrirNovaSolicitacao();
    void abrirDetalhes(qint64 id);
    void excluirOcorrencia(qint64 id);

    void adicionarOcorrenciaNaTabela(
        const Ocorrencia& ocorrencia
        );

    void adicionarOcorrenciaEmTabela(
        QTableWidget* tabela,
        const Ocorrencia& ocorrencia
        );

    void atualizarLinhaOcorrenciaNasTabelas(qint64 id);

    void tratarCliqueCelulaTabela(
        QTableWidget* tabela,
        int linha,
        int coluna
        );

    // =====================================================
    // INDICADORES E TABELAS
    // =====================================================

    void atualizarIndicadores();

    void configurarTabela(QTableWidget* tabela);

    void ajustarColunasTabela();

protected:
    void resizeEvent(QResizeEvent *event) override;
};

#endif
