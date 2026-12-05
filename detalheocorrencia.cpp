#include "detalheocorrencia.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QTableWidget>
#include <QListWidget>
#include <QListWidgetItem>
#include <QHeaderView>
#include <QPushButton>
#include <QMessageBox>
#include <QAbstractItemView>
#include <QComboBox>
#include <QTableWidgetItem>
#include <QLocale>
#include <QtMath>
#include <QStringList>


DetalheOcorrencia::DetalheOcorrencia(
    Ocorrencia& ocorrencia,
    const QStringList& filiaisDisponiveis,
    QWidget *parent
    )
    : QDialog(parent),
    ocorrencia(ocorrencia),
    filiaisDisponiveis(filiaisDisponiveis)
{
    setWindowTitle("Detalhes da ocorrência");
    setMinimumSize(720, 520);
    resize(900, 700);

    montarInterface();

    if (ocorrencia.getTipo() == TipoOcorrencia::Avaria)
    {
        atualizarTabelaAvariados();
        atualizarTotalAvaria();
    }
    else if (ocorrencia.getTipo() == TipoOcorrencia::Extravio)
    {
        campoObservacaoSolicitacao->setText(
            ocorrencia.getObservacaoSolicitacaoBusca()
            );

        atualizarTabelaExtraviados();
        atualizarResumoExtravio();
        atualizarListaFiliaisPassagem();
        atualizarTabelaBuscas();
        atualizarStatusGeral();
    }
}


// =====================================================
// INTERFACE GERAL
// =====================================================

void DetalheOcorrencia::montarInterface()
{
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(this);

    QLabel* titulo = new QLabel(
        "Detalhes da ocorrência #" +
            QString::number(ocorrencia.getId()),
        this
        );

    titulo->setStyleSheet(
        "font-size: 20px;"
        "font-weight: bold;"
        );

    layoutPrincipal->addWidget(titulo);

    // Informações gerais

    QGroupBox* grupoDados = new QGroupBox(
        "Informações da ocorrência",
        this
        );

    QFormLayout* layoutDados = new QFormLayout(grupoDados);

    QLabel* labelNF = new QLabel(ocorrencia.getNumeroNF());
    QLabel* labelTipo = new QLabel(ocorrencia.getTipoDescricao());
    QLabel* labelOrigem = new QLabel(ocorrencia.getOrigem());
    QLabel* labelDestino = new QLabel(ocorrencia.getDestino());

    QLabel* labelData = new QLabel(
        ocorrencia.getData().toString("dd/MM/yyyy")
        );

    labelStatusGeral = new QLabel(ocorrencia.getStatus());

    layoutDados->addRow("Nota fiscal:", labelNF);
    layoutDados->addRow("Tipo:", labelTipo);
    layoutDados->addRow("Origem:", labelOrigem);
    layoutDados->addRow("Destino:", labelDestino);
    layoutDados->addRow("Data:", labelData);
    layoutDados->addRow("Status:", labelStatusGeral);

    layoutPrincipal->addWidget(grupoDados);

    // ORIENTAÇÃO DA ORIGEM

    QGroupBox* grupoOrientacao = new QGroupBox(
        "Orientação da origem",
        this
        );

    QFormLayout* formularioOrientacao =
        new QFormLayout(grupoOrientacao);

    QComboBox* comboOrientacaoOrigem = new QComboBox(this);

    comboOrientacaoOrigem->addItem(
        "Não informada",
        static_cast<int>(OrientacaoOrigem::NaoInformada)
        );

    comboOrientacaoOrigem->addItem(
        "Entrega parcial autorizada",
        static_cast<int>(OrientacaoOrigem::EntregaParcialAutorizada)
        );

    // Esta opção é exclusiva para ocorrências de avaria.
    if (ocorrencia.getTipo() == TipoOcorrencia::Avaria)
    {
        comboOrientacaoOrigem->addItem(
            "Entrega para análise do cliente",
            static_cast<int>(
                OrientacaoOrigem::EntregaParaAnaliseDoCliente
                )
            );
    }

    comboOrientacaoOrigem->addItem(
        "Devolução",
        static_cast<int>(OrientacaoOrigem::Devolucao)
        );

    formularioOrientacao->addRow(
        "Orientação registrada:",
        comboOrientacaoOrigem
        );

    // Recupera a orientação já registrada na ocorrência.

    int indiceAtual = comboOrientacaoOrigem->findData(
        static_cast<int>(ocorrencia.getOrientacaoOrigem())
        );

    comboOrientacaoOrigem->setCurrentIndex(indiceAtual);

    layoutPrincipal->addWidget(grupoOrientacao);

    // Salva automaticamente quando a orientação mudar.

    connect(
        comboOrientacaoOrigem,
        qOverload<int>(&QComboBox::currentIndexChanged),
        this,
        [this, comboOrientacaoOrigem](int indice)
        {
            if (indice < 0)
                return;

            OrientacaoOrigem orientacao =
                static_cast<OrientacaoOrigem>(
                    comboOrientacaoOrigem->currentData().toInt()
                    );

            ocorrencia.setOrientacaoOrigem(orientacao);

            atualizarStatusGeral();
        }
        );
    // Monta a área específica do tipo de ocorrência.

    if (ocorrencia.getTipo() == TipoOcorrencia::Avaria)
    {
        montarAreaAvaria(layoutPrincipal);
    }
    else if (ocorrencia.getTipo() == TipoOcorrencia::Extravio)
    {
        montarAreaExtravio(layoutPrincipal);
    }
    // BOTÕES DE CONFIRMAÇÃO E CANCELAMENTO
    QHBoxLayout* layoutBotoes = new QHBoxLayout();

    QPushButton* botaoSalvar = new QPushButton("Salvar e fechar", this);
    QPushButton* botaoCancelar = new QPushButton("Cancelar", this);

    layoutBotoes->addStretch();
    layoutBotoes->addWidget(botaoCancelar);
    layoutBotoes->addWidget(botaoSalvar);

    layoutPrincipal->addLayout(layoutBotoes);

    // Confirma as alterações
    connect(
        botaoSalvar,
        &QPushButton::clicked,
        this,
        &QDialog::accept
        );

    // Descarta as alterações
    connect(
        botaoCancelar,
        &QPushButton::clicked,
        this,
        &QDialog::reject
        );
}

