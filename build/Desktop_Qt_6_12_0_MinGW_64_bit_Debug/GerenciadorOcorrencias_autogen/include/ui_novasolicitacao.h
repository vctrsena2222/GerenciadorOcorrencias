/********************************************************************************
** Form generated from reading UI file 'novasolicitacao.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NOVASOLICITACAO_H
#define UI_NOVASOLICITACAO_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_NovaSolicitacao
{
public:
    QVBoxLayout *verticalLayout;
    QFormLayout *formLayout;
    QLabel *labelNF;
    QLineEdit *campoNF;
    QLabel *labelOrigem;
    QComboBox *comboOrigem;
    QLabel *labelTipo;
    QComboBox *comboTipo;
    QLabel *labelData;
    QDateEdit *dataOcorrencia;
    QComboBox *comboDestino;
    QLabel *labelDestino;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *buttonCancelar;
    QPushButton *buttonSalvar;

    void setupUi(QDialog *NovaSolicitacao)
    {
        if (NovaSolicitacao->objectName().isEmpty())
            NovaSolicitacao->setObjectName("NovaSolicitacao");
        NovaSolicitacao->resize(460, 350);
        verticalLayout = new QVBoxLayout(NovaSolicitacao);
        verticalLayout->setObjectName("verticalLayout");
        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        labelNF = new QLabel(NovaSolicitacao);
        labelNF->setObjectName("labelNF");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, labelNF);

        campoNF = new QLineEdit(NovaSolicitacao);
        campoNF->setObjectName("campoNF");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, campoNF);

        labelOrigem = new QLabel(NovaSolicitacao);
        labelOrigem->setObjectName("labelOrigem");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, labelOrigem);

        comboOrigem = new QComboBox(NovaSolicitacao);
        comboOrigem->addItem(QString());
        comboOrigem->addItem(QString());
        comboOrigem->addItem(QString());
        comboOrigem->addItem(QString());
        comboOrigem->setObjectName("comboOrigem");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, comboOrigem);

        labelTipo = new QLabel(NovaSolicitacao);
        labelTipo->setObjectName("labelTipo");

        formLayout->setWidget(4, QFormLayout::ItemRole::LabelRole, labelTipo);

        comboTipo = new QComboBox(NovaSolicitacao);
        comboTipo->addItem(QString());
        comboTipo->addItem(QString());
        comboTipo->addItem(QString());
        comboTipo->addItem(QString());
        comboTipo->setObjectName("comboTipo");
        comboTipo->setEditable(false);

        formLayout->setWidget(4, QFormLayout::ItemRole::FieldRole, comboTipo);

        labelData = new QLabel(NovaSolicitacao);
        labelData->setObjectName("labelData");

        formLayout->setWidget(6, QFormLayout::ItemRole::LabelRole, labelData);

        dataOcorrencia = new QDateEdit(NovaSolicitacao);
        dataOcorrencia->setObjectName("dataOcorrencia");
        dataOcorrencia->setCalendarPopup(true);

        formLayout->setWidget(6, QFormLayout::ItemRole::FieldRole, dataOcorrencia);

        comboDestino = new QComboBox(NovaSolicitacao);
        comboDestino->addItem(QString());
        comboDestino->addItem(QString());
        comboDestino->addItem(QString());
        comboDestino->addItem(QString());
        comboDestino->setObjectName("comboDestino");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, comboDestino);

        labelDestino = new QLabel(NovaSolicitacao);
        labelDestino->setObjectName("labelDestino");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, labelDestino);


        verticalLayout->addLayout(formLayout);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        buttonCancelar = new QPushButton(NovaSolicitacao);
        buttonCancelar->setObjectName("buttonCancelar");

        horizontalLayout->addWidget(buttonCancelar);

        buttonSalvar = new QPushButton(NovaSolicitacao);
        buttonSalvar->setObjectName("buttonSalvar");

        horizontalLayout->addWidget(buttonSalvar);


        verticalLayout->addLayout(horizontalLayout);


        retranslateUi(NovaSolicitacao);

        QMetaObject::connectSlotsByName(NovaSolicitacao);
    } // setupUi

    void retranslateUi(QDialog *NovaSolicitacao)
    {
        NovaSolicitacao->setWindowTitle(QCoreApplication::translate("NovaSolicitacao", "Nova Solicita\303\247\303\243o", nullptr));
        labelNF->setText(QCoreApplication::translate("NovaSolicitacao", "N\303\272mero da NF:", nullptr));
        labelOrigem->setText(QCoreApplication::translate("NovaSolicitacao", "Filial de origem:", nullptr));
        comboOrigem->setItemText(0, QCoreApplication::translate("NovaSolicitacao", "Selecione a filial", nullptr));
        comboOrigem->setItemText(1, QCoreApplication::translate("NovaSolicitacao", "Joinville", nullptr));
        comboOrigem->setItemText(2, QCoreApplication::translate("NovaSolicitacao", "Curitiba", nullptr));
        comboOrigem->setItemText(3, QCoreApplication::translate("NovaSolicitacao", "Blumenau", nullptr));

        labelTipo->setText(QCoreApplication::translate("NovaSolicitacao", "Tipo de ocorr\303\252ncia:", nullptr));
        comboTipo->setItemText(0, QCoreApplication::translate("NovaSolicitacao", "Selecione o tipo", nullptr));
        comboTipo->setItemText(1, QCoreApplication::translate("NovaSolicitacao", "Avaria", nullptr));
        comboTipo->setItemText(2, QCoreApplication::translate("NovaSolicitacao", "Extravio", nullptr));
        comboTipo->setItemText(3, QCoreApplication::translate("NovaSolicitacao", "Invers\303\243o", nullptr));

        comboTipo->setCurrentText(QCoreApplication::translate("NovaSolicitacao", "Selecione o tipo", nullptr));
        labelData->setText(QCoreApplication::translate("NovaSolicitacao", "Data da ocorr\303\252ncia:", nullptr));
        dataOcorrencia->setDisplayFormat(QCoreApplication::translate("NovaSolicitacao", "dd/MM/yyyy", nullptr));
        comboDestino->setItemText(0, QCoreApplication::translate("NovaSolicitacao", "Selecione a filial", nullptr));
        comboDestino->setItemText(1, QCoreApplication::translate("NovaSolicitacao", "Joinville", nullptr));
        comboDestino->setItemText(2, QCoreApplication::translate("NovaSolicitacao", "Curitiba", nullptr));
        comboDestino->setItemText(3, QCoreApplication::translate("NovaSolicitacao", "Blumenau", nullptr));

        labelDestino->setText(QCoreApplication::translate("NovaSolicitacao", "Filial de destino:", nullptr));
        buttonCancelar->setText(QCoreApplication::translate("NovaSolicitacao", "Cancelar", nullptr));
        buttonSalvar->setText(QCoreApplication::translate("NovaSolicitacao", "Salvar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class NovaSolicitacao: public Ui_NovaSolicitacao {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NOVASOLICITACAO_H
