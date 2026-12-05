#ifndef BUSCAFILIAL_H
#define BUSCAFILIAL_H

#include <QString>
#include <QDate>

enum class StatusBusca
{
    AguardandoResposta,
    Localizado,
    NaoLocalizado
};

class BuscaFilial
{
public:
    explicit BuscaFilial(const QString& filial);

    QString getFilial() const;
    StatusBusca getStatus() const;
    QString getStatusDescricao() const;
    QString getObservacao() const;
    QDate getDataResposta() const;

    bool registrarResposta(
        StatusBusca resultado,
        const QString& observacao
        );

    // Restaura os dados exatamente como estavam armazenados.
    void restaurarEstado(
        StatusBusca status,
        const QDate& dataResposta,
        const QString& observacao
        );

private:
    QString filial;
    StatusBusca status;
    QString observacao;
    QDate dataResposta;
};

#endif // BUSCAFILIAL_H