// =====================================================
// ÁREA DE AVARIA
// =====================================================

void DetalheOcorrencia::montarAreaAvaria(
    QVBoxLayout* layoutPrincipal
    )
{

    // RESULTADO DA TRATATIVA

    QGroupBox* grupoResultado = new QGroupBox(
        "Resultado da tratativa",
        this
        );

    QFormLayout* formularioResultado =
        new QFormLayout(grupoResultado);

    comboResultadoAvaria = new QComboBox(this);

    comboResultadoAvaria->addItem(
        "Não informada",
        static_cast<int>(ResultadoAvaria::NaoInformada)
        );

    comboResultadoAvaria->addItem(
        "Em tratativa",
        static_cast<int>(ResultadoAvaria::EmTratativa)
        );

    comboResultadoAvaria->addItem(
        "Entregue com ressalva",
        static_cast<int>(ResultadoAvaria::EntregueComRessalva)
        );

    comboResultadoAvaria->addItem(
        "Entregue sem ressalva",
        static_cast<int>(ResultadoAvaria::EntregueSemRessalva)
        );

    // Recupera o resultado já registrado.

    int indiceResultado = comboResultadoAvaria->findData(
        static_cast<int>(ocorrencia.getResultadoAvaria())
        );

    comboResultadoAvaria->setCurrentIndex(indiceResultado);

    formularioResultado->addRow(
        "Resultado:",
        comboResultadoAvaria
        );

    layoutPrincipal->addWidget(grupoResultado);

    // Atualiza o resultado da ocorrência quando alterado.

    connect(
        comboResultadoAvaria,
        qOverload<int>(&QComboBox::currentIndexChanged),
        this,
        [this](int indice)
        {
            if (indice < 0)
                return;

            ResultadoAvaria resultado =
                static_cast<ResultadoAvaria>(
                    comboResultadoAvaria->currentData().toInt()
                    );

            ocorrencia.setResultadoAvaria(resultado);

            atualizarStatusGeral();
        }
        );


    QGroupBox* grupoItens = new QGroupBox(
        "Mercadorias avariadas",
        this
        );

    QVBoxLayout* layoutItens = new QVBoxLayout(grupoItens);

    QFormLayout* formulario = new QFormLayout();

    campoDescricaoAvaria = new QLineEdit(this);

    campoDescricaoAvaria->setPlaceholderText(
        "Descrição da mercadoria"
        );

    campoQuantidadeAvariada = new QSpinBox(this);
    campoQuantidadeAvariada->setRange(1, 1000000);
    campoQuantidadeAvariada->setValue(1);

    campoValorUnitario = new QDoubleSpinBox(this);
    campoValorUnitario->setRange(0.01, 999999999.99);
    campoValorUnitario->setDecimals(2);
    campoValorUnitario->setPrefix("R$ ");
    campoValorUnitario->setValue(0.01);

    formulario->addRow("Descrição:", campoDescricaoAvaria);
    formulario->addRow("Quantidade avariada:", campoQuantidadeAvariada);
    formulario->addRow("Valor unitário:", campoValorUnitario);

    layoutItens->addLayout(formulario);

    QHBoxLayout* layoutBotoes = new QHBoxLayout();

    QPushButton* botaoAdicionar = new QPushButton(
        "Adicionar item",
        this
        );

    QPushButton* botaoRemover = new QPushButton(
        "Remover selecionado",
        this
        );

    layoutBotoes->addWidget(botaoAdicionar);
    layoutBotoes->addWidget(botaoRemover);

    layoutItens->addLayout(layoutBotoes);

    tabelaItensAvariados = new QTableWidget(this);

    tabelaItensAvariados->setColumnCount(4);

    tabelaItensAvariados->setHorizontalHeaderLabels({
        "Descrição",
        "Quantidade",
        "Valor unitário",
        "Subtotal"
    });

    tabelaItensAvariados->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    tabelaItensAvariados->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    tabelaItensAvariados->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    tabelaItensAvariados->verticalHeader()->setVisible(false);

    tabelaItensAvariados->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::Stretch
        );

    for (int coluna = 1; coluna < 4; ++coluna)
    {
        tabelaItensAvariados->horizontalHeader()->setSectionResizeMode(
            coluna, QHeaderView::ResizeToContents
            );
    }

    layoutItens->addWidget(tabelaItensAvariados);

    labelTotalAvaria = new QLabel(this);

    labelTotalAvaria->setStyleSheet(
        "font-size: 16px;"
        "font-weight: bold;"
        );

    layoutItens->addWidget(labelTotalAvaria);

    layoutPrincipal->addWidget(grupoItens);

    connect(
        botaoAdicionar,
        &QPushButton::clicked,
        this,
        &DetalheOcorrencia::adicionarItemAvariado
        );

    connect(
        botaoRemover,
        &QPushButton::clicked,
        this,
        &DetalheOcorrencia::removerItemAvariado
        );
}


