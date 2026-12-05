#include "novasolicitacao.h"
#include "ui_novasolicitacao.h"

#include <QPushButton>
#include <QMessageBox>
#include <QStringList>

NovaSolicitacao::NovaSolicitacao(
    const QStringList& filiais,
    QWidget *parent
    )
    : QDialog(parent)
    , ui(new Ui::NovaSolicitacao)
{
    ui->setupUi(this);

    // =====================================================
    // TIPO DE OCORRÊNCIA
    // =====================================================

    ui->comboTipo->clear();

    ui->comboTipo->addItem("Selecione o tipo");

    ui->comboTipo->addItem(
        "Extravio",
        static_cast<int>(TipoOcorrencia::Extravio)
        );

    ui->comboTipo->addItem(
        "Avaria",
        static_cast<int>(TipoOcorrencia::Avaria)
        );

    // =====================================================
    // FILIAIS
    // =====================================================

    ui->comboOrigem->clear();
    ui->comboDestino->clear();

    ui->comboOrigem->addItem("Selecione a filial");
    ui->comboDestino->addItem("Selecione a filial");

    ui->comboOrigem->addItems(filiais);
    ui->comboDestino->addItems(filiais);

    // =====================================================
    // BOTÕES
    // =====================================================

    connect(
        ui->buttonSalvar,
        &QPushButton::clicked,
        this,
        &NovaSolicitacao::salvar
        );

    connect(
        ui->buttonCancelar,
        &QPushButton::clicked,
        this,
        &NovaSolicitacao::reject
        );
}


NovaSolicitacao::~NovaSolicitacao()
{
    delete ui;
}


// =====================================================
// OBTER OCORRÊNCIA
// =====================================================

Ocorrencia NovaSolicitacao::obterOcorrencia() const
{
    Ocorrencia ocorrencia;

    ocorrencia.setNumeroNF(ui->campoNF->text());

    ocorrencia.setOrigem(
        ui->comboOrigem->currentText()
        );

    TipoOcorrencia tipoSelecionado =
        static_cast<TipoOcorrencia>(
            ui->comboTipo->currentData().toInt()
            );

    ocorrencia.setTipo(tipoSelecionado);

    ocorrencia.setDestino(
        ui->comboDestino->currentText()
        );

    ocorrencia.setData(
        ui->dataOcorrencia->date()
        );

    return ocorrencia;
}


// =====================================================
// SALVAR
// =====================================================

void NovaSolicitacao::salvar()
{
    QString numeroNF =
        ui->campoNF->text().trimmed();

    QString origem =
        ui->comboOrigem->currentText();

    QString destino =
        ui->comboDestino->currentText();

    int tipoIndex =
        ui->comboTipo->currentIndex();

    int origemIndex =
        ui->comboOrigem->currentIndex();

    int destinoIndex =
        ui->comboDestino->currentIndex();

    // =====================================================
    // VALIDAR NOTA FISCAL
    // =====================================================

    if (numeroNF.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Campo obrigatório",
            "Informe o número da nota fiscal."
            );

        ui->campoNF->setFocus();

        return;
    }

    // =====================================================
    // VALIDAR TIPO
    // =====================================================

    if (tipoIndex <= 0)
    {
        QMessageBox::warning(
            this,
            "Campo obrigatório",
            "Selecione o tipo de ocorrência."
            );

        ui->comboTipo->setFocus();

        return;
    }

    // =====================================================
    // VALIDAR FILIAIS
    // =====================================================

    if (origemIndex <= 0 || destinoIndex <= 0)
    {
        QMessageBox::warning(
            this,
            "Campo obrigatório",
            "Selecione as filiais de origem e destino."
            );

        return;
    }

    // =====================================================
    // VALIDAR ORIGEM E DESTINO
    // =====================================================

    if (origem == destino)
    {
        QMessageBox::warning(
            this,
            "Filiais inválidas",
            "A filial de origem não pode ser igual à filial de destino."
            );

        return;
    }

    accept();
}