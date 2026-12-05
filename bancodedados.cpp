#include "bancodedados.h"

#include <QCoreApplication>
#include <QDir>
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QDate>
#include <QVariant>
#include <QMetaType>
#include <QStringList>

#include "ocorrencia.h"
// =====================================================
// CONSTRUTOR
// =====================================================

BancoDeDados::BancoDeDados() = default;


// =====================================================
// CONEXÃO COM O BANCO
// =====================================================

bool BancoDeDados::conectar()
{
    const QString nomeConexao = "conexaoOcorrencias";

    if (QSqlDatabase::contains(nomeConexao))
    {
        banco = QSqlDatabase::database(nomeConexao);
    }
    else
    {
        banco = QSqlDatabase::addDatabase(
            "QSQLITE",
            nomeConexao
            );
    }

    caminhoArquivo = QDir(
                         QCoreApplication::applicationDirPath()
                         ).filePath("bancodedados.db");

    banco.setDatabaseName(caminhoArquivo);

    if (!banco.open())
    {
        qDebug() << "Erro ao conectar ao banco:";
        qDebug() << banco.lastError().text();

        return false;
    }

    QSqlQuery consulta(banco);

    if (!consulta.exec("PRAGMA foreign_keys = ON"))
    {
        qDebug() << "Erro ao habilitar chaves estrangeiras:";
        qDebug() << consulta.lastError().text();

        banco.close();

        return false;
    }

    qDebug() << "Banco conectado com sucesso!";
    qDebug() << "Local:" << caminhoArquivo;

    return true;
}


// =====================================================
// VERIFICAR CONEXÃO
// =====================================================

bool BancoDeDados::estaConectado() const
{
    return banco.isOpen();
}


// =====================================================
// CRIAR TODAS AS TABELAS
// =====================================================

bool BancoDeDados::criarTabelas()
{
    if (!estaConectado())
    {
        qDebug() << "Erro: banco não está conectado.";
        return false;
    }

    if (!banco.transaction())
    {
        qDebug() << "Erro ao iniciar transação:";
        qDebug() << banco.lastError().text();
        return false;
    }

    bool sucesso =
        criarTabelaOcorrencias() &&
        criarTabelaItensAvariados() &&
        criarTabelaItensExtraviados() &&
        criarTabelaBuscasFiliais() &&
        criarTabelaFiliais();

    if (!sucesso)
    {
        banco.rollback();

        qDebug() << "Criação das tabelas cancelada.";
        return false;
    }

    if (!banco.commit())
    {
        qDebug() << "Erro ao confirmar criação das tabelas:";
        qDebug() << banco.lastError().text();

        banco.rollback();
        return false;
    }

    qDebug() << "Todas as tabelas foram criadas ou já existiam!";

    return true;
}


// =====================================================
// TABELA: OCORRENCIAS
// =====================================================

bool BancoDeDados::criarTabelaOcorrencias()
{
    QSqlQuery consulta(banco);

    QString sql = R"(
        CREATE TABLE IF NOT EXISTS ocorrencias
        (
            id INTEGER PRIMARY KEY AUTOINCREMENT,

            numero_nf TEXT NOT NULL,
            origem TEXT NOT NULL,
            tipo INTEGER NOT NULL,
            destino TEXT NOT NULL,
            data_ocorrencia TEXT NOT NULL,
            status TEXT NOT NULL,

            orientacao_origem INTEGER NOT NULL DEFAULT 0,

            observacao_solicitacao_busca TEXT
        )
    )";

    if (!consulta.exec(sql))
    {
        qDebug() << "Erro ao criar tabela ocorrencias:";
        qDebug() << consulta.lastError().text();

        return false;
    }

    return true;
}


// =====================================================
// TABELA: ITENS_AVARIADOS
// =====================================================

bool BancoDeDados::criarTabelaItensAvariados()
{
    QSqlQuery consulta(banco);

    QString sql = R"(
        CREATE TABLE IF NOT EXISTS itens_avariados
        (
            id INTEGER PRIMARY KEY AUTOINCREMENT,

            ocorrencia_id INTEGER NOT NULL,

            descricao TEXT NOT NULL,

            quantidade_avariada INTEGER NOT NULL
                CHECK(quantidade_avariada > 0),

            valor_unitario_centavos INTEGER NOT NULL
                CHECK(valor_unitario_centavos >= 0),

            FOREIGN KEY (ocorrencia_id)
                REFERENCES ocorrencias(id)
                ON DELETE CASCADE
        )
    )";

    if (!consulta.exec(sql))
    {
        qDebug() << "Erro ao criar tabela itens_avariados:";
        qDebug() << consulta.lastError().text();

        return false;
    }

    return true;
}