// =====================================================
// ADICIONAR ITEM AVARIADO
// =====================================================

void DetalheOcorrencia::adicionarItemAvariado()
{
    QString descricao = campoDescricaoAvaria->text().trimmed();

    if (descricao.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Campo obrigatório",
            "Informe a descrição da mercadoria."
            );

        campoDescricaoAvaria->setFocus();
        return;
    }

    ItemAvariado item;

    item.setDescricao(descricao);

    item.setQuantidadeAvariada(
        campoQuantidadeAvariada->value()
        );

    item.setValorUnitarioCentavos(
        qRound64(campoValorUnitario->value() * 100.0)
        );

    ocorrencia.adicionarItemAvariado(item);

    campoDescricaoAvaria->clear();
    campoQuantidadeAvariada->setValue(1);
    campoValorUnitario->setValue(0.01);

    atualizarTabelaAvariados();
    atualizarTotalAvaria();
}


// REMOVER ITEM AVARIADO

void DetalheOcorrencia::removerItemAvariado()
{
    int linha = tabelaItensAvariados->currentRow();

    if (linha < 0)
    {
        QMessageBox::information(
            this,
            "Seleção necessária",
            "Selecione um item para removê-lo."
            );

        return;
    }

    if (ocorrencia.removerItemAvariado(linha))
    {
        atualizarTabelaAvariados();
        atualizarTotalAvaria();
    }
}


