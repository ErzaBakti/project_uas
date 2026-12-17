#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "tambahkaryadialog.h"
#include "detailkaryawindow.h"
#include "kelompokwindow.h"

#include <QCloseEvent>
#include <QColor>
#include <QCoreApplication>
#include <QDir>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QString folderData = QCoreApplication::applicationDirPath() + "/data";
    QDir().mkpath(folderData);

    dataManager.muatDataCSV(
        (folderData + "/katalog_karya.csv").toStdString(),
        (folderData + "/daftar_ulasan.csv").toStdString(),
        (folderData + "/daftar_kelompok.csv").toStdString()
    );

    ui->tabelKatalog->setColumnCount(6);
    ui->tabelKatalog->setHorizontalHeaderLabels(
        {"ID", "Jenis", "Judul Karya", "Penulis / Sutradara", "Tahun", "Rating"}
    );
    ui->tabelKatalog->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tabelKatalog->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tabelKatalog->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tabelKatalog->setAlternatingRowColors(true);
    ui->tabelKatalog->verticalHeader()->setVisible(false);
    ui->tabelKatalog->verticalHeader()->setDefaultSectionSize(52);

    auto *header = ui->tabelKatalog->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(2, QHeaderView::Stretch);
    header->setSectionResizeMode(3, QHeaderView::Stretch);
    header->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(5, QHeaderView::ResizeToContents);

    connect(ui->btnCari, &QPushButton::clicked, this, &MainWindow::aksiCari);
    connect(ui->btnTambahKarya, &QPushButton::clicked, this, &MainWindow::aksiTambahKarya);
    connect(ui->btnLihatDetail, &QPushButton::clicked, this, &MainWindow::aksiLihatDetail);
    connect(ui->btnKelompokKurasi, &QPushButton::clicked, this, &MainWindow::aksiKelompokKurasi);
    connect(ui->btnKeluar, &QPushButton::clicked, this, &MainWindow::aksiKeluar);

    connect(ui->inputCari, &QLineEdit::returnPressed, this, &MainWindow::aksiCari);
    connect(ui->comboFilterJenis, &QComboBox::currentTextChanged, this, &MainWindow::saatFilterBerubah);

    tampilkanTabelKatalog(dataManager.getDaftarKarya());
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    dataManager.simpanSemua();
    event->accept();
}

void MainWindow::tampilkanTabelKatalog(const std::vector<Karya> &daftar)
{
    ui->tabelKatalog->setRowCount(0);

    for (const auto &k : daftar) {
        int baris = ui->tabelKatalog->rowCount();
        ui->tabelKatalog->insertRow(baris);

        double rataRating = dataManager.hitungRataRataRating(k.idKarya);
        QString teksRating = (rataRating > 0.0)
                                 ? QString::number(rataRating, 'f', 1) + " / 5.0"
                                 : "Belum ada";

        auto *itemId = new QTableWidgetItem(QString::number(k.idKarya));
        itemId->setData(Qt::UserRole, k.idKarya);
        itemId->setTextAlignment(Qt::AlignCenter);

        auto *itemJenis = new QTableWidgetItem(QString::fromStdString(k.jenis));
        itemJenis->setTextAlignment(Qt::AlignCenter);

        auto *itemJudul = new QTableWidgetItem(QString::fromStdString(k.judul));
        auto *itemKreator = new QTableWidgetItem(QString::fromStdString(k.kreator));

        auto *itemTahun = new QTableWidgetItem(QString::number(k.tahunTerbit));
        itemTahun->setTextAlignment(Qt::AlignCenter);

        auto *itemRating = new QTableWidgetItem(teksRating);
        itemRating->setTextAlignment(Qt::AlignCenter);
        itemRating->setForeground(QColor("#E2B85E"));

        ui->tabelKatalog->setItem(baris, 0, itemId);
        ui->tabelKatalog->setItem(baris, 1, itemJenis);
        ui->tabelKatalog->setItem(baris, 2, itemJudul);
        ui->tabelKatalog->setItem(baris, 3, itemKreator);
        ui->tabelKatalog->setItem(baris, 4, itemTahun);
        ui->tabelKatalog->setItem(baris, 5, itemRating);
    }
}

void MainWindow::terapkanPencarian(bool tampilkanPesanKosong)
{
    std::string kataKunci = ui->inputCari->text().toStdString();
    std::string filterJenis = ui->comboFilterJenis->currentText().toStdString();

    auto hasil = dataManager.cariKarya(kataKunci, filterJenis);
    tampilkanTabelKatalog(hasil);

    if (tampilkanPesanKosong && hasil.empty()) {
        QMessageBox::information(this, "Pencarian", "Karya tidak ditemukan.");
    }
}

void MainWindow::aksiCari()
{
    terapkanPencarian(true);
}

void MainWindow::saatFilterBerubah()
{
    terapkanPencarian(false);
}

void MainWindow::aksiTambahKarya()
{
    TambahKaryaDialog dialog(&dataManager, this);
    if (dialog.exec() == QDialog::Accepted) {
        terapkanPencarian(false);
    }
}

void MainWindow::aksiLihatDetail()
{
    int baris = ui->tabelKatalog->currentRow();
    if (baris < 0) {
        QMessageBox::warning(this, "Pilih Karya", "Silakan pilih salah satu karya di tabel terlebih dahulu.");
        return;
    }

    int idKarya = ui->tabelKatalog->item(baris, 0)->data(Qt::UserRole).toInt();

    DetailKaryaWindow detail(&dataManager, idKarya, this);
    detail.exec();

    terapkanPencarian(false);
}

void MainWindow::aksiKelompokKurasi()
{
    KelompokWindow jendelaKelompok(&dataManager, this);
    jendelaKelompok.exec();
}

void MainWindow::aksiKeluar()
{
    dataManager.simpanSemua();
    close();
}
