#pragma once

#include <QDialog>
#include "datamanager.h"

class QResizeEvent;

namespace Ui {
class KelompokWindow;
}

class KelompokWindow : public QDialog
{
    Q_OBJECT

public:
    explicit KelompokWindow(DataManager *manager, QWidget *parent = nullptr);
    ~KelompokWindow();

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void saatKelompokDipilih();
    void aksiBuatKelompok();

private:
    Ui::KelompokWindow *ui;
    DataManager *dataManager;

    void muatDaftarKelompok();
};