// ATUALIZAR TABELA DE AVARIA

void DetalheOcorrencia::atualizarTabelaAvariados()
{
    const QList<ItemAvariado>& itens =
        ocorrencia.getItensAvariados();

    tabelaItensAvariados->setRowCount(
        static_cast<int>(itens.size())
        );

    for (qsizetype i = 0; i < itens.size(); ++i)
    {
        const ItemAvariado& item = itens.at(i);

        int linha = static_cast<int>(i);

        tabelaItensAvariados->setItem(
            linha,
            0,
            new QTableWidgetItem(item.getDescricao())
            );

        tabelaItensAvariados->setItem(
            linha,
            1,
            new QTableWidgetItem(
                QString::number(item.getQuantidadeAvariada())
                )
            );

        tabelaItensAvariados->setItem(
            linha,
            2,
            new QTableWidgetItem(
                formatarMoeda(item.getValorUnitarioCentavos())
                )
            );

        tabelaItensAvariados->setItem(
            linha,
            3,
            new QTableWidgetItem(
                formatarMoeda(item.getSubtotalCentavos())
                )
            );
    }
}


// ATUALIZAR TOTAL AVARIA

void DetalheOcorrencia::atualizarTotalAvaria()
{
    labelTotalAvaria->setText(
        "Total estimado da avaria: " +
        formatarMoeda(
            ocorrencia.getValorTotalAvariadoCentavos()
            )
        );
}


// =====================================================
// ÁREA DE EXTRAVIO
// =====================================================