// =====================================================
// TABELA: ITENS_EXTRAVIADOS
// =====================================================

bool BancoDeDados::criarTabelaItensExtraviados()
{
    QSqlQuery consulta(banco);

    QString sql = R"(
        CREATE TABLE IF NOT EXISTS itens_extraviados
        (
            id INTEGER PRIMARY KEY AUTOINCREMENT,

            ocorrencia_id INTEGER NOT NULL,

            descricao TEXT NOT NULL,

            quantidade_volumes INTEGER NOT NULL
                CHECK(quantidade_volumes > 0),

            valor_declarado_centavos INTEGER NOT NULL
                CHECK(valor_declarado_centavos >= 0),

            FOREIGN KEY (ocorrencia_id)
                REFERENCES ocorrencias(id)
                ON DELETE CASCADE
        )
    )";

    if (!consulta.exec(sql))
    {
        qDebug() << "Erro ao criar tabela itens_extraviados:";
        qDebug() << consulta.lastError().text();

        return false;
    }

    return true;
}


// =====================================================
// TABELA: BUSCAS_FILIAIS
// =====================================================

bool BancoDeDados::criarTabelaBuscasFiliais()
{
    QSqlQuery consulta(banco);

    QString sql = R"(
        CREATE TABLE IF NOT EXISTS buscas_filiais
        (
            id INTEGER PRIMARY KEY AUTOINCREMENT,

            ocorrencia_id INTEGER NOT NULL,

            filial TEXT NOT NULL COLLATE NOCASE,

            status INTEGER NOT NULL DEFAULT 0
                CHECK(status IN (0, 1, 2)),

            data_resposta TEXT,

            observacao TEXT NOT NULL DEFAULT '',

            FOREIGN KEY (ocorrencia_id)
                REFERENCES ocorrencias(id)
                ON DELETE CASCADE,

            UNIQUE (ocorrencia_id, filial)
        )
    )";

    if (!consulta.exec(sql))
    {
        qDebug() << "Erro ao criar tabela buscas_filiais:";
        qDebug() << consulta.lastError().text();

        return false;
    }

    return true;
}
// =====================================================
// SALVAR OCORRÊNCIA E SEUS DADOS RELACIONADOS
// =====================================================

