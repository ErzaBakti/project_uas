#include "tambahkaryadialog.h"
#include "ui_tambahkaryadialog.h"

#include <QColor>
#include <QMessageBox>
#include <QPalette>

TambahKaryaDialog::TambahKaryaDialog(DataManager *manager, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TambahKaryaDialog)
    , dataManager(manager)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

    QPalette pal = ui->bodyTambahKarya->palette();
    pal.setColor(QPalette::PlaceholderText, QColor("#7D6B4B"));
    ui->bodyTambahKarya->setPalette(pal);

    connect(ui->btnSimpan, &QPushButton::clicked, this, &TambahKaryaDialog::aksiSimpan);
    connect(ui->btnBatal, &QPushButton::clicked, this, &QDialog::reject);
}

TambahKaryaDialog::~TambahKaryaDialog()
{
    delete ui;
}

void TambahKaryaDialog::aksiSimpan()
{
    Karya dataBaru;
    dataBaru.jenis = ui->comboJenis->currentText().toStdString();
    dataBaru.judul = ui->inputJudul->text().toStdString();
    dataBaru.kreator = ui->inputKreator->text().toStdString();
    dataBaru.penerbit = ui->inputPenerbit->text().toStdString();
    dataBaru.tahunTerbit = ui->spinTahun->value();

    if (!dataManager->tambahKarya(dataBaru)) {
        QMessageBox::warning(this, "Input Tidak Valid",
                             "Judul dan Penulis/Sutradara tidak boleh kosong.");
        return;
    }

    QMessageBox::information(this, "Berhasil", "Karya baru berhasil ditambahkan ke katalog.");
    accept();
}