void DetalheOcorrencia::montarAreaExtravio(
    QVBoxLayout* layoutPrincipal
    )
{
    QVBoxLayout* layoutExtravio = new QVBoxLayout();

    // GRUPO DE MERCADORIAS

    QGroupBox* grupoMercadorias = new QGroupBox(
        "Mercadorias extraviadas",
        this
        );

    QVBoxLayout* layoutMercadorias = new QVBoxLayout(grupoMercadorias);

    QFormLayout* formularioMercadorias = new QFormLayout();

    campoDescricaoExtravio = new QLineEdit(this);

    campoDescricaoExtravio->setPlaceholderText(
        "Descrição da mercadoria"
        );

    campoQuantidadeVolumes = new QSpinBox(this);
    campoQuantidadeVolumes->setRange(1, 1000000);
    campoQuantidadeVolumes->setValue(1);

    campoValorDeclarado = new QDoubleSpinBox(this);
    campoValorDeclarado->setRange(0.01, 999999999.99);
    campoValorDeclarado->setDecimals(2);
    campoValorDeclarado->setPrefix("R$ ");

    formularioMercadorias->addRow(
        "Descrição:",
        campoDescricaoExtravio
        );

    formularioMercadorias->addRow(
        "Quantidade de volumes:",
        campoQuantidadeVolumes
        );

    formularioMercadorias->addRow(
        "Valor declarado total:",
        campoValorDeclarado
        );

    layoutMercadorias->addLayout(formularioMercadorias);

    QPushButton* botaoAdicionarItem = new QPushButton(
        "Adicionar mercadoria",
        this
        );

    QPushButton* botaoRemoverItem = new QPushButton(
        "Remover selecionada",
        this
        );

    QHBoxLayout* botoesMercadorias = new QHBoxLayout();

    botoesMercadorias->addWidget(botaoAdicionarItem);
    botoesMercadorias->addWidget(botaoRemoverItem);

    layoutMercadorias->addLayout(botoesMercadorias);

    tabelaItensExtraviados = new QTableWidget(this);

    tabelaItensExtraviados->setColumnCount(3);

    tabelaItensExtraviados->setHorizontalHeaderLabels({
        "Descrição",
        "Volumes",
        "Valor declarado"
    });

    tabelaItensExtraviados->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    tabelaItensExtraviados->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    tabelaItensExtraviados->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    tabelaItensExtraviados->verticalHeader()->setVisible(false);

    tabelaItensExtraviados->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::Stretch
        );

    tabelaItensExtraviados->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::ResizeToContents
        );

    tabelaItensExtraviados->horizontalHeader()->setSectionResizeMode(
        2, QHeaderView::ResizeToContents
        );

    layoutMercadorias->addWidget(tabelaItensExtraviados);

    labelResumoExtravio = new QLabel(this);

    labelResumoExtravio->setStyleSheet(
        "font-weight: bold;"
        "font-size: 15px;"
        );

    layoutMercadorias->addWidget(labelResumoExtravio);

    layoutExtravio->addWidget(grupoMercadorias);

    connect(
        botaoAdicionarItem,
        &QPushButton::clicked,
        this,
        &DetalheOcorrencia::adicionarItemExtraviado
        );

    connect(
        botaoRemoverItem,
        &QPushButton::clicked,
        this,
        &DetalheOcorrencia::removerItemExtraviado
        );

    // GRUPO DE OBSERVAÇÕES DA SOLICITAÇÃO

    QGroupBox* grupoObservacao = new QGroupBox(
        "Orientações para as filiais (opcional)",
        this
        );

    QVBoxLayout* layoutObservacao = new QVBoxLayout(grupoObservacao);

    campoObservacaoSolicitacao = new QLineEdit(this);

    campoObservacaoSolicitacao->setPlaceholderText(
        "Informações adicionais para auxiliar na localização"
        );

    layoutObservacao->addWidget(campoObservacaoSolicitacao);

    layoutExtravio->addWidget(grupoObservacao);

    // GRUPO DE SELEÇÃO DE FILIAIS

    QGroupBox* grupoFiliais = new QGroupBox(
        "Filiais de passagem",
        this
        );

    QVBoxLayout* layoutFiliais = new QVBoxLayout(grupoFiliais);

    QLabel* instrucao = new QLabel(
        "Marque as filiais para as quais deseja solicitar buscas.",
        this
        );

    instrucao->setWordWrap(true);

    layoutFiliais->addWidget(instrucao);

    listaFiliaisPassagem = new QListWidget(this);

    listaFiliaisPassagem->setMinimumHeight(100);

    layoutFiliais->addWidget(listaFiliaisPassagem);

    QPushButton* botaoRegistrarSolicitacoes =
        new QPushButton(
            "Registrar solicitações de busca",
            this
            );

    layoutFiliais->addWidget(botaoRegistrarSolicitacoes);

    layoutExtravio->addWidget(grupoFiliais);

    connect(
        botaoRegistrarSolicitacoes,
        &QPushButton::clicked,
        this,
        &DetalheOcorrencia::registrarSolicitacoes
        );

    // GRUPO DE RESPOSTAS


    // GRUPO DE SOLICITAÇÕES REGISTRADAS

    QGroupBox* grupoBuscas = new QGroupBox(
        "Solicitações registradas",
        this
        );

    QVBoxLayout* layoutBuscas = new QVBoxLayout(grupoBuscas);

    tabelaBuscas = new QTableWidget(this);

    tabelaBuscas->setColumnCount(2);

    tabelaBuscas->setHorizontalHeaderLabels({
        "Filial",
        "Status"
    });

    tabelaBuscas->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    tabelaBuscas->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    tabelaBuscas->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    tabelaBuscas->verticalHeader()->setVisible(false);

    tabelaBuscas->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents
        );

    tabelaBuscas->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::Stretch
        );

    layoutBuscas->addWidget(tabelaBuscas);

    QPushButton* botaoRemoverBusca = new QPushButton(
        "Remover solicitação",
        this
        );

    layoutBuscas->addWidget(botaoRemoverBusca);

    layoutExtravio->addWidget(grupoBuscas);

    layoutPrincipal->addLayout(layoutExtravio);

    connect(
        botaoRemoverBusca,
        &QPushButton::clicked,
        this,
        &DetalheOcorrencia::removerBuscaSelecionada
        );
}


