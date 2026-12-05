#include "mainwindow.h"
#include "bancodedados.h"
#include "ocorrencia.h"

#include <QMessageBox>
#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QDebug>
#include <QList>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // =================================================
    // INICIALIZAR BANCO DE DADOS
    // =================================================

    BancoDeDados banco;

    if (!banco.conectar())
    {
        QMessageBox::critical(
            nullptr,
            "Erro no banco de dados",
            "Não foi possível abrir o banco de dados."
            );

        return 1;
    }

    if (!banco.criarTabelas())
    {
        QMessageBox::critical(
            nullptr,
            "Erro no banco de dados",
            "Não foi possível criar as tabelas."
            );

        return 1;
    }

    // =================================================
    // TESTE DE GRAVAÇÃO
    // =================================================



    // =================================================
    // RECUPERAR OBJETOS DO BANCO
    // =================================================

    QList<Ocorrencia> ocorrenciasCarregadas;

    if (!banco.carregarOcorrencias(ocorrenciasCarregadas))
    {
        QMessageBox::critical(
            nullptr,
            "Erro",
            "Não foi possível carregar as ocorrências."
            );

        return 1;
    }

    // =================================================
    // CONFERIR OS OBJETOS RECUPERADOS
    // =================================================

    for (const Ocorrencia& ocorrencia : ocorrenciasCarregadas)
    {
        qDebug() << "================================";
        qDebug() << "OBJETO OCORRENCIA RECUPERADO";
        qDebug() << "================================";

        qDebug() << "ID:" << ocorrencia.getId();
        qDebug() << "NF:" << ocorrencia.getNumeroNF();
        qDebug() << "Tipo:" << ocorrencia.getTipoDescricao();
        qDebug() << "Origem:" << ocorrencia.getOrigem();
        qDebug() << "Destino:" << ocorrencia.getDestino();

        qDebug() << "Data:"
                 << ocorrencia.getData().toString("dd/MM/yyyy");

        qDebug() << "Status:" << ocorrencia.getStatus();

        qDebug() << "Orientação:"
                 << ocorrencia.getOrientacaoOrigemDescricao();

        // Itens avariados.

        for (const ItemAvariado& item : ocorrencia.getItensAvariados())
        {
            qDebug() << "Item avariado:" << item.getDescricao();

            qDebug() << "Quantidade:"
                     << item.getQuantidadeAvariada();

            qDebug() << "Valor unitário em centavos:"
                     << item.getValorUnitarioCentavos();
        }

        // Itens extraviados.

        for (const ItemExtraviado& item : ocorrencia.getItensExtraviados())
        {
            qDebug() << "Item extraviado:" << item.getDescricao();

            qDebug() << "Volumes:"
                     << item.getQuantidadeVolumes();

            qDebug() << "Valor declarado em centavos:"
                     << item.getValorDeclaradoCentavos();
        }

        // Buscas por filial.

        for (const BuscaFilial& busca : ocorrencia.getBuscasFiliais())
        {
            qDebug() << "Filial:" << busca.getFilial();

            qDebug() << "Resultado:"
                     << busca.getStatusDescricao();

            qDebug() << "Data da resposta:"
                     << busca.getDataResposta().toString("dd/MM/yyyy");

            qDebug() << "Observação:"
                     << busca.getObservacao();
        }
    }

    // =================================================
    // CONFIGURAÇÃO DE TRADUÇÃO
    // =================================================

    QTranslator translator;

    const QStringList uiLanguages = QLocale::system().uiLanguages();

    for (const QString &locale : uiLanguages)
    {
        const QString baseName =
            "GerenciadorOcorrencias_" + QLocale(locale).name();

        if (translator.load(":/i18n/" + baseName))
        {
            a.installTranslator(&translator);
            break;
        }
    }

    // =================================================
    // ABRIR JANELA PRINCIPAL
    // =================================================
    qDebug() << "ETAPA 1: antes de criar MainWindow";

    MainWindow w(
        ocorrenciasCarregadas,
        banco
        );

    qDebug() << "ETAPA 2: MainWindow construída";

    w.show();

    qDebug() << "ETAPA 3: show() executado";

    int resultado = a.exec();

    qDebug() << "ETAPA 4: loop do Qt terminou. Código:"
             << resultado;

    return resultado; }