bool BancoDeDados::salvarOcorrencia(Ocorrencia& ocorrencia)
{
    if (!estaConectado())
    {
        qDebug() << "Erro: banco não está conectado.";
        return false;
    }

    // Inicia uma transação.
    if (!banco.transaction())
    {
        qDebug() << "Erro ao iniciar transação:";
        qDebug() << banco.lastError().text();

        return false;
    }

    // Guarda o ID que será utilizado no banco.
    qint64 idBanco = ocorrencia.getId();

    // Função auxiliar para desfazer a operação em caso de erro.
    auto abortar = [this]()
    {
        banco.rollback();
        return false;
    };

    // -------------------------------------------------
    // 1. INSERIR OU ATUALIZAR OS DADOS GERAIS
    // -------------------------------------------------

    auto vincularDados = [&ocorrencia](QSqlQuery& consulta)
    {
        consulta.bindValue(
            ":numero_nf",
            ocorrencia.getNumeroNF()
            );

        consulta.bindValue(
            ":origem",
            ocorrencia.getOrigem()
            );

        consulta.bindValue(
            ":tipo",
            static_cast<int>(ocorrencia.getTipo())
            );

        consulta.bindValue(
            ":destino",
            ocorrencia.getDestino()
            );

        consulta.bindValue(
            ":data",
            ocorrencia.getData().toString("yyyy-MM-dd")
            );

        consulta.bindValue(
            ":status",
            ocorrencia.getStatus()
            );

        consulta.bindValue(
            ":orientacao",
            static_cast<int>(ocorrencia.getOrientacaoOrigem())
            );

        consulta.bindValue(
            ":observacao",
            ocorrencia.getObservacaoSolicitacaoBusca()
            );
    };

    if (idBanco <= 0)
    {
        // A ocorrência ainda não possui ID.
        // Portanto, será inserida como um novo registro.

        QSqlQuery inserir(banco);

        inserir.prepare(R"(
            INSERT INTO ocorrencias
            (
                numero_nf,
                origem,
                tipo,
                destino,
                data_ocorrencia,
                status,
                orientacao_origem,
                observacao_solicitacao_busca
            )
            VALUES
            (
                :numero_nf,
                :origem,
                :tipo,
                :destino,
                :data,
                :status,
                :orientacao,
                :observacao
            )
        )");

        vincularDados(inserir);

        if (!inserir.exec())
        {
            qDebug() << "Erro ao inserir ocorrência:";
            qDebug() << inserir.lastError().text();

            return abortar();
        }

        idBanco = inserir.lastInsertId().toLongLong();

        if (idBanco <= 0)
        {
            qDebug() << "Não foi possível recuperar o ID gerado.";

            return abortar();
        }
    }
    else
    {
        // A ocorrência já possui ID.
        // Primeiro verificamos se ela existe no banco.

        QSqlQuery verificar(banco);

        verificar.prepare(R"(
            SELECT id
            FROM ocorrencias
            WHERE id = :id
        )");

        verificar.bindValue(":id", idBanco);

        if (!verificar.exec())
        {
            qDebug() << "Erro ao verificar ocorrência:";
            qDebug() << verificar.lastError().text();

            return abortar();
        }

        if (!verificar.next())
        {
            qDebug() << "Ocorrência não encontrada no banco.";

            return abortar();
        }

        // Atualiza os dados gerais da ocorrência.

        QSqlQuery atualizar(banco);

        atualizar.prepare(R"(
            UPDATE ocorrencias
            SET
                numero_nf = :numero_nf,
                origem = :origem,
                tipo = :tipo,
                destino = :destino,
                data_ocorrencia = :data,
                status = :status,
                orientacao_origem = :orientacao,
                observacao_solicitacao_busca = :observacao

            WHERE id = :id
        )");

        vincularDados(atualizar);

        atualizar.bindValue(":id", idBanco);

        if (!atualizar.exec())
        {
            qDebug() << "Erro ao atualizar ocorrência:";
            qDebug() << atualizar.lastError().text();

            return abortar();
        }
    }

    // -------------------------------------------------
    // 2. REMOVER OS REGISTROS RELACIONADOS ANTERIORES
    // -------------------------------------------------

    // Vamos substituir os itens e buscas pelos dados
    // que atualmente existem no objeto Ocorrencia.

    const QStringList tabelasRelacionadas = {
        "itens_avariados",
        "itens_extraviados",
        "buscas_filiais"
    };

    for (const QString& tabela : tabelasRelacionadas)
    {
        QSqlQuery remover(banco);

        remover.prepare(
            QString(
                "DELETE FROM %1 WHERE ocorrencia_id = :id"
                ).arg(tabela)
            );

        remover.bindValue(":id", idBanco);

        if (!remover.exec())
        {
            qDebug() << "Erro ao remover dados anteriores:";
            qDebug() << remover.lastError().text();

            return abortar();
        }
    }

    // -------------------------------------------------
    // 3. SALVAR OS ITENS AVARIADOS
    // -------------------------------------------------

    for (const ItemAvariado& item : ocorrencia.getItensAvariados())
    {
        QSqlQuery inserirItem(banco);

        inserirItem.prepare(R"(
            INSERT INTO itens_avariados
            (
                ocorrencia_id,
                descricao,
                quantidade_avariada,
                valor_unitario_centavos
            )
            VALUES
            (
                :ocorrencia_id,
                :descricao,
                :quantidade,
                :valor
            )
        )");

        inserirItem.bindValue(":ocorrencia_id", idBanco);
        inserirItem.bindValue(":descricao", item.getDescricao());

        inserirItem.bindValue(
            ":quantidade",
            item.getQuantidadeAvariada()
            );

        inserirItem.bindValue(
            ":valor",
            item.getValorUnitarioCentavos()
            );

        if (!inserirItem.exec())
        {
            qDebug() << "Erro ao inserir item avariado:";
            qDebug() << inserirItem.lastError().text();

            return abortar();
        }
    }

    // -------------------------------------------------
    // 4. SALVAR OS ITENS EXTRAVIADOS
    // -------------------------------------------------

    for (const ItemExtraviado& item : ocorrencia.getItensExtraviados())
    {
        QSqlQuery inserirItem(banco);

        inserirItem.prepare(R"(
            INSERT INTO itens_extraviados
            (
                ocorrencia_id,
                descricao,
                quantidade_volumes,
                valor_declarado_centavos
            )
            VALUES
            (
                :ocorrencia_id,
                :descricao,
                :quantidade,
                :valor
            )
        )");

        inserirItem.bindValue(":ocorrencia_id", idBanco);
        inserirItem.bindValue(":descricao", item.getDescricao());

        inserirItem.bindValue(
            ":quantidade",
            item.getQuantidadeVolumes()
            );

        inserirItem.bindValue(
            ":valor",
            item.getValorDeclaradoCentavos()
            );

        if (!inserirItem.exec())
        {
            qDebug() << "Erro ao inserir item extraviado:";
            qDebug() << inserirItem.lastError().text();

            return abortar();
        }
    }

    // -------------------------------------------------
    // 5. SALVAR AS BUSCAS POR FILIAL
    // -------------------------------------------------

    for (const BuscaFilial& busca : ocorrencia.getBuscasFiliais())
    {
        QSqlQuery inserirBusca(banco);

        inserirBusca.prepare(R"(
            INSERT INTO buscas_filiais
            (
                ocorrencia_id,
                filial,
                status,
                data_resposta,
                observacao
            )
            VALUES
            (
                :ocorrencia_id,
                :filial,
                :status,
                :data_resposta,
                :observacao
            )
        )");

        inserirBusca.bindValue(":ocorrencia_id", idBanco);
        inserirBusca.bindValue(":filial", busca.getFilial());

        inserirBusca.bindValue(
            ":status",
            static_cast<int>(busca.getStatus())
            );

        // A data pode estar vazia quando a filial ainda
        // não respondeu à solicitação.

        QVariant dataResposta;

        if (busca.getDataResposta().isValid())
        {
            dataResposta = busca.getDataResposta().toString("yyyy-MM-dd");
        }
        else
        {
            dataResposta = QVariant(QMetaType::fromType<QString>());
        }

        inserirBusca.bindValue(":data_resposta", dataResposta);

        QString observacao = busca.getObservacao();

        if (observacao.isNull())
        {
            observacao = QStringLiteral("");
        }

        inserirBusca.bindValue(":observacao", observacao);

        if (!inserirBusca.exec())
        {
            qDebug() << "Erro ao inserir busca da filial:";
            qDebug() << inserirBusca.lastError().text();

            return abortar();
        }
    }

    // -------------------------------------------------
    // 6. CONFIRMAR A TRANSAÇÃO
    // -------------------------------------------------

    if (!banco.commit())
    {
        qDebug() << "Erro ao confirmar gravação:";
        qDebug() << banco.lastError().text();

        banco.rollback();

        return false;
    }

    // Somente depois da gravação bem-sucedida
    // atualizamos o ID do objeto C++.

    if (ocorrencia.getId() <= 0)
    {
        ocorrencia.setId(idBanco);
    }

    qDebug() << "Ocorrência salva com sucesso!";
    qDebug() << "ID:" << idBanco;

    return true;
}