// =====================================================
// ITENS EXTRAVIADOS
// =====================================================

void DetalheOcorrencia::adicionarItemExtraviado()
{
    QString descricao = campoDescricaoExtravio->text().trimmed();

    if (descricao.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Campo obrigatório",
            "Informe a descrição da mercadoria."
            );

        campoDescricaoExtravio->setFocus();
        return;
    }

    ItemExtraviado item;

    item.setDescricao(descricao);

    item.setQuantidadeVolumes(
        campoQuantidadeVolumes->value()
        );

    item.setValorDeclaradoCentavos(
        qRound64(campoValorDeclarado->value() * 100.0)
        );

    ocorrencia.adicionarItemExtraviado(item);

    campoDescricaoExtravio->clear();
    campoQuantidadeVolumes->setValue(1);
    campoValorDeclarado->setValue(0.01);

    atualizarTabelaExtraviados();
    atualizarResumoExtravio();
}


void DetalheOcorrencia::removerItemExtraviado()
{
    int linha = tabelaItensExtraviados->currentRow();

    if (linha < 0)
    {
        QMessageBox::information(
            this,
            "Seleção necessária",
            "Selecione uma mercadoria para remover."
            );

        return;
    }

    if (ocorrencia.removerItemExtraviado(linha))
    {
        atualizarTabelaExtraviados();
        atualizarResumoExtravio();
    }
}


void DetalheOcorrencia::atualizarTabelaExtraviados()
{
    const QList<ItemExtraviado>& itens =
        ocorrencia.getItensExtraviados();

    tabelaItensExtraviados->setRowCount(
        static_cast<int>(itens.size())
        );

    for (qsizetype i = 0; i < itens.size(); ++i)
    {
        const ItemExtraviado& item = itens.at(i);

        int linha = static_cast<int>(i);

        tabelaItensExtraviados->setItem(
            linha,
            0,
            new QTableWidgetItem(item.getDescricao())
            );

        tabelaItensExtraviados->setItem(
            linha,
            1,
            new QTableWidgetItem(
                QString::number(item.getQuantidadeVolumes())
                )
            );

        tabelaItensExtraviados->setItem(
            linha,
            2,
            new QTableWidgetItem(
                formatarMoeda(item.getValorDeclaradoCentavos())
                )
            );
    }
}


void DetalheOcorrencia::atualizarResumoExtravio()
{
    int volumes =
        ocorrencia.getQuantidadeTotalVolumesExtraviados();

    qint64 valor =
        ocorrencia.getValorTotalDeclaradoExtraviadoCentavos();

    labelResumoExtravio->setText(
        "Total de volumes: " +
        QString::number(volumes) +
        " | Valor declarado: " +
        formatarMoeda(valor)
        );
}


// =====================================================
// FILIAIS DE PASSAGEM E SOLICITAÇÕES
// =====================================================

void DetalheOcorrencia::atualizarListaFiliaisPassagem()
{
    listaFiliaisPassagem->clear();

    for (const QString& filial : filiaisDisponiveis) {
        bool jaSolicitada = false;

        for (const BuscaFilial& busca : ocorrencia.getBuscasFiliais()) {
            if (busca.getFilial().compare(
                    filial,
                    Qt::CaseInsensitive
                    ) == 0) {
                jaSolicitada = true;
                break;
            }
        }


        QListWidgetItem* item = new QListWidgetItem(filial);

        item->setData(Qt::UserRole, filial);

        item->setFlags(
            item->flags() | Qt::ItemIsUserCheckable
            );

        if (jaSolicitada)
        {
            item->setText(
                filial + " (solicitação registrada)"
                );

            item->setFlags(
                item->flags() & ~Qt::ItemIsEnabled
                );

            item->setCheckState(Qt::Unchecked);
        }
        else
        {
            item->setCheckState(Qt::Unchecked);
        }

        listaFiliaisPassagem->addItem(item);
    }
}


