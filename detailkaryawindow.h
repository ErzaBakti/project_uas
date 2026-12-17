#pragma once

#include <QDialog>
#include "datamanager.h"

namespace Ui {
class DetailKaryaWindow;
}

class DetailKaryaWindow : public QDialog
{
    Q_OBJECT

public:
    explicit DetailKaryaWindow(DataManager *manager, int idKarya, QWidget *parent = nullptr);
    ~DetailKaryaWindow();

private slots:
    void aksiTulisUlasan();
    void aksiEditUlasan();
    void aksiHapusUlasan();
    void saatUlasanDipilih();

private:
    Ui::DetailKaryaWindow *ui;
    DataManager *dataManager;
    int idKaryaAktif;

    void muatDetailDanUlasan();
    void muatPilihanKelompok();
};