// =====================================================
// INSERIR OCORRÊNCIAS DE TESTE ATRAVÉS DAS CLASSES C++
// =====================================================

bool BancoDeDados::inserirOcorrenciaTeste()
{
    if (!estaConectado())
    {
        qDebug() << "Banco não conectado.";

        return false;
    }

    // Procura o ID de uma ocorrência de teste existente.
    // Se não existir, retorna zero.

    auto recuperarIdTeste = [this](const QString& numeroNF) -> qint64
    {
        QSqlQuery consulta(banco);

        consulta.prepare(R"(
            SELECT id
            FROM ocorrencias
            WHERE numero_nf = :numero_nf
        )");

        consulta.bindValue(":numero_nf", numeroNF);

        if (!consulta.exec())
        {
            qDebug() << "Erro ao procurar teste:";
            qDebug() << consulta.lastError().text();

            return -1;
        }

        if (consulta.next())
        {
            return consulta.value(0).toLongLong();
        }

        return 0;
    };


    // =================================================
    // TESTE 1: AVARIA
    // =================================================

    Ocorrencia avaria;

    qint64 idAvaria = recuperarIdTeste("TESTE_SQL_001");

    if (idAvaria < 0)
        return false;

    if (idAvaria > 0)
        avaria.setId(idAvaria);

    avaria.setNumeroNF("TESTE_SQL_001");
    avaria.setOrigem("Joinville");
    avaria.setTipo(TipoOcorrencia::Avaria);
    avaria.setDestino("Curitiba");
    avaria.setData(QDate::currentDate());

    avaria.setOrientacaoOrigem(
        OrientacaoOrigem::NaoInformada
        );

    ItemAvariado itemAvariado;

    itemAvariado.setDescricao("Televisor de teste");
    itemAvariado.setQuantidadeAvariada(1);
    itemAvariado.setValorUnitarioCentavos(150000);

    avaria.adicionarItemAvariado(itemAvariado);

    if (!salvarOcorrencia(avaria))
    {
        qDebug() << "Falha ao salvar teste de avaria.";

        return false;
    }


    // =================================================
    // TESTE 2: EXTRAVIO
    // =================================================

    Ocorrencia extravio;

    qint64 idExtravio = recuperarIdTeste("TESTE_SQL_002");

    if (idExtravio < 0)
        return false;

    if (idExtravio > 0)
        extravio.setId(idExtravio);

    extravio.setNumeroNF("TESTE_SQL_002");
    extravio.setOrigem("Blumenau");
    extravio.setTipo(TipoOcorrencia::Extravio);
    extravio.setDestino("Curitiba");
    extravio.setData(QDate::currentDate());

    ItemExtraviado itemExtraviado;

    itemExtraviado.setDescricao("Caixa de teste");
    itemExtraviado.setQuantidadeVolumes(2);
    itemExtraviado.setValorDeclaradoCentavos(250000);

    extravio.adicionarItemExtraviado(itemExtraviado);

    // Cria uma solicitação de busca para Curitiba.

    BuscaFilial busca("Curitiba");

    extravio.adicionarBuscaFilial(busca);

    if (!salvarOcorrencia(extravio))
    {
        qDebug() << "Falha ao salvar teste de extravio.";

        return false;
    }

    qDebug() << "Testes de gravação concluídos.";

    return true;
}
// =====================================================
// CONSULTAR OCORRÊNCIAS E QUANTIDADE DE REGISTROS
// RELACIONADOS
// =====================================================

