#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "novasolicitacao.h"
#include "detalheocorrencia.h"
#include "bancodedados.h"
#include "resumosolicitacaobusca.h"

#include <QPushButton>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QResizeEvent>
#include <QTimer>
#include <QAbstractItemView>
#include <QTableWidget>
#include <QMessageBox>
#include <QDialog>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include <QStackedWidget>
#include <QVariant>
#include <QSizePolicy>
#include <QDateEdit>
#include <QDate>
#include <QMap>
#include <QPair>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QStringConverter>
#include <QStringList>
#include <QCalendarWidget>
#include <QPalette>
#include <QColor>
#include <QListWidget>
#include <QListWidgetItem>
#include <QInputDialog>


MainWindow::MainWindow(
    const QList<Ocorrencia>& ocorrenciasCarregadas,
    BancoDeDados& bancoDados,
    QWidget *parent
    )
    : QMainWindow(parent),
    ui(new Ui::MainWindow),
    bancoDados(&bancoDados),
    ocorrencias(ocorrenciasCarregadas)
{
    ui->setupUi(this);

    // =====================================================
    // CONFIGURAÇÃO INICIAL
    // =====================================================

    configurarTabela(ui->tabelaOcorrencias);

    ui->lblSolicitacoesRecentes->setText(
        "Ocorrências Registradas"
        );

    // Criar as páginas antes de carregar os registros.

    configurarPaginas();

    // =====================================================
    // CLIQUES NAS TABELAS
    // =====================================================

    connect(
        ui->tabelaOcorrencias,
        &QTableWidget::cellClicked,
        this,
        [this](int linha, int coluna)
        {
            tratarCliqueCelulaTabela(
                ui->tabelaOcorrencias,
                linha,
                coluna
                );
        }
        );

    connect(
        tabelaMinhasSolicitacoes,
        &QTableWidget::cellClicked,
        this,
        [this](int linha, int coluna)
        {
            tratarCliqueCelulaTabela(
                tabelaMinhasSolicitacoes,
                linha,
                coluna
                );
        }
        );

    // =====================================================
    // CARREGAR OCORRÊNCIAS NAS DUAS TABELAS
    // =====================================================

    for (const Ocorrencia& ocorrencia : this->ocorrencias)
    {
        adicionarOcorrenciaNaTabela(ocorrencia);
    }

    // =====================================================
    // NOVA SOLICITAÇÃO
    // =====================================================

    connect(
        ui->ButtonNovaSolicitacao,
        &QPushButton::clicked,
        this,
        &MainWindow::abrirNovaSolicitacao
        );

    // =====================================================
    // NAVEGAÇÃO
    // =====================================================

    connect(
        ui->btnInicio,
        &QPushButton::clicked,
        this,
        &MainWindow::navegarParaInicio
        );

    connect(
        ui->btnMinhasSolicitacoes,
        &QPushButton::clicked,
        this,
        [this]()
        {
            navegarParaMinhasSolicitacoes(false);
        }
        );

    connect(
        ui->ButtonSoliciAbertas,
        &QPushButton::clicked,
        this,
        [this]()
        {
            navegarParaMinhasSolicitacoes(true);
        }
        );

    connect(
        ui->btnRelatorios,
        &QPushButton::clicked,
        this,
        &MainWindow::navegarParaRelatorios
        );

    // =====================================================
    // CONFIGURAÇÕES
    // =====================================================

    connect(
        ui->btnConfiguracoes,
        &QPushButton::clicked,
        this,
        &MainWindow::navegarParaConfiguracoes
        );

    // =====================================================
    // SOBRE
    // =====================================================

    connect(
        ui->btnSobre,
        &QPushButton::clicked,
        this,
        [this]()
        {
            QMessageBox::about(
                this,
                "Sobre o sistema",
                "Gestão de Ocorrências\n"
                "Versão 1.0.0\n\n"
                "Sistema de gerenciamento de ocorrências "
                "de transporte e logística."
                );
        }
        );

    // =====================================================
    // ATUALIZAR INDICADORES
    // =====================================================

    atualizarIndicadores();

    // Ajustar as colunas depois que a janela for exibida.
    // A lambda evita ambiguidade caso a função seja sobrecarregada.

    QTimer::singleShot(
        0,
        this,
        [this]()
        {
            ajustarColunasTabela();
        }
        );

    navegarParaInicio();
}


MainWindow::~MainWindow()
{
    delete ui;
}


// =====================================================
// CONFIGURAR PÁGINAS
// =====================================================

void MainWindow::configurarPaginas()
{
    // Retirar os componentes atuais da área de conteúdo.
    // Eles serão colocados dentro da página do Dashboard.

    ui->verticalLayoutConteudo->removeWidget(ui->frameAcoes);
    ui->verticalLayoutConteudo->removeWidget(ui->frameIndicadores);
    ui->verticalLayoutConteudo->removeWidget(ui->frameTabela);

    // =====================================================
    // PÁGINA DASHBOARD
    // =====================================================

    QWidget* paginaDashboard = new QWidget();

    QVBoxLayout* layoutDashboard =
        new QVBoxLayout(paginaDashboard);

    layoutDashboard->setContentsMargins(0, 0, 0, 0);
    layoutDashboard->setSpacing(16);

    layoutDashboard->addWidget(ui->frameAcoes);
    layoutDashboard->addWidget(ui->frameIndicadores);
    layoutDashboard->addWidget(ui->frameTabela);

    // =====================================================
    // STACKED WIDGET
    // =====================================================

    stackedPaginas = new QStackedWidget(ui->frameConteudo);

    stackedPaginas->addWidget(paginaDashboard);

    // =====================================================
    // PÁGINA MINHAS SOLICITAÇÕES
    // =====================================================

    QWidget* paginaMinhasSolicitacoes =
        criarPaginaMinhasSolicitacoes();

    stackedPaginas->addWidget(paginaMinhasSolicitacoes);

    // =====================================================
    // PÁGINA RELATÓRIOS
    // =====================================================

    QWidget* paginaRelatorios =
        criarPaginaRelatorios();

    stackedPaginas->addWidget(paginaRelatorios);

    // =====================================================
    // PÁGINA CONFIGURAÇÕES
    // =====================================================

    QWidget* paginaConfiguracoes =
        criarPaginaConfiguracoes();

    stackedPaginas->addWidget(paginaConfiguracoes);

    // Adicionar o StackedWidget à área de conteúdo.
    // Sem esta linha, as páginas não aparecem na interface.

    ui->verticalLayoutConteudo->addWidget(stackedPaginas, 1);
}


// =====================================================
// CONFIGURAR TABELA
// =====================================================

void MainWindow::configurarTabela(QTableWidget* tabela)
{
    tabela->verticalHeader()->setVisible(false);

    tabela->setColumnCount(8);

    tabela->setHorizontalHeaderLabels({
        "Número",
        "Nota Fiscal",
        "Tipo de Ocorrência",
        "Filial Origem",
        "Filial Destino",
        "Data",
        "Status",
        "Ações"
    });

    tabela->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    tabela->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    tabela->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    tabela->setAlternatingRowColors(true);
    tabela->setShowGrid(false);
    tabela->setWordWrap(false);

    tabela->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Interactive
        );

    tabela->horizontalHeader()->setSectionsMovable(false);
    tabela->horizontalHeader()->setStretchLastSection(false);
    tabela->horizontalHeader()->setMinimumSectionSize(70);

    tabela->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAsNeeded
        );

    tabela->setHorizontalScrollMode(
        QAbstractItemView::ScrollPerPixel
        );
}


// =====================================================
// CRIAR PÁGINA MINHAS SOLICITAÇÕES
// =====================================================