// REGISTRAR SOLICITAÇÕES

void DetalheOcorrencia::registrarSolicitacoes()
{
    if (ocorrencia.getItensExtraviados().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Mercadoria não informada",
            "Cadastre pelo menos uma mercadoria antes de solicitar buscas."
            );

        return;
    }

    int quantidadeSelecionada = 0;

    for (int i = 0; i < listaFiliaisPassagem->count(); ++i)
    {
        if (listaFiliaisPassagem->item(i)->checkState() == Qt::Checked)
        {
            ++quantidadeSelecionada;
        }
    }

    if (quantidadeSelecionada == 0)
    {
        QMessageBox::information(
            this,
            "Nenhuma filial selecionada",
            "Selecione pelo menos uma filial para solicitar a busca."
            );

        return;
    }

    int quantidadeRegistrada = 0;

    for (int i = 0; i < listaFiliaisPassagem->count(); ++i)
    {
        QListWidgetItem* item = listaFiliaisPassagem->item(i);

        if (item->checkState() != Qt::Checked)
        {
            continue;
        }

        QString filial = item->data(Qt::UserRole).toString();

        BuscaFilial busca(filial);

        if (ocorrencia.adicionarBuscaFilial(busca))
        {
            ++quantidadeRegistrada;
        }
    }

    if (quantidadeRegistrada == 0)
    {
        QMessageBox::warning(
            this,
            "Solicitações não registradas",
            "Não foi possível registrar novas solicitações."
            );

        return;
    }

    // A observação é opcional e compartilhada entre as filiais.

    ocorrencia.setObservacaoSolicitacaoBusca(
        campoObservacaoSolicitacao->text().trimmed()
        );

    atualizarListaFiliaisPassagem();
    atualizarTabelaBuscas();
    atualizarStatusGeral();

    QMessageBox::information(
        this,
        "Solicitações registradas",
        QString::number(quantidadeRegistrada) +
            " solicitação(ões) registrada(s)."
        );
}


// TABELA DE BUSCAS


void DetalheOcorrencia::atualizarTabelaBuscas()
{
    const QList<BuscaFilial>& buscas =
        ocorrencia.getBuscasFiliais();

    tabelaBuscas->setRowCount(
        static_cast<int>(buscas.size())
        );

    for (qsizetype i = 0; i < buscas.size(); ++i)
    {
        const BuscaFilial& busca = buscas.at(i);

        int linha = static_cast<int>(i);

        tabelaBuscas->setItem(
            linha,
            0,
            new QTableWidgetItem(busca.getFilial())
            );

        tabelaBuscas->setItem(
            linha,
            1,
            new QTableWidgetItem(busca.getStatusDescricao())
            );
    }
}



// REGISTRAR RESPOSTA




// REMOVER SOLICITAÇÃO

void DetalheOcorrencia::removerBuscaSelecionada()
{
    int linha = tabelaBuscas->currentRow();

    if (linha < 0)
    {
        QMessageBox::information(
            this,
            "Seleção necessária",
            "Selecione uma solicitação."
            );

        return;
    }

    QMessageBox::StandardButton resposta =
        QMessageBox::question(
            this,
            "Confirmar remoção",
            "Deseja remover esta solicitação de busca?",
            QMessageBox::Yes | QMessageBox::No
            );

    if (resposta != QMessageBox::Yes)
    {
        return;
    }

    if (ocorrencia.removerBuscaFilial(linha))
    {
        atualizarListaFiliaisPassagem();
        atualizarTabelaBuscas();
        atualizarStatusGeral();
    }
}


// ATUALIZAR STATUS

void DetalheOcorrencia::atualizarStatusGeral()
{
    labelStatusGeral->setText(
        ocorrencia.getStatus()
        );
}


// =====================================================
// FORMATAÇÃO MONETÁRIA
// =====================================================

QString DetalheOcorrencia::formatarMoeda(qint64 centavos) const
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