bool BancoDeDados::consultarOcorrencias()
{
    if (!estaConectado())
    {
        qDebug() << "Banco não conectado.";

        return false;
    }

    QSqlQuery consulta(banco);

    QString sql = R"(
        SELECT
            id,
            numero_nf,
            origem,
            tipo,
            destino,
            data_ocorrencia,
            status,
            orientacao_origem,

            (
                SELECT COUNT(*)
                FROM itens_avariados
                WHERE ocorrencia_id = ocorrencias.id
            ),

            (
                SELECT COUNT(*)
                FROM itens_extraviados
                WHERE ocorrencia_id = ocorrencias.id
            ),

            (
                SELECT COUNT(*)
                FROM buscas_filiais
                WHERE ocorrencia_id = ocorrencias.id
            )

        FROM ocorrencias

        ORDER BY id
    )";

    if (!consulta.exec(sql))
    {
        qDebug() << "Erro ao consultar ocorrências:";
        qDebug() << consulta.lastError().text();

        return false;
    }

    qDebug() << "================================";
    qDebug() << "OCORRÊNCIAS ARMAZENADAS";
    qDebug() << "================================";

    int quantidade = 0;

    while (consulta.next())
    {
        qDebug() << "ID:"
                 << consulta.value(0).toLongLong();

        qDebug() << "Nota fiscal:"
                 << consulta.value(1).toString();

        qDebug() << "Origem:"
                 << consulta.value(2).toString();

        qDebug() << "Tipo:"
                 << consulta.value(3).toInt();

        qDebug() << "Destino:"
                 << consulta.value(4).toString();

        qDebug() << "Data:"
                 << consulta.value(5).toString();

        qDebug() << "Status:"
                 << consulta.value(6).toString();

        qDebug() << "Orientação:"
                 << consulta.value(7).toInt();

        qDebug() << "Quantidade de itens avariados:"
                 << consulta.value(8).toInt();

        qDebug() << "Quantidade de itens extraviados:"
                 << consulta.value(9).toInt();

        qDebug() << "Quantidade de buscas:"
                 << consulta.value(10).toInt();

        qDebug() << "--------------------------------";

        ++quantidade;
    }

    qDebug() << "Total de ocorrências:" << quantidade;
    qDebug() << "================================";

    return true;
}


// =====================================================
// CARREGAR OCORRÊNCIAS E SEUS DADOS RELACIONADOS
// =====================================================