QWidget* MainWindow::criarPaginaMinhasSolicitacoes()
{
    QWidget* pagina = new QWidget();

    pagina->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
        );

    QVBoxLayout* layoutPrincipal = new QVBoxLayout(pagina);

    layoutPrincipal->setContentsMargins(0, 0, 0, 0);
    layoutPrincipal->setSpacing(16);

    // =====================================================
    // ÁREA DE FILTROS
    // =====================================================

    QFrame* frameFiltros = new QFrame(pagina);

    frameFiltros->setMinimumHeight(76);
    frameFiltros->setMaximumHeight(90);

    frameFiltros->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Fixed
        );

    frameFiltros->setStyleSheet(
        "QFrame {"
        " background-color: white;"
        " border: 1px solid #E2E7EE;"
        " border-radius: 10px;"
        "}"
        );

    QHBoxLayout* layoutFiltros = new QHBoxLayout(frameFiltros);

    layoutFiltros->setContentsMargins(16, 12, 16, 12);
    layoutFiltros->setSpacing(12);

    // PESQUISA

    campoBuscaSolicitacoes = new QLineEdit(frameFiltros);

    campoBuscaSolicitacoes->setPlaceholderText(
        "Pesquisar por NF, filial, tipo ou status..."
        );

    campoBuscaSolicitacoes->setMinimumHeight(36);

    campoBuscaSolicitacoes->setStyleSheet(
        "QLineEdit {"
        " background-color: #FFFFFF;"
        " color: #354256;"
        " border: 1px solid #D5DDE7;"
        " border-radius: 6px;"
        " padding: 6px 10px;"
        " selection-background-color: #DCEBFA;"
        " selection-color: #253247;"
        "}"
        "QLineEdit::placeholder {"
        " color: #9AA6B5;"
        "}"
        "QLineEdit:focus {"
        " border: 1px solid #2878D0;"
        "}"
        );

    // FILTRO POR TIPO

    filtroTipoSolicitacoes = new QComboBox(frameFiltros);

    filtroTipoSolicitacoes->addItem(
        "Todos os tipos",
        "todos"
        );

    filtroTipoSolicitacoes->addItem(
        "Avaria",
        "avaria"
        );

    filtroTipoSolicitacoes->addItem(
        "Extravio",
        "extravio"
        );

    filtroTipoSolicitacoes->setMinimumHeight(36);

    // FILTRO POR SITUAÇÃO

    filtroSituacaoSolicitacoes = new QComboBox(frameFiltros);

    filtroSituacaoSolicitacoes->addItem(
        "Todas as situações",
        "todas"
        );

    filtroSituacaoSolicitacoes->addItem(
        "Abertas",
        "abertas"
        );

    filtroSituacaoSolicitacoes->addItem(
        "Concluídas",
        "concluidas"
        );

    filtroSituacaoSolicitacoes->setMinimumHeight(36);

    layoutFiltros->addWidget(campoBuscaSolicitacoes, 2);
    layoutFiltros->addWidget(filtroTipoSolicitacoes, 1);
    layoutFiltros->addWidget(filtroSituacaoSolicitacoes, 1);

    layoutPrincipal->addWidget(frameFiltros, 0);

    // =====================================================
    // ÁREA DA TABELA
    // =====================================================

    QFrame* frameTabela = new QFrame(pagina);

    frameTabela->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
        );

    frameTabela->setStyleSheet(
        "QFrame {"
        " background-color: white;"
        " border: 1px solid #E2E7EE;"
        " border-radius: 10px;"
        "}"
        );

    QVBoxLayout* layoutTabela = new QVBoxLayout(frameTabela);

    layoutTabela->setContentsMargins(16, 16, 16, 16);
    layoutTabela->setSpacing(12);

    QLabel* tituloTabela = new QLabel(
        "Todas as ocorrências",
        frameTabela
        );

    tituloTabela->setStyleSheet(
        "color: #253247;"
        "font-size: 16px;"
        "font-weight: bold;"
        "border: none;"
        );

    layoutTabela->addWidget(tituloTabela);

    tabelaMinhasSolicitacoes = new QTableWidget(frameTabela);

    tabelaMinhasSolicitacoes->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
        );

    tabelaMinhasSolicitacoes->setMinimumHeight(180);

    tabelaMinhasSolicitacoes->setStyleSheet(
        "QTableWidget {"
        " background-color: white;"
        " alternate-background-color: #F7F9FC;"
        " color: #354256;"
        " border: none;"
        " gridline-color: #E8EDF3;"
        " selection-background-color: #DCEBFA;"
        " selection-color: #253247;"
        " font-size: 11px;"
        "}"
        "QHeaderView::section {"
        " background-color: #F3F6FA;"
        " color: #647287;"
        " border: none;"
        " border-bottom: 1px solid #E2E7EE;"
        " padding: 9px;"
        " font-weight: bold;"
        " font-size: 10px;"
        "}"
        );

    configurarTabela(tabelaMinhasSolicitacoes);

    layoutTabela->addWidget(tabelaMinhasSolicitacoes, 1);

    layoutPrincipal->addWidget(frameTabela, 1);

    // =====================================================
    // CONEXÕES DOS FILTROS
    // =====================================================

    connect(
        campoBuscaSolicitacoes,
        &QLineEdit::textChanged,
        this,
        [this]()
        {
            aplicarFiltrosSolicitacoes();
        }
        );

    connect(
        filtroTipoSolicitacoes,
        qOverload<int>(&QComboBox::currentIndexChanged),
        this,
        [this](int)
        {
            aplicarFiltrosSolicitacoes();
        }
        );

    connect(
        filtroSituacaoSolicitacoes,
        qOverload<int>(&QComboBox::currentIndexChanged),
        this,
        [this](int)
        {
            aplicarFiltrosSolicitacoes();
        }
        );

    return pagina;
}
// =====================================================
// CRIAR PÁGINA RELATÓRIOS
// =====================================================

