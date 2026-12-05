#include "resumosolicitacaobusca.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QComboBox>
#include <QLineEdit>
#include <QMessageBox>
#include <QLocale>


ResumoSolicitacaoBusca::ResumoSolicitacaoBusca(
    Ocorrencia& ocorrencia,
    QWidget *parent
    )
    : QDialog(parent),
    ocorrencia(ocorrencia)
{
    setWindowTitle("Acompanhamento das solicitações de busca");
    setMinimumSize(750, 600);
    resize(900, 700);

    montarInterface();

    carregarMercadorias();
    carregarFiliais();
    atualizarStatusGeral();
}


// =====================================================
// MONTAR INTERFACE
// =====================================================

void ResumoSolicitacaoBusca::montarInterface()
{
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(this);

    QLabel* titulo = new QLabel(
        "Acompanhamento da solicitação de busca",
        this
        );

    titulo->setStyleSheet(
        "font-size: 20px;"
        "font-weight: bold;"
        );

    layoutPrincipal->addWidget(titulo);


    // IDENTIFICAÇÃO

    QGroupBox* grupoIdentificacao = new QGroupBox(
        "Identificação da ocorrência",
        this
        );

    QFormLayout* formulario =
        new QFormLayout(grupoIdentificacao);

    formulario->addRow(
        "Nota fiscal:",
        new QLabel(ocorrencia.getNumeroNF(), this)
        );

    formulario->addRow(
        "Filial de origem:",
        new QLabel(ocorrencia.getOrigem(), this)
        );

    formulario->addRow(
        "Filial de destino:",
        new QLabel(ocorrencia.getDestino(), this)
        );

    formulario->addRow(
        "Data da ocorrência:",
        new QLabel(
            ocorrencia.getData().toString("dd/MM/yyyy"),
            this
            )
        );

    labelStatusGeral = new QLabel(this);

    formulario->addRow(
        "Status geral:",
        labelStatusGeral
        );

    layoutPrincipal->addWidget(grupoIdentificacao);


    // MERCADORIAS

    QGroupBox* grupoMercadorias = new QGroupBox(
        "Mercadorias procuradas",
        this
        );

    QVBoxLayout* layoutMercadorias =
        new QVBoxLayout(grupoMercadorias);

    tabelaMercadorias = new QTableWidget(this);

    tabelaMercadorias->setColumnCount(3);

    tabelaMercadorias->setHorizontalHeaderLabels({
        "Descrição",
        "Volumes",
        "Valor declarado"
    });

    tabelaMercadorias->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    tabelaMercadorias->setSelectionMode(
        QAbstractItemView::NoSelection
        );

    tabelaMercadorias->verticalHeader()->setVisible(false);

    tabelaMercadorias->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::Stretch
        );

    tabelaMercadorias->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::ResizeToContents
        );

    tabelaMercadorias->horizontalHeader()->setSectionResizeMode(
        2, QHeaderView::ResizeToContents
        );

    layoutMercadorias->addWidget(tabelaMercadorias);

    labelTotalVolumes = new QLabel(this);
    labelValorTotal = new QLabel(this);

    layoutMercadorias->addWidget(labelTotalVolumes);
    layoutMercadorias->addWidget(labelValorTotal);

    layoutPrincipal->addWidget(grupoMercadorias);


    // OBSERVAÇÕES DA SOLICITAÇÃO

    QGroupBox* grupoObservacoes = new QGroupBox(
        "Orientações para a filial",
        this
        );

    QVBoxLayout* layoutObservacoes =
        new QVBoxLayout(grupoObservacoes);

    QString observacao =
        ocorrencia.getObservacaoSolicitacaoBusca().trimmed();

    QLabel* labelObservacao = new QLabel(
        observacao.isEmpty()
            ? "Nenhuma orientação adicional foi informada."
            : observacao,
        this
        );

    labelObservacao->setWordWrap(true);

    layoutObservacoes->addWidget(labelObservacao);

    layoutPrincipal->addWidget(grupoObservacoes);


    // FILIAIS SOLICITADAS

    QGroupBox* grupoFiliais = new QGroupBox(
        "Solicitações por filial",
        this
        );

    QVBoxLayout* layoutFiliais =
        new QVBoxLayout(grupoFiliais);

    tabelaFiliais = new QTableWidget(this);

    tabelaFiliais->setColumnCount(4);

    tabelaFiliais->setHorizontalHeaderLabels({
        "Filial",
        "Situação",
        "Data da resposta",
        "Observação"
    });

    tabelaFiliais->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    tabelaFiliais->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    tabelaFiliais->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    tabelaFiliais->setSortingEnabled(false);

    tabelaFiliais->verticalHeader()->setVisible(false);

    tabelaFiliais->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents
        );

    tabelaFiliais->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::ResizeToContents
        );

    tabelaFiliais->horizontalHeader()->setSectionResizeMode(
        2, QHeaderView::ResizeToContents
        );

    tabelaFiliais->horizontalHeader()->setSectionResizeMode(
        3, QHeaderView::Stretch
        );

    layoutFiliais->addWidget(tabelaFiliais);


    // FORMULÁRIO DE ATUALIZAÇÃO

    QGroupBox* grupoAtualizacao = new QGroupBox(
        "Registrar / atualizar resposta da filial",
        this
        );

    QFormLayout* formularioAtualizacao =
        new QFormLayout(grupoAtualizacao);

    comboResultado = new QComboBox(this);

    comboResultado->addItem("Selecione o resultado");

    comboResultado->addItem(
        "Localizado",
        static_cast<int>(StatusBusca::Localizado)
        );

    comboResultado->addItem(
        "Não localizado",
        static_cast<int>(StatusBusca::NaoLocalizado)
        );

    campoObservacao = new QLineEdit(this);

    campoObservacao->setPlaceholderText(
        "Observação da resposta (opcional)"
        );

    formularioAtualizacao->addRow(
        "Resultado:",
        comboResultado
        );

    formularioAtualizacao->addRow(
        "Observação:",
        campoObservacao
        );

    layoutFiliais->addWidget(grupoAtualizacao);


    QPushButton* botaoAtualizar = new QPushButton(
        "Registrar / Atualizar resposta",
        this
        );

    layoutFiliais->addWidget(botaoAtualizar);

    layoutPrincipal->addWidget(grupoFiliais);


    QPushButton* botaoFechar = new QPushButton(
        "Fechar",
        this
        );

    layoutPrincipal->addWidget(botaoFechar);


    // CONEXÕES

    connect(
        botaoAtualizar,
        &QPushButton::clicked,
        this,
        &ResumoSolicitacaoBusca::registrarRespostaSelecionada
        );

    connect(
        botaoFechar,
        &QPushButton::clicked,
        this,
        &QDialog::accept
        );
}