bool BancoDeDados::carregarOcorrencias(
    QList<Ocorrencia>& ocorrencias
    )
{
    if (!estaConectado())
    {
        qDebug() << "Banco não conectado.";
        return false;
    }

    QList<Ocorrencia> carregadas;

    // 1. Consultar os dados principais das ocorrências.

    QSqlQuery consulta(banco);

    consulta.prepare(R"(
        SELECT
            id,
            numero_nf,
            origem,
            tipo,
            destino,
            data_ocorrencia,
            status,
            orientacao_origem,
            observacao_solicitacao_busca
        FROM ocorrencias
        ORDER BY id
    )");

    if (!consulta.exec())
    {
        qDebug() << "Erro ao consultar ocorrências:";
        qDebug() << consulta.lastError().text();
        return false;
    }

    while (consulta.next())
    {
        qint64 id = consulta.value("id").toLongLong();

        int tipoBanco = consulta.value("tipo").toInt();
        int orientacaoBanco =
            consulta.value("orientacao_origem").toInt();

        if (tipoBanco < 0 || tipoBanco > 2 ||
            orientacaoBanco < 0 || orientacaoBanco > 3)
        {
            qDebug() << "Enumeração inválida na ocorrência:" << id;
            return false;
        }

        QDate data = QDate::fromString(
            consulta.value("data_ocorrencia").toString(),
            "yyyy-MM-dd"
            );

        if (!data.isValid())
        {
            qDebug() << "Data inválida na ocorrência:" << id;
            return false;
        }

        // 2. Reconstruir o objeto principal.

        Ocorrencia ocorrencia;

        ocorrencia.setId(id);
        ocorrencia.setNumeroNF(
            consulta.value("numero_nf").toString()
            );
        ocorrencia.setOrigem(
            consulta.value("origem").toString()
            );
        ocorrencia.setTipo(
            static_cast<TipoOcorrencia>(tipoBanco)
            );
        ocorrencia.setDestino(
            consulta.value("destino").toString()
            );
        ocorrencia.setData(data);
        ocorrencia.setOrientacaoOrigem(
            static_cast<OrientacaoOrigem>(orientacaoBanco)
            );
        ocorrencia.setObservacaoSolicitacaoBusca(
            consulta.value("observacao_solicitacao_busca").toString()
            );

        QString statusSalvo =
            consulta.value("status").toString();

        // 3. Recuperar os itens avariados.

        QSqlQuery consultaAvariados(banco);

        consultaAvariados.prepare(R"(
            SELECT
                descricao,
                quantidade_avariada,
                valor_unitario_centavos
            FROM itens_avariados
            WHERE ocorrencia_id = :id
        )");

        consultaAvariados.bindValue(":id", id);

        if (!consultaAvariados.exec())
        {
            qDebug() << "Erro ao carregar itens avariados:";
            qDebug() << consultaAvariados.lastError().text();
            return false;
        }

        while (consultaAvariados.next())
        {
            ItemAvariado item;

            item.setDescricao(
                consultaAvariados.value("descricao").toString()
                );

            item.setQuantidadeAvariada(
                consultaAvariados.value("quantidade_avariada").toInt()
                );

            item.setValorUnitarioCentavos(
                consultaAvariados.value("valor_unitario_centavos").toLongLong()
                );

            ocorrencia.adicionarItemAvariado(item);
        }

        // 4. Recuperar os itens extraviados.

        QSqlQuery consultaExtraviados(banco);

        consultaExtraviados.prepare(R"(
            SELECT
                descricao,
                quantidade_volumes,
                valor_declarado_centavos
            FROM itens_extraviados
            WHERE ocorrencia_id = :id
        )");

        consultaExtraviados.bindValue(":id", id);

        if (!consultaExtraviados.exec())
        {
            qDebug() << "Erro ao carregar itens extraviados:";
            qDebug() << consultaExtraviados.lastError().text();
            return false;
        }

        while (consultaExtraviados.next())
        {
            ItemExtraviado item;

            item.setDescricao(
                consultaExtraviados.value("descricao").toString()
                );

            item.setQuantidadeVolumes(
                consultaExtraviados.value("quantidade_volumes").toInt()
                );

            item.setValorDeclaradoCentavos(
                consultaExtraviados.value("valor_declarado_centavos").toLongLong()
                );

            ocorrencia.adicionarItemExtraviado(item);
        }

        // 5. Recuperar as buscas por filial.

        QSqlQuery consultaBuscas(banco);

        consultaBuscas.prepare(R"(
            SELECT
                filial,
                status,
                data_resposta,
                observacao
            FROM buscas_filiais
            WHERE ocorrencia_id = :id
        )");

        consultaBuscas.bindValue(":id", id);

        if (!consultaBuscas.exec())
        {
            qDebug() << "Erro ao carregar buscas:";
            qDebug() << consultaBuscas.lastError().text();
            return false;
        }

        while (consultaBuscas.next())
        {
            int statusBuscaBanco =
                consultaBuscas.value("status").toInt();

            if (statusBuscaBanco < 0 || statusBuscaBanco > 2)
            {
                qDebug() << "Status de busca inválido.";
                return false;
            }

            QDate dataResposta;

            QString textoData =
                consultaBuscas.value("data_resposta").toString();

            if (!textoData.isEmpty())
            {
                dataResposta = QDate::fromString(
                    textoData,
                    "yyyy-MM-dd"
                    );

                if (!dataResposta.isValid())
                {
                    qDebug() << "Data de resposta inválida.";
                    return false;
                }
            }

            StatusBusca statusBusca =
                static_cast<StatusBusca>(statusBuscaBanco);

            if (statusBusca != StatusBusca::AguardandoResposta &&
                !dataResposta.isValid())
            {
                qDebug() << "Busca respondida sem data de resposta.";
                return false;
            }

            BuscaFilial busca(
                consultaBuscas.value("filial").toString()
                );

            busca.restaurarEstado(
                statusBusca,
                dataResposta,
                consultaBuscas.value("observacao").toString()
                );

            if (!ocorrencia.adicionarBuscaFilial(busca))
            {
                qDebug() << "Não foi possível adicionar a busca:";
                qDebug() << busca.getFilial();
                return false;
            }
        }

        // Restaurar o status exatamente como estava salvo.
        ocorrencia.setStatus(statusSalvo);

        // Adicionar a ocorrência reconstruída à lista temporária.
        carregadas.append(ocorrencia);
    }

    // Só altera a lista de destino quando tudo foi carregado.
    ocorrencias = carregadas;

    qDebug() << "Ocorrências carregadas:" << ocorrencias.size();

    return true;
}