QWidget* MainWindow::criarPaginaRelatorios()
{
    QWidget* pagina = new QWidget();

    QVBoxLayout* layoutPrincipal = new QVBoxLayout(pagina);

    layoutPrincipal->setContentsMargins(0, 0, 0, 0);
    layoutPrincipal->setSpacing(16);

    // =====================================================
    // FILTROS
    // =====================================================

    QFrame* frameFiltros = new QFrame(pagina);

    frameFiltros->setMinimumHeight(76);

    frameFiltros->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Fixed
        );

    frameFiltros->setStyleSheet(
        "QFrame {"
        " background-color: white;"
        " border: 1px solid #E2E7EE;"
        " border-radius: 10px;"
        "}"
        "QDateEdit, QComboBox {"
        " background-color: #FFFFFF;"
        " color: #354256;"
        " border: 1px solid #D5DDE7;"
        " border-radius: 6px;"
        " padding: 6px 8px;"
        "}"
        "QDateEdit:focus, QComboBox:focus {"
        " border: 1px solid #2878D0;"
        "}"
        );

    QHBoxLayout* layoutFiltros = new QHBoxLayout(frameFiltros);

    layoutFiltros->setContentsMargins(14, 12, 14, 12);
    layoutFiltros->setSpacing(10);

    QLabel* labelInicio = new QLabel("De:", frameFiltros);
    QLabel* labelFim = new QLabel("Até:", frameFiltros);
    QLabel* labelTipo = new QLabel("Tipo:", frameFiltros);

    // CAMPOS DE DATA

    filtroDataInicioRelatorio = new QDateEdit(frameFiltros);
    filtroDataFimRelatorio = new QDateEdit(frameFiltros);

    filtroDataInicioRelatorio->setCalendarPopup(true);
    filtroDataFimRelatorio->setCalendarPopup(true);

    // CONFIGURAR CORES DOS CALENDÁRIOS

    auto configurarCalendario = [](QDateEdit* campo)
    {
        QCalendarWidget* calendario = campo->calendarWidget();

        QPalette paleta = calendario->palette();

        paleta.setColor(QPalette::Window, QColor("#FFFFFF"));
        paleta.setColor(QPalette::Base, QColor("#FFFFFF"));
        paleta.setColor(QPalette::AlternateBase, QColor("#F7F9FC"));

        paleta.setColor(QPalette::Text, QColor("#354256"));
        paleta.setColor(QPalette::WindowText, QColor("#354256"));

        paleta.setColor(QPalette::Highlight, QColor("#2878D0"));
        paleta.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));

        paleta.setColor(
            QPalette::Disabled,
            QPalette::Text,
            QColor("#AAB4C0")
            );

        calendario->setPalette(paleta);

        calendario->setStyleSheet(
            "QCalendarWidget QAbstractItemView {"
            " background-color: #FFFFFF;"
            " color: #354256;"
            " selection-background-color: #2878D0;"
            " selection-color: #FFFFFF;"
            "}"
            "QCalendarWidget QWidget#qt_calendar_navigationbar {"
            " background-color: #2878D0;"
            "}"
            "QCalendarWidget QToolButton {"
            " background-color: #2878D0;"
            " color: #FFFFFF;"
            " border: none;"
            "}"
            );
    };

    configurarCalendario(filtroDataInicioRelatorio);
    configurarCalendario(filtroDataFimRelatorio);

    filtroDataInicioRelatorio->setDisplayFormat("dd/MM/yyyy");
    filtroDataFimRelatorio->setDisplayFormat("dd/MM/yyyy");

    filtroDataInicioRelatorio->setMinimumHeight(36);
    filtroDataFimRelatorio->setMinimumHeight(36);

    filtroDataInicioRelatorio->setMinimumWidth(130);
    filtroDataInicioRelatorio->setMaximumWidth(150);

    filtroDataFimRelatorio->setMinimumWidth(130);
    filtroDataFimRelatorio->setMaximumWidth(150);

    filtroDataInicioRelatorio->setSizePolicy(
        QSizePolicy::Fixed,
        QSizePolicy::Fixed
        );

    filtroDataFimRelatorio->setSizePolicy(
        QSizePolicy::Fixed,
        QSizePolicy::Fixed
        );

    // DETERMINAR O PERÍODO INICIAL

    QDate menorData = QDate::currentDate();
    QDate maiorData = QDate::currentDate();

    bool encontrouData = false;

    for (const Ocorrencia& ocorrencia : ocorrencias)
    {
        QDate data = ocorrencia.getData();

        if (!data.isValid())
            continue;

        if (!encontrouData)
        {
            menorData = data;
            maiorData = data;
            encontrouData = true;
        }
        else
        {
            if (data < menorData)
                menorData = data;

            if (data > maiorData)
                maiorData = data;
        }
    }

    if (maiorData < QDate::currentDate())
        maiorData = QDate::currentDate();

    filtroDataInicioRelatorio->setDate(menorData);
    filtroDataFimRelatorio->setDate(maiorData);

    // FILTRO POR TIPO

    filtroTipoRelatorio = new QComboBox(frameFiltros);

    filtroTipoRelatorio->addItem("Todos os tipos", "todos");
    filtroTipoRelatorio->addItem("Avaria", "avaria");
    filtroTipoRelatorio->addItem("Extravio", "extravio");

    filtroTipoRelatorio->setMinimumHeight(36);
    filtroTipoRelatorio->setMinimumWidth(150);
    filtroTipoRelatorio->setMaximumWidth(170);

    filtroTipoRelatorio->setSizePolicy(
        QSizePolicy::Fixed,
        QSizePolicy::Fixed
        );

    // =====================================================
    // CONFIGURAR CORES DO FILTRO
    // =====================================================

    filtroTipoRelatorio->setStyleSheet(
        "QComboBox {"
        " background-color: #FFFFFF;"
        " color: #354256;"
        " border: 1px solid #D5DDE7;"
        " border-radius: 6px;"
        " padding: 6px 8px;"
        "}"

        "QComboBox QAbstractItemView {"
        " background-color: #FFFFFF;"
        " color: #354256;"
        " selection-background-color: #2878D0;"
        " selection-color: #FFFFFF;"
        " border: 1px solid #D5DDE7;"
        " outline: none;"
        "}"

        "QComboBox QAbstractItemView::item {"
        " background-color: #FFFFFF;"
        " color: #354256;"
        " min-height: 28px;"
        " padding: 5px;"
        "}"

        "QComboBox QAbstractItemView::item:selected {"
        " background-color: #2878D0;"
        " color: #FFFFFF;"
        "}"
        );

    // BOTÃO EXPORTAR

    QPushButton* botaoExportar = new QPushButton(
        "Exportar CSV",
        frameFiltros
        );

    botaoExportar->setMinimumHeight(36);
    botaoExportar->setMinimumWidth(120);

    botaoExportar->setStyleSheet(
        "QPushButton {"
        " background-color: #2878D0;"
        " color: white;"
        " border: none;"
        " border-radius: 6px;"
        " padding: 8px 14px;"
        " font-weight: bold;"
        "}"
        "QPushButton:hover {"
        " background-color: #1F66B5;"
        "}"
        );

    layoutFiltros->addWidget(labelInicio);
    layoutFiltros->addWidget(filtroDataInicioRelatorio);
    layoutFiltros->addWidget(labelFim);
    layoutFiltros->addWidget(filtroDataFimRelatorio);
    layoutFiltros->addWidget(labelTipo);
    layoutFiltros->addWidget(filtroTipoRelatorio);
    layoutFiltros->addStretch();
    layoutFiltros->addWidget(botaoExportar);

    layoutPrincipal->addWidget(frameFiltros);

    // =====================================================
    // INDICADORES
    // =====================================================

    QFrame* frameIndicadores = new QFrame(pagina);

    QHBoxLayout* layoutIndicadores =
        new QHBoxLayout(frameIndicadores);

    layoutIndicadores->setContentsMargins(0, 0, 0, 0);
    layoutIndicadores->setSpacing(10);

    // FUNÇÃO AUXILIAR PARA CRIAR OS CARTÕES

    auto criarCartao = [](
                           const QString& titulo,
                           QLabel*& valor,
                           const QString& cor,
                           QWidget* parent
                           )
    {
        QFrame* cartao = new QFrame(parent);

        cartao->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Preferred
            );

        QVBoxLayout* layout = new QVBoxLayout(cartao);

        layout->setContentsMargins(12, 14, 12, 14);
        layout->setSpacing(8);

        QLabel* labelTitulo = new QLabel(titulo, cartao);

        labelTitulo->setStyleSheet(
            "color: #758196;"
            "font-size: 10px;"
            "font-weight: bold;"
            "border: none;"
            );

        valor = new QLabel("0", cartao);

        valor->setStyleSheet(
            "color: " + cor + ";"
                              "font-size: 25px;"
                              "font-weight: bold;"
                              "border: none;"
            );

        layout->addWidget(labelTitulo);
        layout->addWidget(valor);

        cartao->setStyleSheet(
            "QFrame {"
            " background-color: white;"
            " border: 1px solid #E2E7EE;"
            " border-radius: 10px;"
            "}"
            );

        return cartao;
    };

    // TODOS OS CARTÕES POSSUEM O MESMO PESO: 1

    layoutIndicadores->addWidget(
        criarCartao(
            "TOTAL REGISTRADAS",
            lblTotalRelatorio,
            "#2878D0",
            frameIndicadores
            ),
        1
        );

    layoutIndicadores->addWidget(
        criarCartao(
            "ABERTAS",
            lblAbertasRelatorio,
            "#D69A28",
            frameIndicadores
            ),
        1
        );

    layoutIndicadores->addWidget(
        criarCartao(
            "CONCLUÍDAS",
            lblConcluidasRelatorio,
            "#218A70",
            frameIndicadores
            ),
        1
        );

    layoutIndicadores->addWidget(
        criarCartao(
            "AVARIAS",
            lblAvariasRelatorio,
            "#815BC0",
            frameIndicadores
            ),
        1
        );

    layoutIndicadores->addWidget(
        criarCartao(
            "EXTRAVIOS",
            lblExtraviosRelatorio,
            "#D66A38",
            frameIndicadores
            ),
        1
        );

    layoutPrincipal->addWidget(frameIndicadores);

    // =====================================================
    // RESUMO POR FILIAL
    // =====================================================

    QFrame* frameResumo = new QFrame(pagina);

    frameResumo->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
        );

    frameResumo->setStyleSheet(
        "QFrame {"
        " background-color: white;"
        " border: 1px solid #E2E7EE;"
        " border-radius: 10px;"
        "}"
        );

    QVBoxLayout* layoutResumo = new QVBoxLayout(frameResumo);

    layoutResumo->setContentsMargins(16, 16, 16, 16);
    layoutResumo->setSpacing(12);

    QLabel* tituloResumo = new QLabel(
        "Resumo por filial de origem",
        frameResumo
        );

    tituloResumo->setStyleSheet(
        "color: #253247;"
        "font-size: 16px;"
        "font-weight: bold;"
        "border: none;"
        );

    layoutResumo->addWidget(tituloResumo);

    tabelaRelatorioFiliais = new QTableWidget(frameResumo);

    tabelaRelatorioFiliais->setColumnCount(4);

    tabelaRelatorioFiliais->setHorizontalHeaderLabels({
        "Filial de Origem",
        "Avarias",
        "Extravios",
        "Total"
    });

    tabelaRelatorioFiliais->verticalHeader()->setVisible(false);

    tabelaRelatorioFiliais->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    tabelaRelatorioFiliais->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    tabelaRelatorioFiliais->setAlternatingRowColors(true);
    tabelaRelatorioFiliais->setShowGrid(false);

    tabelaRelatorioFiliais->horizontalHeader()->setSectionResizeMode(
        0,
        QHeaderView::Stretch
        );

    for (int coluna = 1; coluna < 4; ++coluna)
    {
        tabelaRelatorioFiliais->horizontalHeader()->setSectionResizeMode(
            coluna,
            QHeaderView::ResizeToContents
            );
    }

    tabelaRelatorioFiliais->setStyleSheet(
        "QTableWidget {"
        " background-color: white;"
        " alternate-background-color: #F7F9FC;"
        " color: #354256;"
        " border: none;"
        " gridline-color: #E8EDF3;"
        " font-size: 12px;"
        "}"
        "QHeaderView::section {"
        " background-color: #F3F6FA;"
        " color: #647287;"
        " border: none;"
        " border-bottom: 1px solid #E2E7EE;"
        " padding: 9px;"
        " font-weight: bold;"
        " font-size: 11px;"
        "}"
        );

    layoutResumo->addWidget(tabelaRelatorioFiliais, 1);

    layoutPrincipal->addWidget(frameResumo, 1);

    // =====================================================
    // CONEXÕES DOS FILTROS
    // =====================================================

    connect(
        filtroDataInicioRelatorio,
        &QDateEdit::dateChanged,
        this,
        [this](const QDate& data)
        {
            if (data > filtroDataFimRelatorio->date())
            {
                filtroDataFimRelatorio->setDate(data);
            }

            atualizarRelatorios();
        }
        );

    connect(
        filtroDataFimRelatorio,
        &QDateEdit::dateChanged,
        this,
        [this](const QDate& data)
        {
            if (data < filtroDataInicioRelatorio->date())
            {
                filtroDataInicioRelatorio->setDate(data);
            }

            atualizarRelatorios();
        }
        );

    connect(
        filtroTipoRelatorio,
        qOverload<int>(&QComboBox::currentIndexChanged),
        this,
        [this](int)
        {
            atualizarRelatorios();
        }
        );

    connect(
        botaoExportar,
        &QPushButton::clicked,
        this,
        &MainWindow::exportarRelatorioCsv
        );

    return pagina;
}