// =====================================================
// CARREGAR MERCADORIAS
// =====================================================

void ResumoSolicitacaoBusca::carregarMercadorias()
{
    const QList<ItemExtraviado>& itens =
        ocorrencia.getItensExtraviados();

    tabelaMercadorias->setRowCount(
        static_cast<int>(itens.size())
        );

    for (qsizetype i = 0; i < itens.size(); ++i)
    {
        const ItemExtraviado& item = itens.at(i);

        int linha = static_cast<int>(i);

        tabelaMercadorias->setItem(
            linha,
            0,
            new QTableWidgetItem(item.getDescricao())
            );

        tabelaMercadorias->setItem(
            linha,
            1,
            new QTableWidgetItem(
                QString::number(item.getQuantidadeVolumes())
                )
            );

        tabelaMercadorias->setItem(
            linha,
            2,
            new QTableWidgetItem(
                formatarMoeda(item.getValorDeclaradoCentavos())
                )
            );
    }

    labelTotalVolumes->setText(
        "Total de volumes: " +
        QString::number(
            ocorrencia.getQuantidadeTotalVolumesExtraviados()
            )
        );

    labelValorTotal->setText(
        "Valor declarado total: " +
        formatarMoeda(
            ocorrencia.getValorTotalDeclaradoExtraviadoCentavos()
            )
        );
}


// =====================================================
// CARREGAR FILIAIS
// =====================================================

