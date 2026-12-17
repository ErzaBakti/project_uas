#include "kelompokwindow.h"
#include "ui_kelompokwindow.h"

#include <QColor>
#include <QHeaderView>
#include <QListView>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPalette>
#include <QResizeEvent>
#include <QTableWidgetItem>

KelompokWindow::KelompokWindow(DataManager *manager, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::KelompokWindow)
    , dataManager(manager)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

    ui->listKelompok->setWordWrap(true);
    ui->listKelompok->setResizeMode(QListView::Adjust);
    ui->listKelompok->setTextElideMode(Qt::ElideNone);
    ui->listKelompok->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    ui->tabelUlasanKelompok->setColumnCount(4);
    ui->tabelUlasanKelompok->setHorizontalHeaderLabels(
        {"Judul Karya", "Pengulas", "Rating", "Isi Ulasan"}
    );
    ui->tabelUlasanKelompok->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tabelUlasanKelompok->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tabelUlasanKelompok->setAlternatingRowColors(true);

    QPalette tblPal = ui->tabelUlasanKelompok->palette();
    tblPal.setColor(QPalette::Text, QColor("#0F1E3D"));
    tblPal.setColor(QPalette::HighlightedText, QColor("#0F1E3D"));
    ui->tabelUlasanKelompok->setPalette(tblPal);

    ui->tabelUlasanKelompok->setWordWrap(true);
    ui->tabelUlasanKelompok->setTextElideMode(Qt::ElideNone);
    ui->tabelUlasanKelompok->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto *vHeader = ui->tabelUlasanKelompok->verticalHeader();
    vHeader->setVisible(false);
    vHeader->setMinimumSectionSize(54);
    vHeader->setSectionResizeMode(QHeaderView::ResizeToContents);

    auto *hHeader = ui->tabelUlasanKelompok->horizontalHeader();
    hHeader->setSectionResizeMode(0, QHeaderView::Interactive);
    hHeader->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    hHeader->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    hHeader->setSectionResizeMode(3, QHeaderView::Stretch);
    hHeader->setStretchLastSection(true);
    ui->tabelUlasanKelompok->setColumnWidth(0, 195);

    connect(hHeader, &QHeaderView::sectionResized, this, [this]() {
        ui->tabelUlasanKelompok->resizeRowsToContents();
    });

    connect(ui->listKelompok, &QListWidget::itemClicked, this, &KelompokWindow::saatKelompokDipilih);
    connect(ui->btnBuatKelompok, &QPushButton::clicked, this, &KelompokWindow::aksiBuatKelompok);
    connect(ui->btnKembali, &QPushButton::clicked, this, &QDialog::accept);

    muatDaftarKelompok();
}

KelompokWindow::~KelompokWindow()
{
    delete ui;
}

void KelompokWindow::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    ui->tabelUlasanKelompok->resizeRowsToContents();
}

void KelompokWindow::muatDaftarKelompok()
{
    ui->listKelompok->clear();
    for (const auto &klp : dataManager->getDaftarKelompok()) {
        QString label = QString("%1 (oleh %2)\n%3")
                            .arg(QString::fromStdString(klp.namaKelompok))
                            .arg(QString::fromStdString(klp.pembuat))
                            .arg(QString::fromStdString(klp.deskripsi));
        auto *item = new QListWidgetItem(label, ui->listKelompok);
        item->setData(Qt::UserRole, QString::fromStdString(klp.namaKelompok));
    }

    if (ui->listKelompok->count() > 0) {
        ui->listKelompok->setCurrentRow(0);
        saatKelompokDipilih();
    }
}

void KelompokWindow::saatKelompokDipilih()
{
    auto *item = ui->listKelompok->currentItem();
    if (!item) return;

    std::string namaKelompok = item->data(Qt::UserRole).toString().toStdString();
    auto ulasanList = dataManager->filterUlasanByKelompok(namaKelompok);

    ui->tabelUlasanKelompok->setRowCount(0);
    for (const auto &u : ulasanList) {
        int baris = ui->tabelUlasanKelompok->rowCount();
        ui->tabelUlasanKelompok->insertRow(baris);

        const Karya *k = dataManager->cariKaryaById(u.idKarya);
        QString judul = k ? QString::fromStdString(k->judul + " [" + k->jenis + "]")
                          : QString("ID #%1").arg(u.idKarya);

        QColor warnaTeks("#0F1E3D");

        auto *colJudul = new QTableWidgetItem(judul);
        auto *colPengulas = new QTableWidgetItem(QString::fromStdString(u.namaPengguna));
        auto *colRating = new QTableWidgetItem(QString::number(u.rating) + "/5");
        auto *colUlasan = new QTableWidgetItem(QString::fromStdString(u.teksUlasan));

        colJudul->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        colPengulas->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        colRating->setTextAlignment(Qt::AlignCenter);
        colUlasan->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);

        for (auto *cell : {colJudul, colPengulas, colRating, colUlasan}) {
            cell->setForeground(warnaTeks);
        }

        ui->tabelUlasanKelompok->setItem(baris, 0, colJudul);
        ui->tabelUlasanKelompok->setItem(baris, 1, colPengulas);
        ui->tabelUlasanKelompok->setItem(baris, 2, colRating);
        ui->tabelUlasanKelompok->setItem(baris, 3, colUlasan);
    }

    ui->tabelUlasanKelompok->resizeRowsToContents();
}

void KelompokWindow::aksiBuatKelompok()
{
    Kelompok baru;
    baru.namaKelompok = ui->inputNamaKelompok->text().toStdString();
    baru.pembuat = ui->inputPembuat->text().toStdString();
    baru.deskripsi = ui->inputDeskripsi->text().toStdString();

    if (!dataManager->tambahKelompok(baru)) {
        QMessageBox::warning(this, "Gagal Membuat Kelompok",
                             "Nama kelompok & pembuat wajib diisi dan nama kelompok tidak boleh duplikat.");
        return;
    }

    ui->inputNamaKelompok->clear();
    ui->inputPembuat->clear();
    ui->inputDeskripsi->clear();
    muatDaftarKelompok();
    QMessageBox::information(this, "Berhasil", "Kelompok kurasi publik baru berhasil ditambahkan.");
}