// =====================================================
// CRIAR PÁGINA CONFIGURAÇÕES
// =====================================================

QWidget* MainWindow::criarPaginaConfiguracoes()
{
    QWidget* pagina = new QWidget();

    QVBoxLayout* layoutPrincipal = new QVBoxLayout(pagina);

    layoutPrincipal->setContentsMargins(0, 0, 0, 0);
    layoutPrincipal->setSpacing(16);

    // =====================================================
    // CARTÃO PRINCIPAL
    // =====================================================

    QFrame* frameFiliais = new QFrame(pagina);

    frameFiliais->setStyleSheet(
        "QFrame {"
        " background-color: white;"
        " border: 1px solid #E2E7EE;"
        " border-radius: 10px;"
        "}"
        );

    QVBoxLayout* layoutFiliais =
        new QVBoxLayout(frameFiliais);

    layoutFiliais->setContentsMargins(20, 20, 20, 20);
    layoutFiliais->setSpacing(12);

    // TÍTULO

    QLabel* titulo = new QLabel(
        "Cadastro de filiais",
        frameFiliais
        );

    titulo->setStyleSheet(
        "color: #253247;"
        "font-size: 17px;"
        "font-weight: bold;"
        "border: none;"
        );

    layoutFiliais->addWidget(titulo);

    // DESCRIÇÃO

    QLabel* descricao = new QLabel(
        "Gerencie as filiais disponíveis no sistema. "
        "Essa lista será utilizada no cadastro e no "
        "acompanhamento das ocorrências.",
        frameFiliais
        );

    descricao->setWordWrap(true);

    descricao->setStyleSheet(
        "color: #758196;"
        "font-size: 12px;"
        "border: none;"
        );

    layoutFiliais->addWidget(descricao);

    // =====================================================
    // LISTA DE FILIAIS
    // =====================================================

    listaFiliaisConfiguracoes =
        new QListWidget(frameFiliais);

    listaFiliaisConfiguracoes->setMinimumHeight(260);

    listaFiliaisConfiguracoes->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    listaFiliaisConfiguracoes->setStyleSheet(
        "QListWidget {"
        " background-color: #FFFFFF;"
        " color: #354256;"
        " border: 1px solid #E2E7EE;"
        " border-radius: 6px;"
        " padding: 5px;"
        " font-size: 12px;"
        "}"
        "QListWidget::item {"
        " padding: 9px;"
        " border-radius: 4px;"
        "}"
        "QListWidget::item:selected {"
        " background-color: #DCEBFA;"
        " color: #253247;"
        "}"
        "QListWidget::item:hover {"
        " background-color: #F3F6FA;"
        "}"
        );

    layoutFiliais->addWidget(listaFiliaisConfiguracoes, 1);

    // =====================================================
    // BOTÕES
    // =====================================================

    QHBoxLayout* layoutBotoes = new QHBoxLayout();

    layoutBotoes->setSpacing(10);

    QPushButton* botaoAdicionar = new QPushButton(
        "Adicionar filial",
        frameFiliais
        );

    QPushButton* botaoRenomear = new QPushButton(
        "Renomear",
        frameFiliais
        );

    QPushButton* botaoExcluir = new QPushButton(
        "Excluir",
        frameFiliais
        );

    botaoAdicionar->setMinimumHeight(36);
    botaoRenomear->setMinimumHeight(36);
    botaoExcluir->setMinimumHeight(36);

    botaoAdicionar->setStyleSheet(
        "QPushButton {"
        " background-color: #2878D0;"
        " color: white;"
        " border: none;"
        " border-radius: 6px;"
        " padding: 8px 14px;"
        " font-weight: bold;"
        "}"
        "QPushButton:hover {"
        " background-color: #1F66B5;"
        "}"
        );

    botaoRenomear->setStyleSheet(
        "QPushButton {"
        " background-color: #E5EFFB;"
        " color: #245B91;"
        " border: 1px solid #C5D8EC;"
        " border-radius: 6px;"
        " padding: 8px 14px;"
        " font-weight: bold;"
        "}"
        "QPushButton:hover {"
        " background-color: #D4E5F8;"
        "}"
        );

    botaoExcluir->setStyleSheet(
        "QPushButton {"
        " background-color: #FDECEC;"
        " color: #B42318;"
        " border: 1px solid #F3C5C2;"
        " border-radius: 6px;"
        " padding: 8px 14px;"
        " font-weight: bold;"
        "}"
        "QPushButton:hover {"
        " background-color: #FAD6D3;"
        "}"
        );

    layoutBotoes->addWidget(botaoAdicionar);
    layoutBotoes->addWidget(botaoRenomear);
    layoutBotoes->addWidget(botaoExcluir);

    layoutBotoes->addStretch();

    layoutFiliais->addLayout(layoutBotoes);

    layoutPrincipal->addWidget(frameFiliais);

    // =====================================================
    // CONEXÕES DOS BOTÕES
    // =====================================================

    connect(
        botaoAdicionar,
        &QPushButton::clicked,
        this,
        &MainWindow::adicionarFilialConfiguracoes
        );

    connect(
        botaoRenomear,
        &QPushButton::clicked,
        this,
        &MainWindow::renomearFilialConfiguracoes
        );

    connect(
        botaoExcluir,
        &QPushButton::clicked,
        this,
        &MainWindow::excluirFilialConfiguracoes
        );

    // CARREGAR FILIAIS DO BANCO

    carregarListaFiliaisConfiguracoes();

    return pagina;
}


