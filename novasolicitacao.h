#ifndef NOVASOLICITACAO_H
#define NOVASOLICITACAO_H

#include <QDialog>
#include <QStringList>

#include "ocorrencia.h"

namespace Ui {
class NovaSolicitacao;
}

class NovaSolicitacao : public QDialog
{
    Q_OBJECT

public:
    explicit NovaSolicitacao(
        const QStringList& filiais,
        QWidget *parent = nullptr
        );

    ~NovaSolicitacao();

    Ocorrencia obterOcorrencia() const;

private:
    Ui::NovaSolicitacao *ui;

    void salvar();
};

#endif // NOVASOLICITACAO_H