// =====================================================
// EXCLUIR OCORRÊNCIA
// =====================================================

bool BancoDeDados::excluirOcorrencia(qint64 id)
{
    // Verificar conexão.

    if (!estaConectado())
    {
        qDebug() << "Banco não conectado.";
        return false;
    }

    // Validar ID.

    if (id <= 0)
    {
        qDebug() << "ID inválido:" << id;
        return false;
    }

    // Iniciar transação.

    if (!banco.transaction())
    {
        qDebug() << "Erro ao iniciar transação:";
        qDebug() << banco.lastError().text();

        return false;
    }

    // Verificar se a ocorrência existe.

    {
        QSqlQuery verificar(banco);

        verificar.prepare(R"(
            SELECT id
            FROM ocorrencias
            WHERE id = :id
        )");

        verificar.bindValue(":id", id);

        if (!verificar.exec())
        {
            qDebug() << "Erro ao verificar ocorrência:";
            qDebug() << verificar.lastError().text();

            banco.rollback();
            return false;
        }

        if (!verificar.next())
        {
            qDebug() << "Ocorrência não encontrada:" << id;

            banco.rollback();
            return false;
        }
    }

    // Executar exclusão.

    QSqlQuery excluir(banco);

    excluir.prepare(R"(
        DELETE FROM ocorrencias
        WHERE id = :id
    )");

    excluir.bindValue(":id", id);

    if (!excluir.exec())
    {
        qDebug() << "Erro ao excluir ocorrência:";
        qDebug() << excluir.lastError().text();

        banco.rollback();
        return false;
    }

    if (excluir.numRowsAffected() != 1)
    {
        qDebug() << "A exclusão não afetou exatamente um registro.";

        banco.rollback();
        return false;
    }

    excluir.finish();

    // Confirmar operação.

    if (!banco.commit())
    {
        qDebug() << "Erro ao confirmar exclusão:";
        qDebug() << banco.lastError().text();

        banco.rollback();
        return false;
    }

    qDebug() << "Ocorrência excluída com sucesso!";
    qDebug() << "ID:" << id;

    return true;
}
// =====================================================
// TABELA: FILIAIS
// =====================================================