void ResumoSolicitacaoBusca::carregarFiliais()
{
    const QList<BuscaFilial>& buscas =
        ocorrencia.getBuscasFiliais();

    tabelaFiliais->setRowCount(
        static_cast<int>(buscas.size())
        );

    for (qsizetype i = 0; i < buscas.size(); ++i)
    {
        const BuscaFilial& busca = buscas.at(i);

        int linha = static_cast<int>(i);

        QString situacao;

        switch (busca.getStatus())
        {
        case StatusBusca::AguardandoResposta:
            situacao = "Aguardando atualização";
            break;

        case StatusBusca::Localizado:
            situacao = "Localizado";
            break;

        case StatusBusca::NaoLocalizado:
            situacao = "Não localizado";
            break;
        }

        QString data = busca.getDataResposta().isValid()
                           ? busca.getDataResposta().toString("dd/MM/yyyy")
                           : "—";

        QTableWidgetItem* itemFilial =
            new QTableWidgetItem(busca.getFilial());

        // Guardamos o índice do objeto correspondente.
        itemFilial->setData(Qt::UserRole, static_cast<int>(i));

        tabelaFiliais->setItem(
            linha,
            0,
            itemFilial
            );

        tabelaFiliais->setItem(
            linha,
            1,
            new QTableWidgetItem(situacao)
            );

        tabelaFiliais->setItem(
            linha,
            2,
            new QTableWidgetItem(data)
            );

        tabelaFiliais->setItem(
            linha,
            3,
            new QTableWidgetItem(busca.getObservacao())
            );
    }
}


// =====================================================
// REGISTRAR / ATUALIZAR RESPOSTA
// =====================================================

void ResumoSolicitacaoBusca::registrarRespostaSelecionada()
{
    int linha = tabelaFiliais->currentRow();

    if (linha < 0)
    {
        QMessageBox::information(
            this,
            "Seleção necessária",
            "Selecione uma filial na tabela."
            );

        return;
    }

    QTableWidgetItem* itemFilial =
        tabelaFiliais->item(linha, 0);

    if (!itemFilial)
    {
        return;
    }

    int indice = itemFilial->data(Qt::UserRole).toInt();

    const QList<BuscaFilial>& buscas =
        ocorrencia.getBuscasFiliais();

    if (indice < 0 || indice >= buscas.size())
    {
        QMessageBox::warning(
            this,
            "Erro",
            "Não foi possível identificar a solicitação."
            );

        return;
    }

    if (comboResultado->currentIndex() <= 0)
    {
        QMessageBox::warning(
            this,
            "Resultado obrigatório",
            "Selecione Localizado ou Não localizado."
            );

        return;
    }

    bool conversaoValida = false;

    int valorStatus = comboResultado->currentData().toInt(
        &conversaoValida
        );

    if (!conversaoValida)
    {
        return;
    }

    StatusBusca resultado =
        static_cast<StatusBusca>(valorStatus);

    // Se já havia resposta, confirmamos sua substituição.

    if (buscas[indice].getStatus() !=
        StatusBusca::AguardandoResposta)
    {
        QMessageBox::StandardButton confirmacao =
            QMessageBox::question(
                this,
                "Atualizar resposta",
                "Esta filial já possui uma resposta registrada. "
                "Deseja substituí-la?",
                QMessageBox::Yes | QMessageBox::No
                );

        if (confirmacao != QMessageBox::Yes)
        {
            return;
        }
    }

    bool sucesso = ocorrencia.registrarRespostaBusca(
        indice,
        resultado,
        campoObservacao->text()
        );

    if (!sucesso)
    {
        QMessageBox::warning(
            this,
            "Erro",
            "Não foi possível atualizar a solicitação."
            );

        return;
    }

    comboResultado->setCurrentIndex(0);
    campoObservacao->clear();

    carregarFiliais();
    atualizarStatusGeral();

    QMessageBox::information(
        this,
        "Resposta registrada",
        "A resposta da filial foi atualizada."
        );
}


// =====================================================
// ATUALIZAR STATUS GERAL
// =====================================================

void ResumoSolicitacaoBusca::atualizarStatusGeral()
{
    labelStatusGeral->setText(
        ocorrencia.getStatus()
        );
}


// =====================================================
// FORMATAR MOEDA
// =====================================================

QString ResumoSolicitacaoBusca::formatarMoeda(
    qint64 centavos
    ) const
{
    QLocale local(
        QLocale::Portuguese,
        QLocale::Brazil
        );

    return local.toCurrencyString(
        static_cast<double>(centavos) / 100.0,
        "R$"
        );
}