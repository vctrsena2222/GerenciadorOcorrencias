/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayoutPrincipal;
    QFrame *frameMenuLateral;
    QVBoxLayout *verticalLayoutMenu;
    QLabel *lblLogo;
    QLabel *lblNomeSistema;
    QLabel *lblSubtituloMenu;
    QSpacerItem *spacerMenuSuperior;
    QPushButton *btnInicio;
    QPushButton *btnMinhasSolicitacoes;
    QPushButton *btnRelatorios;
    QPushButton *btnConfiguracoes;
    QPushButton *btnSobre;
    QSpacerItem *spacerMenuInferior;
    QFrame *frameStatusBanco;
    QVBoxLayout *verticalLayoutStatus;
    QLabel *lblStatusBanco;
    QLabel *lblVersaoSistema;
    QFrame *frameConteudo;
    QVBoxLayout *verticalLayoutConteudo;
    QFrame *frameCabecalho;
    QHBoxLayout *horizontalLayoutCabecalho;
    QVBoxLayout *verticalLayoutTitulo;
    QLabel *lblTitulo;
    QLabel *lblDescricaoDashboard;
    QSpacerItem *spacerCabecalho;
    QLabel *lblIdentificacaoPainel;
    QFrame *frameAcoes;
    QHBoxLayout *horizontalLayoutAcoes;
    QPushButton *ButtonNovaSolicitacao;
    QPushButton *ButtonSoliciAbertas;
    QFrame *frameIndicadores;
    QHBoxLayout *horizontalLayoutIndicadores;
    QFrame *cardAbertas;
    QVBoxLayout *verticalLayoutAbertas;
    QLabel *lblTituloAbertas;
    QLabel *lblValorAbertas;
    QFrame *cardPendentes;
    QVBoxLayout *verticalLayoutPendentes;
    QLabel *lblTituloPendentes;
    QLabel *lblValorPendentes;
    QFrame *cardConcluidas;
    QVBoxLayout *verticalLayoutConcluidas;
    QLabel *lblTituloConcluidas;
    QLabel *lblValorConcluidas;
    QFrame *cardEmAnalise;
    QVBoxLayout *verticalLayoutEmAnalise;
    QLabel *lblTituloEmAnalise;
    QLabel *lblValorEmAnalise;
    QFrame *frameTabela;
    QVBoxLayout *verticalLayoutTabela;
    QLabel *lblSolicitacoesRecentes;
    QTableWidget *tabelaOcorrencias;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1280, 800);
        MainWindow->setMinimumSize(QSize(1100, 700));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        centralwidget->setStyleSheet(QString::fromUtf8("\n"
"QWidget#centralwidget {\n"
"    background-color: #F3F5F8;\n"
"}\n"
"    "));
        horizontalLayoutPrincipal = new QHBoxLayout(centralwidget);
        horizontalLayoutPrincipal->setSpacing(0);
        horizontalLayoutPrincipal->setObjectName("horizontalLayoutPrincipal");
        horizontalLayoutPrincipal->setContentsMargins(0, 0, 0, 0);
        frameMenuLateral = new QFrame(centralwidget);
        frameMenuLateral->setObjectName("frameMenuLateral");
        frameMenuLateral->setMinimumSize(QSize(220, 0));
        frameMenuLateral->setMaximumSize(QSize(220, 16777215));
        frameMenuLateral->setStyleSheet(QString::fromUtf8("\n"
"QFrame#frameMenuLateral {\n"
"    background-color: #17243A;\n"
"    border: none;\n"
"}\n"
"\n"
"QPushButton {\n"
"    background-color: transparent;\n"
"    color: #D5DFEC;\n"
"    border: none;\n"
"    border-radius: 8px;\n"
"    text-align: left;\n"
"    padding: 12px;\n"
"    font-size: 13px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #263954;\n"
"    color: white;\n"
"}\n"
"\n"
"QPushButton#btnInicio {\n"
"    background-color: #2B4261;\n"
"    color: white;\n"
"    font-weight: bold;\n"
"}\n"
"       "));
        verticalLayoutMenu = new QVBoxLayout(frameMenuLateral);
        verticalLayoutMenu->setSpacing(12);
        verticalLayoutMenu->setObjectName("verticalLayoutMenu");
        verticalLayoutMenu->setContentsMargins(18, 28, 18, 20);
        lblLogo = new QLabel(frameMenuLateral);
        lblLogo->setObjectName("lblLogo");
        lblLogo->setStyleSheet(QString::fromUtf8("\n"
"color: #69B5FF;\n"
"font-size: 25px;\n"
"font-weight: bold;\n"
"          "));

        verticalLayoutMenu->addWidget(lblLogo);

        lblNomeSistema = new QLabel(frameMenuLateral);
        lblNomeSistema->setObjectName("lblNomeSistema");
        lblNomeSistema->setStyleSheet(QString::fromUtf8("\n"
"color: white;\n"
"font-size: 17px;\n"
"font-weight: bold;\n"
"          "));
        lblNomeSistema->setWordWrap(true);

        verticalLayoutMenu->addWidget(lblNomeSistema);

        lblSubtituloMenu = new QLabel(frameMenuLateral);
        lblSubtituloMenu->setObjectName("lblSubtituloMenu");
        lblSubtituloMenu->setStyleSheet(QString::fromUtf8("\n"
"color: #91A1B6;\n"
"font-size: 11px;\n"
"          "));

        verticalLayoutMenu->addWidget(lblSubtituloMenu);

        spacerMenuSuperior = new QSpacerItem(20, 35, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayoutMenu->addItem(spacerMenuSuperior);

        btnInicio = new QPushButton(frameMenuLateral);
        btnInicio->setObjectName("btnInicio");
        btnInicio->setMinimumSize(QSize(0, 44));
        btnInicio->setFlat(true);

        verticalLayoutMenu->addWidget(btnInicio);

        btnMinhasSolicitacoes = new QPushButton(frameMenuLateral);
        btnMinhasSolicitacoes->setObjectName("btnMinhasSolicitacoes");
        btnMinhasSolicitacoes->setMinimumSize(QSize(0, 44));
        btnMinhasSolicitacoes->setFlat(true);

        verticalLayoutMenu->addWidget(btnMinhasSolicitacoes);

        btnRelatorios = new QPushButton(frameMenuLateral);
        btnRelatorios->setObjectName("btnRelatorios");
        btnRelatorios->setMinimumSize(QSize(0, 44));
        btnRelatorios->setFlat(true);

        verticalLayoutMenu->addWidget(btnRelatorios);

        btnConfiguracoes = new QPushButton(frameMenuLateral);
        btnConfiguracoes->setObjectName("btnConfiguracoes");
        btnConfiguracoes->setMinimumSize(QSize(0, 44));
        btnConfiguracoes->setFlat(true);

        verticalLayoutMenu->addWidget(btnConfiguracoes);

        btnSobre = new QPushButton(frameMenuLateral);
        btnSobre->setObjectName("btnSobre");
        btnSobre->setMinimumSize(QSize(0, 44));
        btnSobre->setFlat(true);

        verticalLayoutMenu->addWidget(btnSobre);

        spacerMenuInferior = new QSpacerItem(20, 100, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayoutMenu->addItem(spacerMenuInferior);

        frameStatusBanco = new QFrame(frameMenuLateral);
        frameStatusBanco->setObjectName("frameStatusBanco");
        frameStatusBanco->setStyleSheet(QString::fromUtf8("\n"
"QFrame#frameStatusBanco {\n"
"    background-color: #20334F;\n"
"    border-radius: 8px;\n"
"}\n"
"          "));
        verticalLayoutStatus = new QVBoxLayout(frameStatusBanco);
        verticalLayoutStatus->setObjectName("verticalLayoutStatus");
        verticalLayoutStatus->setContentsMargins(10, 12, 10, 12);
        lblStatusBanco = new QLabel(frameStatusBanco);
        lblStatusBanco->setObjectName("lblStatusBanco");
        lblStatusBanco->setStyleSheet(QString::fromUtf8("\n"
"color: #AFC3D9;\n"
"font-size: 11px;\n"
"             "));
        lblStatusBanco->setWordWrap(true);

        verticalLayoutStatus->addWidget(lblStatusBanco);

        lblVersaoSistema = new QLabel(frameStatusBanco);
        lblVersaoSistema->setObjectName("lblVersaoSistema");
        lblVersaoSistema->setStyleSheet(QString::fromUtf8("\n"
"color: #91A1B6;\n"
"font-size: 10px;\n"
"             "));

        verticalLayoutStatus->addWidget(lblVersaoSistema);


        verticalLayoutMenu->addWidget(frameStatusBanco);


        horizontalLayoutPrincipal->addWidget(frameMenuLateral);

        frameConteudo = new QFrame(centralwidget);
        frameConteudo->setObjectName("frameConteudo");
        frameConteudo->setStyleSheet(QString::fromUtf8("\n"
"QFrame#frameConteudo {\n"
"    background-color: #F3F5F8;\n"
"    border: none;\n"
"}\n"
"       "));
        verticalLayoutConteudo = new QVBoxLayout(frameConteudo);
        verticalLayoutConteudo->setSpacing(16);
        verticalLayoutConteudo->setObjectName("verticalLayoutConteudo");
        verticalLayoutConteudo->setContentsMargins(28, 24, 28, 20);
        frameCabecalho = new QFrame(frameConteudo);
        frameCabecalho->setObjectName("frameCabecalho");
        frameCabecalho->setStyleSheet(QString::fromUtf8("\n"
"QFrame#frameCabecalho {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"          "));
        horizontalLayoutCabecalho = new QHBoxLayout(frameCabecalho);
        horizontalLayoutCabecalho->setObjectName("horizontalLayoutCabecalho");
        horizontalLayoutCabecalho->setContentsMargins(0, 0, 0, 0);
        verticalLayoutTitulo = new QVBoxLayout();
        verticalLayoutTitulo->setObjectName("verticalLayoutTitulo");
        lblTitulo = new QLabel(frameCabecalho);
        lblTitulo->setObjectName("lblTitulo");
        lblTitulo->setStyleSheet(QString::fromUtf8("\n"
"color: #253247;\n"
"font-size: 24px;\n"
"font-weight: bold;\n"
"               "));

        verticalLayoutTitulo->addWidget(lblTitulo);

        lblDescricaoDashboard = new QLabel(frameCabecalho);
        lblDescricaoDashboard->setObjectName("lblDescricaoDashboard");
        lblDescricaoDashboard->setStyleSheet(QString::fromUtf8("\n"
"color: #758196;\n"
"font-size: 12px;\n"
"               "));

        verticalLayoutTitulo->addWidget(lblDescricaoDashboard);


        horizontalLayoutCabecalho->addLayout(verticalLayoutTitulo);

        spacerCabecalho = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayoutCabecalho->addItem(spacerCabecalho);

        lblIdentificacaoPainel = new QLabel(frameCabecalho);
        lblIdentificacaoPainel->setObjectName("lblIdentificacaoPainel");
        lblIdentificacaoPainel->setStyleSheet(QString::fromUtf8("\n"
"background-color: #E5EDF7;\n"
"color: #35628F;\n"
"border-radius: 8px;\n"
"padding: 9px;\n"
"font-size: 11px;\n"
"font-weight: bold;\n"
"             "));

        horizontalLayoutCabecalho->addWidget(lblIdentificacaoPainel);


        verticalLayoutConteudo->addWidget(frameCabecalho);

        frameAcoes = new QFrame(frameConteudo);
        frameAcoes->setObjectName("frameAcoes");
        horizontalLayoutAcoes = new QHBoxLayout(frameAcoes);
        horizontalLayoutAcoes->setSpacing(14);
        horizontalLayoutAcoes->setObjectName("horizontalLayoutAcoes");
        horizontalLayoutAcoes->setContentsMargins(0, 0, 0, 0);
        ButtonNovaSolicitacao = new QPushButton(frameAcoes);
        ButtonNovaSolicitacao->setObjectName("ButtonNovaSolicitacao");
        ButtonNovaSolicitacao->setMinimumSize(QSize(0, 110));
        ButtonNovaSolicitacao->setStyleSheet(QString::fromUtf8("\n"
"QPushButton {\n"
"    background-color: #2878D0;\n"
"    color: white;\n"
"    border: none;\n"
"    border-radius: 12px;\n"
"    text-align: left;\n"
"    padding: 20px;\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #1F66B5;\n"
"}\n"
"             "));

        horizontalLayoutAcoes->addWidget(ButtonNovaSolicitacao);

        ButtonSoliciAbertas = new QPushButton(frameAcoes);
        ButtonSoliciAbertas->setObjectName("ButtonSoliciAbertas");
        ButtonSoliciAbertas->setMinimumSize(QSize(0, 110));
        ButtonSoliciAbertas->setStyleSheet(QString::fromUtf8("\n"
"QPushButton {\n"
"    background-color: #218A70;\n"
"    color: white;\n"
"    border: none;\n"
"    border-radius: 12px;\n"
"    text-align: left;\n"
"    padding: 20px;\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #18745E;\n"
"}\n"
"             "));

        horizontalLayoutAcoes->addWidget(ButtonSoliciAbertas);


        verticalLayoutConteudo->addWidget(frameAcoes);

        frameIndicadores = new QFrame(frameConteudo);
        frameIndicadores->setObjectName("frameIndicadores");
        frameIndicadores->setStyleSheet(QString::fromUtf8("\n"
"QFrame#cardAbertas,\n"
"QFrame#cardPendentes,\n"
"QFrame#cardConcluidas,\n"
"QFrame#cardEmAnalise {\n"
"    background-color: white;\n"
"    border: 1px solid #E2E7EE;\n"
"    border-radius: 10px;\n"
"}\n"
"\n"
"QLabel[class=\"tituloIndicador\"] {\n"
"    color: #758196;\n"
"    font-size: 11px;\n"
"}\n"
"\n"
"QLabel[class=\"valorIndicador\"] {\n"
"    color: #253247;\n"
"    font-size: 26px;\n"
"    font-weight: bold;\n"
"}\n"
"          "));
        horizontalLayoutIndicadores = new QHBoxLayout(frameIndicadores);
        horizontalLayoutIndicadores->setSpacing(12);
        horizontalLayoutIndicadores->setObjectName("horizontalLayoutIndicadores");
        horizontalLayoutIndicadores->setContentsMargins(0, 0, 0, 0);
        cardAbertas = new QFrame(frameIndicadores);
        cardAbertas->setObjectName("cardAbertas");
        verticalLayoutAbertas = new QVBoxLayout(cardAbertas);
        verticalLayoutAbertas->setObjectName("verticalLayoutAbertas");
        verticalLayoutAbertas->setContentsMargins(14, 15, 14, 15);
        lblTituloAbertas = new QLabel(cardAbertas);
        lblTituloAbertas->setObjectName("lblTituloAbertas");
        lblTituloAbertas->setStyleSheet(QString::fromUtf8("color: #758196; font-size: 11px;"));

        verticalLayoutAbertas->addWidget(lblTituloAbertas);

        lblValorAbertas = new QLabel(cardAbertas);
        lblValorAbertas->setObjectName("lblValorAbertas");
        lblValorAbertas->setStyleSheet(QString::fromUtf8("color: #2878D0; font-size: 26px; font-weight: bold;"));

        verticalLayoutAbertas->addWidget(lblValorAbertas);


        horizontalLayoutIndicadores->addWidget(cardAbertas);

        cardPendentes = new QFrame(frameIndicadores);
        cardPendentes->setObjectName("cardPendentes");
        verticalLayoutPendentes = new QVBoxLayout(cardPendentes);
        verticalLayoutPendentes->setObjectName("verticalLayoutPendentes");
        verticalLayoutPendentes->setContentsMargins(14, 15, 14, 15);
        lblTituloPendentes = new QLabel(cardPendentes);
        lblTituloPendentes->setObjectName("lblTituloPendentes");
        lblTituloPendentes->setStyleSheet(QString::fromUtf8("color: #758196; font-size: 11px;"));

        verticalLayoutPendentes->addWidget(lblTituloPendentes);

        lblValorPendentes = new QLabel(cardPendentes);
        lblValorPendentes->setObjectName("lblValorPendentes");
        lblValorPendentes->setStyleSheet(QString::fromUtf8("color: #D69A28; font-size: 26px; font-weight: bold;"));

        verticalLayoutPendentes->addWidget(lblValorPendentes);


        horizontalLayoutIndicadores->addWidget(cardPendentes);

        cardConcluidas = new QFrame(frameIndicadores);
        cardConcluidas->setObjectName("cardConcluidas");
        verticalLayoutConcluidas = new QVBoxLayout(cardConcluidas);
        verticalLayoutConcluidas->setObjectName("verticalLayoutConcluidas");
        verticalLayoutConcluidas->setContentsMargins(14, 15, 14, 15);
        lblTituloConcluidas = new QLabel(cardConcluidas);
        lblTituloConcluidas->setObjectName("lblTituloConcluidas");
        lblTituloConcluidas->setStyleSheet(QString::fromUtf8("color: #758196; font-size: 11px;"));

        verticalLayoutConcluidas->addWidget(lblTituloConcluidas);

        lblValorConcluidas = new QLabel(cardConcluidas);
        lblValorConcluidas->setObjectName("lblValorConcluidas");
        lblValorConcluidas->setStyleSheet(QString::fromUtf8("color: #218A70; font-size: 26px; font-weight: bold;"));

        verticalLayoutConcluidas->addWidget(lblValorConcluidas);


        horizontalLayoutIndicadores->addWidget(cardConcluidas);

        cardEmAnalise = new QFrame(frameIndicadores);
        cardEmAnalise->setObjectName("cardEmAnalise");
        verticalLayoutEmAnalise = new QVBoxLayout(cardEmAnalise);
        verticalLayoutEmAnalise->setObjectName("verticalLayoutEmAnalise");
        verticalLayoutEmAnalise->setContentsMargins(14, 15, 14, 15);
        lblTituloEmAnalise = new QLabel(cardEmAnalise);
        lblTituloEmAnalise->setObjectName("lblTituloEmAnalise");
        lblTituloEmAnalise->setStyleSheet(QString::fromUtf8("color: #758196; font-size: 11px;"));

        verticalLayoutEmAnalise->addWidget(lblTituloEmAnalise);

        lblValorEmAnalise = new QLabel(cardEmAnalise);
        lblValorEmAnalise->setObjectName("lblValorEmAnalise");
        lblValorEmAnalise->setStyleSheet(QString::fromUtf8("color: #815BC0; font-size: 26px; font-weight: bold;"));

        verticalLayoutEmAnalise->addWidget(lblValorEmAnalise);


        horizontalLayoutIndicadores->addWidget(cardEmAnalise);


        verticalLayoutConteudo->addWidget(frameIndicadores);

        frameTabela = new QFrame(frameConteudo);
        frameTabela->setObjectName("frameTabela");
        frameTabela->setStyleSheet(QString::fromUtf8("\n"
"QFrame#frameTabela {\n"
"    background-color: white;\n"
"    border: 1px solid #E2E7EE;\n"
"    border-radius: 10px;\n"
"}\n"
"          "));
        verticalLayoutTabela = new QVBoxLayout(frameTabela);
        verticalLayoutTabela->setSpacing(12);
        verticalLayoutTabela->setObjectName("verticalLayoutTabela");
        verticalLayoutTabela->setContentsMargins(16, 16, 16, 16);
        lblSolicitacoesRecentes = new QLabel(frameTabela);
        lblSolicitacoesRecentes->setObjectName("lblSolicitacoesRecentes");
        lblSolicitacoesRecentes->setStyleSheet(QString::fromUtf8("\n"
"color: #253247;\n"
"font-size: 16px;\n"
"font-weight: bold;\n"
"             "));

        verticalLayoutTabela->addWidget(lblSolicitacoesRecentes);

        tabelaOcorrencias = new QTableWidget(frameTabela);
        if (tabelaOcorrencias->columnCount() < 8)
            tabelaOcorrencias->setColumnCount(8);
        QBrush brush(QColor(0, 85, 255, 255));
        brush.setStyle(Qt::BrushStyle::NoBrush);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        __qtablewidgetitem->setForeground(brush);
        tabelaOcorrencias->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tabelaOcorrencias->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tabelaOcorrencias->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tabelaOcorrencias->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tabelaOcorrencias->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tabelaOcorrencias->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tabelaOcorrencias->setHorizontalHeaderItem(6, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tabelaOcorrencias->setHorizontalHeaderItem(7, __qtablewidgetitem7);
        tabelaOcorrencias->setObjectName("tabelaOcorrencias");
        tabelaOcorrencias->setMinimumSize(QSize(0, 180));
        tabelaOcorrencias->setStyleSheet(QString::fromUtf8("\n"
"QTableWidget {\n"
"    background-color: white;\n"
"    alternate-background-color: #F7F9FC;\n"
"    color: #354256;\n"
"    border: none;\n"
"    gridline-color: #E8EDF3;\n"
"    selection-background-color: #DCEBFA;\n"
"    selection-color: #253247;\n"
"    font-size: 11px;\n"
"}\n"
"\n"
"QHeaderView::section {\n"
"    background-color: #F3F6FA;\n"
"    color: #647287;\n"
"    border: none;\n"
"    border-bottom: 1px solid #E2E7EE;\n"
"    padding: 9px;\n"
"    font-weight: bold;\n"
"    font-size: 10px;\n"
"}\n"
"             "));
        tabelaOcorrencias->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tabelaOcorrencias->setAlternatingRowColors(true);
        tabelaOcorrencias->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tabelaOcorrencias->setShowGrid(false);
        tabelaOcorrencias->setRowCount(0);
        tabelaOcorrencias->setColumnCount(8);

        verticalLayoutTabela->addWidget(tabelaOcorrencias);


        verticalLayoutConteudo->addWidget(frameTabela);


        horizontalLayoutPrincipal->addWidget(frameConteudo);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Gest\303\243o de Ocorr\303\252ncias - v1.0.0", nullptr));
        lblLogo->setText(QCoreApplication::translate("MainWindow", "\342\227\210 LOG\303\215STICA", nullptr));
        lblNomeSistema->setText(QCoreApplication::translate("MainWindow", "Gest\303\243o de Ocorr\303\252ncias", nullptr));
        lblSubtituloMenu->setText(QCoreApplication::translate("MainWindow", "TRANSPORTE E LOG\303\215STICA", nullptr));
        btnInicio->setText(QCoreApplication::translate("MainWindow", "\342\214\202   In\303\255cio", nullptr));
        btnMinhasSolicitacoes->setText(QCoreApplication::translate("MainWindow", "\342\226\244   Minhas Solicita\303\247\303\265es", nullptr));
        btnRelatorios->setText(QCoreApplication::translate("MainWindow", "\342\226\245   Relat\303\263rios", nullptr));
        btnConfiguracoes->setText(QCoreApplication::translate("MainWindow", "\342\232\231   Configura\303\247\303\265es", nullptr));
        btnSobre->setText(QCoreApplication::translate("MainWindow", "\342\223\230   Sobre", nullptr));
        lblStatusBanco->setText(QCoreApplication::translate("MainWindow", "Banco de dados local", nullptr));
        lblVersaoSistema->setText(QCoreApplication::translate("MainWindow", "Vers\303\243o 1.0.0", nullptr));
        lblTitulo->setText(QCoreApplication::translate("MainWindow", "Bem-vindo(a)!", nullptr));
        lblDescricaoDashboard->setText(QCoreApplication::translate("MainWindow", "Gerencie e acompanhe suas ocorr\303\252ncias.", nullptr));
        lblIdentificacaoPainel->setText(QCoreApplication::translate("MainWindow", "PAINEL PRINCIPAL", nullptr));
        ButtonNovaSolicitacao->setText(QCoreApplication::translate("MainWindow", "\357\274\213  Nova Solicita\303\247\303\243o\n"
"Cadastrar uma nova ocorr\303\252ncia", nullptr));
        ButtonSoliciAbertas->setText(QCoreApplication::translate("MainWindow", "\342\226\244  Solicita\303\247\303\265es Abertas\n"
"Consultar ocorr\303\252ncias registradas", nullptr));
        lblTituloAbertas->setText(QCoreApplication::translate("MainWindow", "ABERTAS", nullptr));
        lblValorAbertas->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        lblTituloPendentes->setText(QCoreApplication::translate("MainWindow", "PENDENTES", nullptr));
        lblValorPendentes->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        lblTituloConcluidas->setText(QCoreApplication::translate("MainWindow", "CONCLU\303\215DAS", nullptr));
        lblValorConcluidas->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        lblTituloEmAnalise->setText(QCoreApplication::translate("MainWindow", "EM AN\303\201LISE", nullptr));
        lblValorEmAnalise->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        lblSolicitacoesRecentes->setText(QCoreApplication::translate("MainWindow", "Solicita\303\247\303\265es Recentes", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tabelaOcorrencias->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "N\303\272mero", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tabelaOcorrencias->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "Nota Fiscal", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tabelaOcorrencias->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "Tipo de Ocorr\303\252ncia", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tabelaOcorrencias->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainWindow", "Filial Origem", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tabelaOcorrencias->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("MainWindow", "Filial Destino", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tabelaOcorrencias->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("MainWindow", "Data", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tabelaOcorrencias->horizontalHeaderItem(6);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("MainWindow", "Status", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tabelaOcorrencias->horizontalHeaderItem(7);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("MainWindow", "Descri\303\247\303\243o", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
