#include "detailkaryawindow.h"
#include "ui_detailkaryawindow.h"

#include <QColor>
#include <QListView>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPalette>

DetailKaryaWindow::DetailKaryaWindow(DataManager *manager, int idKarya, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DetailKaryaWindow)
    , dataManager(manager)
    , idKaryaAktif(idKarya)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

    ui->listUlasan->setAlternatingRowColors(true);
    ui->listUlasan->setSpacing(10);
    ui->listUlasan->setWordWrap(true);
    ui->listUlasan->setResizeMode(QListView::Adjust);
    ui->listUlasan->setTextElideMode(Qt::ElideNone);
    ui->listUlasan->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    QPalette listPal = ui->listUlasan->palette();
    listPal.setColor(QPalette::Text, QColor("#0F1E3D"));
    listPal.setColor(QPalette::HighlightedText, QColor("#0F1E3D"));
    ui->listUlasan->setPalette(listPal);

    connect(ui->btnTulisUlasan, &QPushButton::clicked, this, &DetailKaryaWindow::aksiTulisUlasan);
    connect(ui->btnEditUlasan, &QPushButton::clicked, this, &DetailKaryaWindow::aksiEditUlasan);
    connect(ui->btnHapusUlasan, &QPushButton::clicked, this, &DetailKaryaWindow::aksiHapusUlasan);
    connect(ui->btnKembali, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->listUlasan, &QListWidget::itemClicked, this, &DetailKaryaWindow::saatUlasanDipilih);

    muatPilihanKelompok();
    muatDetailDanUlasan();
}

DetailKaryaWindow::~DetailKaryaWindow()
{
    delete ui;
}

void DetailKaryaWindow::muatPilihanKelompok()
{
    ui->comboKelompok->clear();
    for (const auto &klp : dataManager->getDaftarKelompok()) {
        ui->comboKelompok->addItem(QString::fromStdString(klp.namaKelompok));
    }
    if (ui->comboKelompok->count() == 0) {
        ui->comboKelompok->addItem("Favorit");
    }
}

void DetailKaryaWindow::muatDetailDanUlasan()
{
    const Karya *k = dataManager->cariKaryaById(idKaryaAktif);
    if (k) {
        ui->labelJudul->setText(
            QString("<b>%1 [%2]</b>")
                .arg(QString::fromStdString(k->judul))
                .arg(QString::fromStdString(k->jenis))
        );
        ui->labelMetadata->setText(
            QString("Kreator: %1  |  Penerbit: %2  |  Tahun: %3")
                .arg(QString::fromStdString(k->kreator))
                .arg(QString::fromStdString(k->penerbit))
                .arg(k->tahunTerbit)
        );
    }

    auto ulasanList = dataManager->getUlasanByKarya(idKaryaAktif);
    double rata = dataManager->hitungRataRataRating(idKaryaAktif);
    ui->labelRating->setText(
        QString("Rata-rata Rating: %1 / 5.0 (dari %2 ulasan)")
            .arg(QString::number(rata, 'f', 1))
            .arg(ulasanList.size())
    );

    ui->listUlasan->clear();
    for (const auto &u : ulasanList) {
        QString teks = QString("%1  |  Rating: %2/5  |  Kelompok: [%3]\n\"%4\"")
                           .arg(QString::fromStdString(u.namaPengguna))
                           .arg(u.rating)
                           .arg(QString::fromStdString(u.namaKelompok))
                           .arg(QString::fromStdString(u.teksUlasan));
        auto *item = new QListWidgetItem(teks, ui->listUlasan);
        item->setData(Qt::UserRole, u.idUlasan);
        item->setForeground(QColor("#0F1E3D"));
    }
}

void DetailKaryaWindow::saatUlasanDipilih()
{
    auto *item = ui->listUlasan->currentItem();
    if (!item) return;

    int idUlasan = item->data(Qt::UserRole).toInt();
    for (const auto &u : dataManager->getUlasanByKarya(idKaryaAktif)) {
        if (u.idUlasan == idUlasan) {
            ui->inputNamaPengguna->setText(QString::fromStdString(u.namaPengguna));
            ui->spinRating->setValue(u.rating);
            ui->inputTeksUlasan->setPlainText(QString::fromStdString(u.teksUlasan));
            int idx = ui->comboKelompok->findText(QString::fromStdString(u.namaKelompok));
            if (idx >= 0) ui->comboKelompok->setCurrentIndex(idx);
            break;
        }
    }
}

void DetailKaryaWindow::aksiTulisUlasan()
{
    Ulasan baru;
    baru.idKarya = idKaryaAktif;
    baru.namaPengguna = ui->inputNamaPengguna->text().toStdString();
    baru.rating = ui->spinRating->value();
    baru.namaKelompok = ui->comboKelompok->currentText().toStdString();
    baru.teksUlasan = ui->inputTeksUlasan->toPlainText().toStdString();

    if (!dataManager->simpanUlasan(baru)) {
        QMessageBox::warning(this, "Validasi", "Nama pengguna dan teks ulasan wajib diisi.");
        return;
    }

    ui->inputTeksUlasan->clear();
    muatDetailDanUlasan();
}

void DetailKaryaWindow::aksiEditUlasan()
{
    auto *item = ui->listUlasan->currentItem();
    if (!item) {
        QMessageBox::warning(this, "Pilih Ulasan", "Klik salah satu ulasan di daftar untuk diedit.");
        return;
    }

    int idUlasan = item->data(Qt::UserRole).toInt();
    Ulasan revisi;
    revisi.namaPengguna = ui->inputNamaPengguna->text().toStdString();
    revisi.rating = ui->spinRating->value();
    revisi.namaKelompok = ui->comboKelompok->currentText().toStdString();
    revisi.teksUlasan = ui->inputTeksUlasan->toPlainText().toStdString();

    if (!dataManager->editHapusUlasan(idUlasan, "edit", revisi)) {
        QMessageBox::warning(this, "Gagal Edit", "Pastikan teks ulasan tidak kosong.");
        return;
    }

    muatDetailDanUlasan();
}

void DetailKaryaWindow::aksiHapusUlasan()
{
    auto *item = ui->listUlasan->currentItem();
    if (!item) {
        QMessageBox::warning(this, "Pilih Ulasan", "Klik salah satu ulasan di daftar untuk dihapus.");
        return;
    }

    auto jawab = QMessageBox::question(this, "Konfirmasi Hapus",
                                       "Yakin ingin menghapus ulasan terpilih?");
    if (jawab != QMessageBox::Yes) return;

    int idUlasan = item->data(Qt::UserRole).toInt();
    dataManager->editHapusUlasan(idUlasan, "hapus", {});
    ui->inputTeksUlasan->clear();
    muatDetailDanUlasan();
}
