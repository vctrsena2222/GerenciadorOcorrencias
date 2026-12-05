
#ifndef BANCODEDADOS_H
#define BANCODEDADOS_H

#include <QSqlDatabase>
#include <QString>
#include <QStringList>
#include <QList>

#include "ocorrencia.h"

class BancoDeDados
{
public:
    BancoDeDados();

    bool conectar();
    bool estaConectado() const;

    bool criarTabelas();

    bool salvarOcorrencia(Ocorrencia& ocorrencia);
    bool carregarOcorrencias(QList<Ocorrencia>& ocorrencias);
    bool excluirOcorrencia(qint64 id);

    bool inserirOcorrenciaTeste();
    bool consultarOcorrencias();

    // Gerenciamento de filiais
    bool carregarFiliais(QStringList& filiais);
    bool adicionarFilial(const QString& nome);
    bool renomearFilial(
        const QString& nomeAtual,
        const QString& novoNome
        );
    bool excluirFilial(const QString& nome);

    // Caminho do arquivo SQLite
    QString caminhoBancoDados() const;

private:
    QSqlDatabase banco;
    QString caminhoArquivo;

    bool criarTabelaOcorrencias();
    bool criarTabelaItensAvariados();
    bool criarTabelaItensExtraviados();
    bool criarTabelaBuscasFiliais();
    bool criarTabelaFiliais();
};

#endif
