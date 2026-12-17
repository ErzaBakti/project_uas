#pragma once

#include <QDialog>
#include "datamanager.h"

namespace Ui {
class TambahKaryaDialog;
}

class TambahKaryaDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TambahKaryaDialog(DataManager *manager, QWidget *parent = nullptr);
    ~TambahKaryaDialog();

private slots:
    void aksiSimpan();

private:
    Ui::TambahKaryaDialog *ui;
    DataManager *dataManager;
};
