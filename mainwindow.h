#pragma once

#include <QMainWindow>
#include <vector>
#include "datamanager.h"

class QCloseEvent;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void aksiCari();
    void saatFilterBerubah();
    void aksiTambahKarya();
    void aksiLihatDetail();
    void aksiKelompokKurasi();
    void aksiKeluar();

private:
    Ui::MainWindow *ui;
    DataManager dataManager;

    void terapkanPencarian(bool tampilkanPesanKosong);
    void tampilkanTabelKatalog(const std::vector<Karya> &daftar);
};