// =====================================================
// NAVEGAR PARA CONFIGURAÇÕES
// =====================================================

void MainWindow::navegarParaConfiguracoes()
{
    stackedPaginas->setCurrentIndex(3);

    ui->lblTitulo->setText("Configurações");

    ui->lblDescricaoDashboard->setText(
        "Gerencie as informações e os cadastros do sistema."
        );

    ui->lblIdentificacaoPainel->setText(
        "ADMINISTRAÇÃO DO SISTEMA"
        );

    carregarListaFiliaisConfiguracoes();
}


// =====================================================
// CARREGAR LISTA DE FILIAIS
// =====================================================

void MainWindow::carregarListaFiliaisConfiguracoes()
{
    if (listaFiliaisConfiguracoes == nullptr)
        return;

    listaFiliaisConfiguracoes->clear();

    QStringList filiais;

    if (
        bancoDados == nullptr ||
        !bancoDados->carregarFiliais(filiais)
        )
    {
        QMessageBox::critical(
            this,
            "Erro ao carregar filiais",
            "Não foi possível carregar a lista de filiais "
            "do banco de dados."
            );

        return;
    }

    listaFiliaisConfiguracoes->addItems(filiais);
}


// =====================================================
// ADICIONAR FILIAL
// =====================================================

void MainWindow::adicionarFilialConfiguracoes()
{
    bool confirmado = false;

    QString nome = QInputDialog::getText(
        this,
        "Adicionar filial",
        "Nome da nova filial:",
        QLineEdit::Normal,
        QString(),
        &confirmado
        );

    if (!confirmado)
        return;

    nome = nome.trimmed();

    if (nome.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Nome inválido",
            "Informe um nome para a filial."
            );

        return;
    }

    if (
        bancoDados == nullptr ||
        !bancoDados->adicionarFilial(nome)
        )
    {
        QMessageBox::critical(
            this,
            "Erro ao adicionar filial",
            "Não foi possível cadastrar a filial.\n\n"
            "Verifique se ela já existe no cadastro."
            );

        return;
    }

    carregarListaFiliaisConfiguracoes();
}


// =====================================================
// RENOMEAR FILIAL
// =====================================================

void MainWindow::renomearFilialConfiguracoes()
{
    QListWidgetItem* itemSelecionado =
        listaFiliaisConfiguracoes->currentItem();

    if (itemSelecionado == nullptr)
    {
        QMessageBox::warning(
            this,
            "Nenhuma filial selecionada",
            "Selecione uma filial para renomear."
            );

        return;
    }

    QString nomeAntigo = itemSelecionado->text();

    bool confirmado = false;

    QString nomeNovo = QInputDialog::getText(
        this,
        "Renomear filial",
        "Novo nome da filial:",
        QLineEdit::Normal,
        nomeAntigo,
        &confirmado
        );

    if (!confirmado)
        return;

    nomeNovo = nomeNovo.trimmed();

    if (nomeNovo.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Nome inválido",
            "O nome da filial não pode ficar vazio."
            );

        return;
    }

    if (nomeNovo == nomeAntigo)
        return;

    if (
        bancoDados == nullptr ||
        !bancoDados->renomearFilial(nomeAntigo, nomeNovo)
        )
    {
        QMessageBox::critical(
            this,
            "Erro ao renomear filial",
            "Não foi possível renomear a filial.\n\n"
            "Verifique se o novo nome já está cadastrado."
            );

        return;
    }

    carregarListaFiliaisConfiguracoes();
}


// =====================================================
// EXCLUIR FILIAL
// =====================================================

void MainWindow::excluirFilialConfiguracoes()
{
    QListWidgetItem* itemSelecionado =
        listaFiliaisConfiguracoes->currentItem();

    if (itemSelecionado == nullptr)
    {
        QMessageBox::warning(
            this,
            "Nenhuma filial selecionada",
            "Selecione uma filial para excluir."
            );

        return;
    }

    QString nome = itemSelecionado->text();

    QString mensagem =
        QString(
            "Deseja realmente excluir a filial \"%1\" do cadastro?\n\n"
            "As ocorrências já registradas manterão os nomes "
            "de filial salvos historicamente."
            ).arg(nome);

    QMessageBox::StandardButton resposta =
        QMessageBox::question(
            this,
            "Confirmar exclusão",
            mensagem,
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
            );

    if (resposta != QMessageBox::Yes)
        return;

    if (
        bancoDados == nullptr ||
        !bancoDados->excluirFilial(nome)
        )
    {
        QMessageBox::critical(
            this,
            "Erro ao excluir filial",
            "Não foi possível excluir a filial do banco de dados."
            );

        return;
    }

    carregarListaFiliaisConfiguracoes();
}


// =====================================================
// NAVEGAÇÃO
// =====================================================

void MainWindow::navegarParaInicio()
{
    stackedPaginas->setCurrentIndex(0);

    ui->lblTitulo->setText("Bem-vindo(a)!");

    ui->lblDescricaoDashboard->setText(
        "Gerencie e acompanhe suas ocorrências."
        );

    ui->lblIdentificacaoPainel->setText(
        "PAINEL PRINCIPAL"
        );
}


void MainWindow::navegarParaMinhasSolicitacoes(
    bool apenasAbertas
    )
{
    stackedPaginas->setCurrentIndex(1);

    ui->lblTitulo->setText("Minhas Solicitações");

    ui->lblDescricaoDashboard->setText(
        "Consulte, pesquise e filtre as ocorrências registradas."
        );

    ui->lblIdentificacaoPainel->setText(
        "CONSULTA DE OCORRÊNCIAS"
        );

    if (apenasAbertas)
    {
        int indice = filtroSituacaoSolicitacoes->findData(
            "abertas"
            );

        filtroSituacaoSolicitacoes->setCurrentIndex(indice);
    }
    else
    {
        int indice = filtroSituacaoSolicitacoes->findData(
            "todas"
            );

        filtroSituacaoSolicitacoes->setCurrentIndex(indice);
    }

    aplicarFiltrosSolicitacoes();

    tabelaMinhasSolicitacoes->setFocus();
}


void MainWindow::navegarParaRelatorios()
{
    stackedPaginas->setCurrentIndex(2);

    ui->lblTitulo->setText("Relatórios");

    ui->lblDescricaoDashboard->setText(
        "Analise as ocorrências registradas e consulte seus indicadores."
        );

    ui->lblIdentificacaoPainel->setText(
        "ANÁLISE DE OCORRÊNCIAS"
        );

    atualizarRelatorios();
}