bool BancoDeDados::criarTabelaFiliais()
{
    QSqlQuery consultaExistencia(banco);

    if (!consultaExistencia.exec(
            "SELECT name FROM sqlite_master "
            "WHERE type = 'table' AND name = 'filiais'"
            ))
    {
        qDebug() << "Erro ao verificar tabela filiais:";
        qDebug() << consultaExistencia.lastError().text();
        return false;
    }

    const bool tabelaJaExistia = consultaExistencia.next();

    consultaExistencia.finish();

    QSqlQuery criarTabela(banco);

    if (!criarTabela.exec(
            "CREATE TABLE IF NOT EXISTS filiais ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "nome TEXT NOT NULL COLLATE NOCASE UNIQUE"
            ")"
            ))
    {
        qDebug() << "Erro ao criar tabela filiais:";
        qDebug() << criarTabela.lastError().text();
        return false;
    }

    // Cadastra as filiais iniciais somente na primeira criação.

    if (!tabelaJaExistia)
    {
        const QStringList filiaisIniciais = {
            "Joinville",
            "Curitiba",
            "Blumenau"
        };

        QSqlQuery inserir(banco);

        inserir.prepare(
            "INSERT INTO filiais (nome) VALUES (:nome)"
            );

        for (const QString& filial : filiaisIniciais)
        {
            inserir.bindValue(":nome", filial);

            if (!inserir.exec())
            {
                qDebug() << "Erro ao inserir filial inicial:";
                qDebug() << filial;
                qDebug() << inserir.lastError().text();

                return false;
            }
        }
    }

    return true;
}


// =====================================================
// CARREGAR FILIAIS
// =====================================================

bool BancoDeDados::carregarFiliais(QStringList& filiais)
{
    filiais.clear();

    if (!banco.isOpen())
    {
        qDebug() << "Banco não conectado.";
        return false;
    }

    QSqlQuery consulta(banco);

    if (!consulta.exec(
            "SELECT nome FROM filiais "
            "ORDER BY nome COLLATE NOCASE"
            ))
    {
        qDebug() << "Erro ao carregar filiais:";
        qDebug() << consulta.lastError().text();
        return false;
    }

    while (consulta.next())
    {
        filiais.append(consulta.value(0).toString());
    }

    return true;
}


// =====================================================
// ADICIONAR FILIAL
// =====================================================

bool BancoDeDados::adicionarFilial(const QString& nome)
{
    const QString nomeLimpo = nome.trimmed();

    if (!banco.isOpen() || nomeLimpo.isEmpty())
    {
        return false;
    }

    QSqlQuery consulta(banco);

    consulta.prepare(
        "INSERT INTO filiais (nome) VALUES (:nome)"
        );

    consulta.bindValue(":nome", nomeLimpo);

    if (!consulta.exec())
    {
        qDebug() << "Erro ao adicionar filial:";
        qDebug() << consulta.lastError().text();
        return false;
    }

    return true;
}


// =====================================================
// RENOMEAR FILIAL
// =====================================================

bool BancoDeDados::renomearFilial(
    const QString& nomeAtual,
    const QString& novoNome
    )
{
    const QString atual = nomeAtual.trimmed();
    const QString novo = novoNome.trimmed();

    if (!banco.isOpen() || atual.isEmpty() || novo.isEmpty())
    {
        return false;
    }

    QSqlQuery consulta(banco);

    consulta.prepare(
        "UPDATE filiais "
        "SET nome = :novo "
        "WHERE nome = :atual"
        );

    consulta.bindValue(":novo", novo);
    consulta.bindValue(":atual", atual);

    if (!consulta.exec())
    {
        qDebug() << "Erro ao renomear filial:";
        qDebug() << consulta.lastError().text();
        return false;
    }

    return consulta.numRowsAffected() > 0;
}


// =====================================================
// EXCLUIR FILIAL
// =====================================================

bool BancoDeDados::excluirFilial(const QString& nome)
{
    const QString nomeLimpo = nome.trimmed();

    if (!banco.isOpen() || nomeLimpo.isEmpty())
    {
        return false;
    }

    QSqlQuery consulta(banco);

    consulta.prepare(
        "DELETE FROM filiais WHERE nome = :nome"
        );

    consulta.bindValue(":nome", nomeLimpo);

    if (!consulta.exec())
    {
        qDebug() << "Erro ao excluir filial:";
        qDebug() << consulta.lastError().text();
        return false;
    }

    return consulta.numRowsAffected() > 0;
}


// =====================================================
// CAMINHO DO BANCO DE DADOS
// =====================================================

QString BancoDeDados::caminhoBancoDados() const
{
    return caminhoArquivo;
}