// =====================================================
// CADASTRAR NOVA OCORRÊNCIA
// =====================================================

void MainWindow::abrirNovaSolicitacao()
{
    // Carregar filiais do banco de dados
    QStringList filiais;

    if (
        bancoDados == nullptr ||
        !bancoDados->carregarFiliais(filiais)
        )
    {
        QMessageBox::critical(
            this,
            "Erro ao carregar filiais",
            "Não foi possível carregar as filiais do banco de dados."
            );

        return;
    }

    if (filiais.size() < 2)
    {
        QMessageBox::warning(
            this,
            "Filiais insuficientes",
            "Cadastre pelo menos duas filiais em Configurações "
            "antes de criar uma ocorrência."
            );

        return;
    }

    // Abrir janela enviando a lista de filiais
    NovaSolicitacao janela(filiais, this);

    if (janela.exec() != QDialog::Accepted)
        return;

    Ocorrencia ocorrencia = janela.obterOcorrencia();

    if (!bancoDados->salvarOcorrencia(ocorrencia))
    {
        QMessageBox::critical(
            this,
            "Erro ao salvar",
            "Não foi possível salvar a ocorrência no banco de dados."
            );

        return;
    }

    ocorrencias.append(ocorrencia);

    adicionarOcorrenciaNaTabela(ocorrencia);

    atualizarIndicadores();

    aplicarFiltrosSolicitacoes();
}


// =====================================================
// ADICIONAR OCORRÊNCIA NAS DUAS TABELAS
// =====================================================

void MainWindow::adicionarOcorrenciaNaTabela(
    const Ocorrencia& ocorrencia
    )
{
    adicionarOcorrenciaEmTabela(
        ui->tabelaOcorrencias,
        ocorrencia
        );

    adicionarOcorrenciaEmTabela(
        tabelaMinhasSolicitacoes,
        ocorrencia
        );
}


// =====================================================
// ADICIONAR OCORRÊNCIA EM UMA TABELA
// =====================================================

void MainWindow::adicionarOcorrenciaEmTabela(
    QTableWidget* tabela,
    const Ocorrencia& ocorrencia
    )
{
    int linha = tabela->rowCount();

    tabela->insertRow(linha);

    tabela->setItem(
        linha, 0,
        new QTableWidgetItem(
            QString::number(ocorrencia.getId())
            )
        );

    tabela->setItem(
        linha, 1,
        new QTableWidgetItem(ocorrencia.getNumeroNF())
        );

    tabela->setItem(
        linha, 2,
        new QTableWidgetItem(ocorrencia.getTipoDescricao())
        );

    tabela->setItem(
        linha, 3,
        new QTableWidgetItem(ocorrencia.getOrigem())
        );

    tabela->setItem(
        linha, 4,
        new QTableWidgetItem(ocorrencia.getDestino())
        );

    tabela->setItem(
        linha, 5,
        new QTableWidgetItem(
            ocorrencia.getData().toString("dd/MM/yyyy")
            )
        );

    QTableWidgetItem* itemStatus =
        new QTableWidgetItem(ocorrencia.getStatus());

    itemStatus->setToolTip(
        "Clique para visualizar o acompanhamento da ocorrência."
        );

    tabela->setItem(
        linha,
        6,
        itemStatus
        );

    // =====================================================
    // BOTÕES DE AÇÃO
    // =====================================================

    QWidget* widgetAcoes = new QWidget(tabela);

    QHBoxLayout* layoutAcoes = new QHBoxLayout(widgetAcoes);

    layoutAcoes->setContentsMargins(2, 2, 2, 2);
    layoutAcoes->setSpacing(5);

    QPushButton* botaoAbrir = new QPushButton(
        "Abrir",
        widgetAcoes
        );

    botaoAbrir->setCursor(Qt::PointingHandCursor);
    botaoAbrir->setMinimumWidth(48);

    botaoAbrir->setStyleSheet(
        "QPushButton {"
        " background-color: #E5EFFB;"
        " color: #245B91;"
        " border: 1px solid #C5D8EC;"
        " border-radius: 5px;"
        " padding: 4px 6px;"
        " font-weight: bold;"
        "}"
        "QPushButton:hover {"
        " background-color: #D4E5F8;"
        "}"
        );

    QPushButton* botaoExcluir = new QPushButton(
        "Excluir",
        widgetAcoes
        );

    botaoExcluir->setCursor(Qt::PointingHandCursor);
    botaoExcluir->setMinimumWidth(55);

    botaoExcluir->setStyleSheet(
        "QPushButton {"
        " background-color: #FDECEC;"
        " color: #B42318;"
        " border: 1px solid #F3C5C2;"
        " border-radius: 5px;"
        " padding: 4px 6px;"
        " font-weight: bold;"
        "}"
        "QPushButton:hover {"
        " background-color: #FAD6D3;"
        "}"
        );

    layoutAcoes->addWidget(botaoAbrir);
    layoutAcoes->addWidget(botaoExcluir);

    tabela->setCellWidget(
        linha,
        7,
        widgetAcoes
        );

    tabela->setRowHeight(linha, 36);

    qint64 id = ocorrencia.getId();

    connect(
        botaoAbrir,
        &QPushButton::clicked,
        this,
        [this, id]()
        {
            abrirDetalhes(id);
        }
        );

    connect(
        botaoExcluir,
        &QPushButton::clicked,
        this,
        [this, id]()
        {
            excluirOcorrencia(id);
        }
        );
}


// =====================================================
// ABRIR DETALHES DA OCORRÊNCIA
// =====================================================

void MainWindow::abrirDetalhes(qint64 id)
{
    for (Ocorrencia& ocorrencia : ocorrencias)
    {
        if (ocorrencia.getId() != id)
            continue;

        Ocorrencia copiaAnterior = ocorrencia;

        QStringList filiaisDisponiveis;

        if (ocorrencia.getTipo() == TipoOcorrencia::Extravio)
        {
            if (!bancoDados->carregarFiliais(filiaisDisponiveis))
            {
                QMessageBox::critical(
                    this,
                    "Erro ao carregar filiais",
                    "Não foi possível carregar a lista de filiais do banco de dados."
                    );

                return;
            }
        }

        DetalheOcorrencia janela(
            ocorrencia,
            filiaisDisponiveis,
            this
            );

        int resultado = janela.exec();

        if (resultado == QDialog::Accepted)
        {
            if (!bancoDados->salvarOcorrencia(ocorrencia))
            {
                ocorrencia = copiaAnterior;

                QMessageBox::critical(
                    this,
                    "Erro ao salvar",
                    "Não foi possível salvar as alterações "
                    "da ocorrência no banco de dados."
                    );
            }
        }
        else
        {
            ocorrencia = copiaAnterior;
        }

        atualizarLinhaOcorrenciaNasTabelas(id);

        atualizarIndicadores();

        aplicarFiltrosSolicitacoes();

        return;
    }
}


// =====================================================
// ATUALIZAR LINHA NAS DUAS TABELAS
// =====================================================

void MainWindow::atualizarLinhaOcorrenciaNasTabelas(qint64 id)
{
    QString statusAtual;

    for (const Ocorrencia& ocorrencia : ocorrencias)
    {
        if (ocorrencia.getId() == id)
        {
            statusAtual = ocorrencia.getStatus();
            break;
        }
    }

    QList<QTableWidget*> tabelas = {
        ui->tabelaOcorrencias,
        tabelaMinhasSolicitacoes
    };

    for (QTableWidget* tabela : tabelas)
    {
        for (int linha = 0; linha < tabela->rowCount(); ++linha)
        {
            QTableWidgetItem* itemId =
                tabela->item(linha, 0);

            if (!itemId)
                continue;

            if (itemId->text().toLongLong() == id)
            {
                QTableWidgetItem* itemStatus =
                    tabela->item(linha, 6);

                if (itemStatus)
                {
                    itemStatus->setText(statusAtual);
                }

                break;
            }
        }
    }
}


// =====================================================
// ATUALIZAR INDICADORES DO DASHBOARD
// =====================================================

void MainWindow::atualizarIndicadores()
{
    int abertas = 0;
    int pendentes = 0;
    int concluidas = 0;
    int emAnalise = 0;

    for (const Ocorrencia& ocorrencia : ocorrencias)
    {
        QString status = ocorrencia.getStatus();

        if (ocorrencia.estaConcluida())
        {
            ++concluidas;
        }
        else
        {
            ++abertas;
        }

        if (
            status == "Pendente" ||
            status == "Não informada"
            )
        {
            ++pendentes;
        }
        else if (
            status == "Em busca" ||
            status == "Em tratativa"
            )
        {
            ++emAnalise;
        }
    }

    ui->lblTituloAbertas->setText("ABERTAS");

    ui->lblValorAbertas->setText(
        QString::number(abertas)
        );

    ui->lblValorPendentes->setText(
        QString::number(pendentes)
        );

    ui->lblValorConcluidas->setText(
        QString::number(concluidas)
        );

    ui->lblValorEmAnalise->setText(
        QString::number(emAnalise)
        );

    atualizarRelatorios();
}


// =====================================================
// APLICAR FILTROS DE MINHAS SOLICITAÇÕES
// =====================================================

void MainWindow::aplicarFiltrosSolicitacoes()
{
    if (
        tabelaMinhasSolicitacoes == nullptr ||
        campoBuscaSolicitacoes == nullptr ||
        filtroTipoSolicitacoes == nullptr ||
        filtroSituacaoSolicitacoes == nullptr
        )
    {
        return;
    }

    QString pesquisa =
        campoBuscaSolicitacoes->text().trimmed().toLower();

    QString tipoSelecionado =
        filtroTipoSolicitacoes->currentData().toString();

    QString situacaoSelecionada =
        filtroSituacaoSolicitacoes->currentData().toString();

    for (
        int linha = 0;
        linha < tabelaMinhasSolicitacoes->rowCount();
        ++linha
        )
    {
        QTableWidgetItem* itemId =
            tabelaMinhasSolicitacoes->item(linha, 0);

        if (!itemId)
        {
            tabelaMinhasSolicitacoes->setRowHidden(linha, true);
            continue;
        }

        qint64 id = itemId->text().toLongLong();

        const Ocorrencia* ocorrenciaEncontrada = nullptr;

        for (const Ocorrencia& ocorrencia : ocorrencias)
        {
            if (ocorrencia.getId() == id)
            {
                ocorrenciaEncontrada = &ocorrencia;
                break;
            }
        }

        if (ocorrenciaEncontrada == nullptr)
        {
            tabelaMinhasSolicitacoes->setRowHidden(linha, true);
            continue;
        }

        bool corresponde = true;

        // FILTRO POR TEXTO

        if (!pesquisa.isEmpty())
        {
            QString textoLinha;

            for (int coluna = 0; coluna < 7; ++coluna)
            {
                QTableWidgetItem* item =
                    tabelaMinhasSolicitacoes->item(linha, coluna);

                if (item)
                {
                    textoLinha += item->text() + " ";
                }
            }

            if (!textoLinha.toLower().contains(pesquisa))
            {
                corresponde = false;
            }
        }

        // FILTRO POR TIPO

        if (tipoSelecionado == "avaria")
        {
            if (
                ocorrenciaEncontrada->getTipo() !=
                TipoOcorrencia::Avaria
                )
            {
                corresponde = false;
            }
        }
        else if (tipoSelecionado == "extravio")
        {
            if (
                ocorrenciaEncontrada->getTipo() !=
                TipoOcorrencia::Extravio
                )
            {
                corresponde = false;
            }
        }

        // FILTRO POR SITUAÇÃO

        if (
            situacaoSelecionada == "abertas" &&
            ocorrenciaEncontrada->estaConcluida()
            )
        {
            corresponde = false;
        }
        else if (
            situacaoSelecionada == "concluidas" &&
            !ocorrenciaEncontrada->estaConcluida()
            )
        {
            corresponde = false;
        }

        tabelaMinhasSolicitacoes->setRowHidden(
            linha,
            !corresponde
            );
    }
}


// =====================================================
// TRATAR CLIQUE NA COLUNA STATUS
// =====================================================

void MainWindow::tratarCliqueCelulaTabela(
    QTableWidget* tabela,
    int linha,
    int coluna
    )
{
    if (coluna != 6)
        return;

    QTableWidgetItem* itemId =
        tabela->item(linha, 0);

    if (!itemId)
        return;

    bool conversaoValida = false;

    qint64 id = itemId->text().toLongLong(
        &conversaoValida
        );

    if (!conversaoValida)
        return;

    for (Ocorrencia& ocorrencia : ocorrencias)
    {
        if (ocorrencia.getId() != id)
            continue;

        Ocorrencia copiaAnterior = ocorrencia;

        int resultado = QDialog::Rejected;

        if (ocorrencia.getTipo() == TipoOcorrencia::Extravio)
        {
            ResumoSolicitacaoBusca janela(
                ocorrencia,
                this
                );

            resultado = janela.exec();
        }
        else if (ocorrencia.getTipo() == TipoOcorrencia::Avaria)
        {
            DetalheOcorrencia janela(
                ocorrencia,
                QStringList{},
                this
                );

            resultado = janela.exec();
        }

        if (resultado == QDialog::Accepted)
        {
            if (!bancoDados->salvarOcorrencia(ocorrencia))
            {
                ocorrencia = copiaAnterior;

                QMessageBox::critical(
                    this,
                    "Erro ao salvar",
                    "Não foi possível salvar as alterações."
                    );
            }
        }
        else
        {
            ocorrencia = copiaAnterior;
        }

        atualizarLinhaOcorrenciaNasTabelas(id);

        atualizarIndicadores();

        aplicarFiltrosSolicitacoes();

        return;
    }
}


// =====================================================
// EXCLUIR OCORRÊNCIA
// =====================================================

void MainWindow::excluirOcorrencia(qint64 id)
{
    int indiceOcorrencia = -1;

    for (int i = 0; i < ocorrencias.size(); ++i)
    {
        if (ocorrencias.at(i).getId() == id)
        {
            indiceOcorrencia = i;
            break;
        }
    }

    if (indiceOcorrencia < 0)
    {
        QMessageBox::warning(
            this,
            "Ocorrência não encontrada",
            "Não foi possível encontrar essa ocorrência."
            );

        return;
    }

    const Ocorrencia& selecionada =
        ocorrencias.at(indiceOcorrencia);

    QString mensagem =
        "Deseja realmente excluir a ocorrência "
        + selecionada.getNumeroNF()
        + "?\n\n"
          "Seus itens e solicitações também serão removidos.\n\n"
          "Esta ação não pode ser desfeita.";

    QMessageBox::StandardButton resposta =
        QMessageBox::question(
            this,
            "Confirmar exclusão",
            mensagem,
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
            );

    if (resposta != QMessageBox::Yes)
        return;

    if (
        bancoDados == nullptr ||
        !bancoDados->excluirOcorrencia(id)
        )
    {
        QMessageBox::critical(
            this,
            "Erro na exclusão",
            "Não foi possível excluir a ocorrência "
            "do banco de dados."
            );

        return;
    }

    // REMOVER DA LISTA EM MEMÓRIA

    ocorrencias.removeAt(indiceOcorrencia);

    // REMOVER DAS DUAS TABELAS

    QList<QTableWidget*> tabelas = {
        ui->tabelaOcorrencias,
        tabelaMinhasSolicitacoes
    };

    for (QTableWidget* tabela : tabelas)
    {
        for (int linha = tabela->rowCount() - 1; linha >= 0; --linha)
        {
            QTableWidgetItem* itemId =
                tabela->item(linha, 0);

            if (
                itemId &&
                itemId->text().toLongLong() == id
                )
            {
                tabela->removeRow(linha);
                break;
            }
        }
    }

    atualizarIndicadores();

    aplicarFiltrosSolicitacoes();

    QMessageBox::information(
        this,
        "Exclusão concluída",
        "A ocorrência foi excluída com sucesso."
        );
}


// =====================================================
// OBTER OCORRÊNCIAS FILTRADAS PARA O RELATÓRIO
// =====================================================

QList<Ocorrencia> MainWindow::obterOcorrenciasFiltradasRelatorio() const
{
    QList<Ocorrencia> resultado;

    if (
        filtroDataInicioRelatorio == nullptr ||
        filtroDataFimRelatorio == nullptr ||
        filtroTipoRelatorio == nullptr
        )
    {
        return resultado;
    }

    QDate inicio = filtroDataInicioRelatorio->date();
    QDate fim = filtroDataFimRelatorio->date();

    QString tipoSelecionado =
        filtroTipoRelatorio->currentData().toString();

    for (const Ocorrencia& ocorrencia : ocorrencias)
    {
        QDate data = ocorrencia.getData();

        if (!data.isValid() || data < inicio || data > fim)
            continue;

        if (
            tipoSelecionado == "avaria" &&
            ocorrencia.getTipo() != TipoOcorrencia::Avaria
            )
        {
            continue;
        }

        if (
            tipoSelecionado == "extravio" &&
            ocorrencia.getTipo() != TipoOcorrencia::Extravio
            )
        {
            continue;
        }

        resultado.append(ocorrencia);
    }

    return resultado;
}


// =====================================================
// ATUALIZAR RELATÓRIOS
// =====================================================

void MainWindow::atualizarRelatorios()
{
    if (tabelaRelatorioFiliais == nullptr)
        return;

    QList<Ocorrencia> filtradas =
        obterOcorrenciasFiltradasRelatorio();

    int total = filtradas.size();
    int abertas = 0;
    int concluidas = 0;
    int avarias = 0;
    int extravios = 0;

    // Cada filial terá dois contadores:
    // primeiro Avarias, depois Extravio.

    QMap<QString, QPair<int, int>> porFilial;

    for (const Ocorrencia& ocorrencia : filtradas)
    {
        if (ocorrencia.estaConcluida())
            ++concluidas;
        else
            ++abertas;

        QString filial = ocorrencia.getOrigem().trimmed();

        if (filial.isEmpty())
            filial = "Não informada";

        QPair<int, int> contagem =
            porFilial.value(filial, qMakePair(0, 0));

        if (ocorrencia.getTipo() == TipoOcorrencia::Avaria)
        {
            ++avarias;
            ++contagem.first;
        }
        else if (ocorrencia.getTipo() == TipoOcorrencia::Extravio)
        {
            ++extravios;
            ++contagem.second;
        }

        porFilial.insert(filial, contagem);
    }

    // ATUALIZAR CARTÕES

    lblTotalRelatorio->setText(QString::number(total));

    lblAbertasRelatorio->setText(QString::number(abertas));

    lblConcluidasRelatorio->setText(QString::number(concluidas));

    lblAvariasRelatorio->setText(QString::number(avarias));

    lblExtraviosRelatorio->setText(QString::number(extravios));

    // ATUALIZAR TABELA POR FILIAL

    tabelaRelatorioFiliais->setRowCount(porFilial.size());

    int linha = 0;

    for (auto it = porFilial.cbegin(); it != porFilial.cend(); ++it)
    {
        int quantidadeAvarias = it.value().first;
        int quantidadeExtravios = it.value().second;

        int quantidadeTotal =
            quantidadeAvarias + quantidadeExtravios;

        tabelaRelatorioFiliais->setItem(
            linha, 0,
            new QTableWidgetItem(it.key())
            );

        tabelaRelatorioFiliais->setItem(
            linha, 1,
            new QTableWidgetItem(
                QString::number(quantidadeAvarias)
                )
            );

        tabelaRelatorioFiliais->setItem(
            linha, 2,
            new QTableWidgetItem(
                QString::number(quantidadeExtravios)
                )
            );

        tabelaRelatorioFiliais->setItem(
            linha, 3,
            new QTableWidgetItem(
                QString::number(quantidadeTotal)
                )
            );

        for (int coluna = 1; coluna < 4; ++coluna)
        {
            tabelaRelatorioFiliais->item(linha, coluna)
            ->setTextAlignment(Qt::AlignCenter);
        }

        ++linha;
    }
}


// =====================================================
// EXPORTAR RELATÓRIO CSV
// =====================================================

void MainWindow::exportarRelatorioCsv()
{
    QList<Ocorrencia> filtradas =
        obterOcorrenciasFiltradasRelatorio();

    if (filtradas.isEmpty())
    {
        QMessageBox::information(
            this,
            "Relatório vazio",
            "Não existem ocorrências para os filtros selecionados."
            );

        return;
    }

    QString caminho = QFileDialog::getSaveFileName(
        this,
        "Exportar relatório",
        "relatorio_ocorrencias.csv",
        "Arquivos CSV (*.csv)"
        );

    if (caminho.isEmpty())
        return;

    if (!caminho.endsWith(".csv", Qt::CaseInsensitive))
        caminho += ".csv";

    QFile arquivo(caminho);

    if (!arquivo.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::critical(
            this,
            "Erro na exportação",
            "Não foi possível criar o arquivo CSV."
            );

        return;
    }

    QTextStream saida(&arquivo);

    saida.setEncoding(QStringConverter::Utf8);

    // BOM para melhorar a compatibilidade com o Excel.

    saida << QChar(0xFEFF);

    saida
        << "Numero;Nota Fiscal;Tipo;Origem;Destino;Data;Status\n";

    // Escapar campos para evitar problemas com separadores e aspas.

    auto campoCsv = [](QString texto)
    {
        texto.replace("\"", "\"\"");

        return "\"" + texto + "\"";
    };

    for (const Ocorrencia& ocorrencia : filtradas)
    {
        saida
            << ocorrencia.getId() << ";"
            << campoCsv(ocorrencia.getNumeroNF()) << ";"
            << campoCsv(ocorrencia.getTipoDescricao()) << ";"
            << campoCsv(ocorrencia.getOrigem()) << ";"
            << campoCsv(ocorrencia.getDestino()) << ";"
            << campoCsv(
                   ocorrencia.getData().toString("dd/MM/yyyy")
                   ) << ";"
            << campoCsv(ocorrencia.getStatus())
            << "\n";
    }

    arquivo.close();

    QMessageBox::information(
        this,
        "Exportação concluída",
        "O relatório foi exportado com sucesso."
        );
}


// =====================================================
// AJUSTAR COLUNAS DAS TABELAS
// =====================================================

void MainWindow::ajustarColunasTabela()
{
    QList<QTableWidget*> tabelas = {
        ui->tabelaOcorrencias,
        tabelaMinhasSolicitacoes
    };

    for (QTableWidget* tabela : tabelas)
    {
        if (tabela == nullptr)
            continue;

        tabela->setColumnWidth(0, 75);   // Número
        tabela->setColumnWidth(1, 100);  // Nota Fiscal
        tabela->setColumnWidth(2, 150);  // Tipo de Ocorrência
        tabela->setColumnWidth(3, 115);  // Filial Origem
        tabela->setColumnWidth(4, 115);  // Filial Destino
        tabela->setColumnWidth(5, 85);   // Data
        tabela->setColumnWidth(6, 150);  // Status
        tabela->setColumnWidth(7, 130);  // Ações
    }
}


// =====================================================
// REDIMENSIONAMENTO DA JANELA
// =====================================================

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    ajustarColunasTabela();
}