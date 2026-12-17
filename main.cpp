#include <QApplication>
#include <QColor>
#include <QPalette>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setStyle("Fusion");

    QPalette pal = app.palette();
    pal.setColor(QPalette::PlaceholderText, QColor("#9AA9C2"));
    pal.setColor(QPalette::WindowText, QColor("#F3E7CF"));
    pal.setColor(QPalette::Text, QColor("#F3E7CF"));
    app.setPalette(pal);

    app.setStyleSheet(R"(
        /* === GLOBAL WINDOW & TIPOGRAFI BESAR & PRESISI === */
        QMainWindow, QDialog {
            background-color: #0A1428;
            color: #F3E7CF;
            font-family: "Segoe UI", Arial, sans-serif;
            font-size: 15px;
        }
        QWidget#centralwidget {
            background-color: #0A1428;
        }
        QLabel {
            color: #F3E7CF;
            background: transparent;
            font-size: 15px;
        }

        /* === HEADER BAR ATAS (SEMUA 4 JENDELA) === */
        QFrame#headerBar {
            background-color: #050D1C;
            border: none;
            border-bottom: 3px solid #C9A55A;
        }
        QFrame#headerBar QLabel {
            color: #E9D8A6;
            font-size: 21px;
            font-weight: bold;
            background: transparent;
            padding: 8px 4px;
        }

        /* === INPUT & DROPDOWN TEMA GELAP === */
        QLineEdit, QComboBox, QSpinBox, QTextEdit {
            background-color: #111F3C;
            color: #F3E7CF;
            font-size: 15px;
            border: 1px solid #6B5A34;
            border-radius: 7px;
            padding: 9px 14px;
            min-height: 26px;
            selection-background-color: #D4A94F;
            selection-color: #0F1E3D;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QTextEdit:focus {
            border: 2px solid #D4A94F;
        }
        QComboBox::drop-down {
            border: none;
            width: 32px;
        }
        QComboBox QAbstractItemView {
            background-color: #111F3C;
            color: #F3E7CF;
            font-size: 15px;
            border: 1px solid #8C6B2E;
            selection-background-color: #D4A94F;
            selection-color: #0F1E3D;
        }

        /* === TABEL & LIST BASE === */
        QTableWidget, QListWidget {
            background-color: #0E1A35;
            border: 2px solid #8C6B2E;
            border-radius: 8px;
            gridline-color: #243252;
            font-size: 15px;
            outline: 0;
        }
        QHeaderView::section {
            background-color: #1B2C55;
            color: #E9C874;
            font-weight: bold;
            font-size: 15px;
            padding: 12px 12px;
            border: none;
            border-bottom: 2px solid #8C6B2E;
            border-right: 1px solid #243252;
        }
        QTableCornerButton::section {
            background-color: #1B2C55;
            border: none;
        }

        /* === TABEL KATALOG UTAMA (LATAR GELAP -> TEKS KREM TERANG) === */
        QTableWidget#tabelKatalog {
            background-color: #0E1A35;
            alternate-background-color: #132242;
            color: #F3E7CF;
        }
        QTableWidget#tabelKatalog::item {
            background-color: #0E1A35;
            color: #F3E7CF;
            padding: 10px 12px;
            border-bottom: 1px solid #1B2C55;
        }
        QTableWidget#tabelKatalog::item:alternate {
            background-color: #132242;
            color: #F3E7CF;
        }
        QTableWidget#tabelKatalog::item:hover {
            background-color: #1A2E57;
            color: #FBF5E6;
        }
        QTableWidget#tabelKatalog::item:selected {
            background-color: #233C70;
            color: #F1DDA6;
        }

        /* === GROUP BOX TEMA GELAP === */
        QGroupBox {
            color: #E9D8A6;
            font-weight: bold;
            font-size: 15px;
            border: 2px solid #8C6B2E;
            border-radius: 8px;
            margin-top: 16px;
            padding: 16px 14px 14px 14px;
            background-color: #0E1A35;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            left: 14px;
            padding: 0 10px;
            color: #E9D8A6;
        }
        QGroupBox QLabel {
            color: #F3E7CF;
            font-size: 15px;
            background: transparent;
        }

        /* === TOMBOL EMAS UTAMA (ANTIQUE GOLD) === */
        QPushButton#btnCari,
        QPushButton#btnTambahKarya,
        QPushButton#btnSimpan,
        QPushButton#btnTulisUlasan,
        QPushButton#btnBuatKelompok {
            background-color: #D4A94F;
            color: #0F1E3D;
            font-size: 15px;
            font-weight: bold;
            border: 1px solid #F1D58A;
            border-radius: 7px;
            padding: 11px 22px;
            min-height: 26px;
        }
        QPushButton#btnCari:hover,
        QPushButton#btnTambahKarya:hover,
        QPushButton#btnSimpan:hover,
        QPushButton#btnTulisUlasan:hover,
        QPushButton#btnBuatKelompok:hover {
            background-color: #E2B85E;
        }
        QPushButton#btnCari:pressed,
        QPushButton#btnTambahKarya:pressed,
        QPushButton#btnSimpan:pressed,
        QPushButton#btnTulisUlasan:pressed,
        QPushButton#btnBuatKelompok:pressed {
            background-color: #B8923F;
        }

        /* === TOMBOL PARCHMENT (KELOMPOK KURASI) === */
        QPushButton#btnKelompokKurasi {
            background-color: #F3E7CF;
            color: #0F1E3D;
            font-size: 15px;
            font-weight: bold;
            border: 1px solid #C9B07A;
            border-radius: 7px;
            padding: 11px 22px;
            min-height: 26px;
        }
        QPushButton#btnKelompokKurasi:hover {
            background-color: #FBF5E6;
        }
        QPushButton#btnKelompokKurasi:pressed {
            background-color: #E2D2B0;
        }

        /* === TOMBOL NAVY BORDER EMAS (LIHAT DETAIL & ULASAN) === */
        QPushButton#btnLihatDetail {
            background-color: #1B2C55;
            color: #F3E7CF;
            font-size: 15px;
            font-weight: bold;
            border: 2px solid #D4A94F;
            border-radius: 7px;
            padding: 11px 24px;
            min-height: 26px;
        }
        QPushButton#btnLihatDetail:hover {
            background-color: #24386A;
        }
        QPushButton#btnLihatDetail:pressed {
            background-color: #111F3C;
        }

        /* === TOMBOL EDIT (BRONZE AMBER) === */
        QPushButton#btnEditUlasan {
            background-color: #B07D2C;
            color: #FBF5E6;
            font-size: 15px;
            font-weight: bold;
            border: 1px solid #D9A84A;
            border-radius: 7px;
            padding: 11px 22px;
            min-height: 26px;
        }
        QPushButton#btnEditUlasan:hover {
            background-color: #C48E37;
        }
        QPushButton#btnEditUlasan:pressed {
            background-color: #8C6220;
        }

        /* === TOMBOL HAPUS (DEEP BURGUNDY) === */
        QPushButton#btnHapusUlasan {
            background-color: #7A2230;
            color: #F3E7CF;
            font-size: 15px;
            font-weight: bold;
            border: 1px solid #B5485A;
            border-radius: 7px;
            padding: 11px 22px;
            min-height: 26px;
        }
        QPushButton#btnHapusUlasan:hover {
            background-color: #922B3B;
        }
        QPushButton#btnHapusUlasan:pressed {
            background-color: #5E1824;
        }

        /* === TOMBOL KELUAR & KEMBALI === */
        QPushButton#btnKeluar,
        QPushButton#btnKembali {
            background-color: #111F3C;
            color: #F3E7CF;
            font-size: 15px;
            font-weight: bold;
            border: 1px solid #8C6B2E;
            border-radius: 7px;
            padding: 11px 26px;
            min-height: 26px;
        }
        QPushButton#btnKeluar:hover,
        QPushButton#btnKembali:hover {
            background-color: #1B2C55;
            border-color: #D4A94F;
        }

        /* === KHUSUS HALAMAN 2: TAMBAH KARYA (SCOPED KE bodyTambahKarya) === */
        QDialog#TambahKaryaDialog,
        QWidget#bodyTambahKarya {
            background-color: #F3E7CF;
            color: #0F1E3D;
        }
        QWidget#bodyTambahKarya QLabel {
            color: #0F1E3D;
            font-weight: bold;
            font-size: 15px;
            background: transparent;
        }
        QWidget#bodyTambahKarya QLineEdit,
        QWidget#bodyTambahKarya QComboBox,
        QWidget#bodyTambahKarya QSpinBox {
            background-color: #FBF5E6;
            color: #0F1E3D;
            font-size: 15px;
            border: 1px solid #C9B07A;
            border-radius: 7px;
            padding: 9px 14px;
            min-height: 28px;
        }
        QWidget#bodyTambahKarya QLineEdit:focus,
        QWidget#bodyTambahKarya QComboBox:focus,
        QWidget#bodyTambahKarya QSpinBox:focus {
            border: 2px solid #B8923F;
        }
        QWidget#bodyTambahKarya QComboBox QAbstractItemView {
            background-color: #FBF5E6;
            color: #0F1E3D;
            font-size: 15px;
            border: 1px solid #C9B07A;
            selection-background-color: #D4A94F;
            selection-color: #0F1E3D;
        }
        QWidget#bodyTambahKarya QPushButton#btnSimpan {
            border: 1px solid #B8923F;
        }
        QWidget#bodyTambahKarya QPushButton#btnBatal {
            background-color: #EFE2C6;
            color: #0F1E3D;
            font-size: 15px;
            font-weight: bold;
            border: 1px solid #B8923F;
            border-radius: 7px;
            padding: 11px 24px;
            min-height: 26px;
        }
        QWidget#bodyTambahKarya QPushButton#btnBatal:hover {
            background-color: #E2D2B0;
        }

        /* === KHUSUS HALAMAN 3: KARTU INFO KARYA & KARTU ULASAN === */
        QFrame#frameInfoKarya {
            background-color: #F3E7CF;
            border: 3px solid #D4A94F;
            border-radius: 9px;
            padding: 14px 20px;
        }
        QFrame#frameInfoKarya QLabel {
            color: #0F1E3D;
            background: transparent;
        }
        QFrame#frameInfoKarya QLabel#labelJudul {
            font-size: 20px;
            color: #0F1E3D;
        }
        QFrame#frameInfoKarya QLabel#labelMetadata {
            font-size: 15px;
            color: #2A344B;
        }
        QFrame#frameInfoKarya QLabel#labelRating {
            font-size: 16px;
            font-weight: bold;
            color: #9A6B1C;
        }

        /* Kartu ulasan di Halaman 3: background terang EKSPLISIT + teks navy gelap EKSPLISIT */
        QListWidget#listUlasan {
            background-color: #0E1A35;
            alternate-background-color: #F1DDA6;
            color: #0F1E3D;
            padding: 8px;
        }
        QListWidget#listUlasan::item {
            background-color: #F3E7CF;
            color: #0F1E3D;
            border: 1px solid #C9A55A;
            border-radius: 7px;
            padding: 12px 16px;
        }
        QListWidget#listUlasan::item:alternate {
            background-color: #F1DDA6;
            color: #0F1E3D;
        }
        QListWidget#listUlasan::item:hover {
            background-color: #EAD28F;
            color: #0F1E3D;
        }
        QListWidget#listUlasan::item:selected {
            background-color: #D4A94F;
            color: #0F1E3D;
            border: 2px solid #FBF5E6;
        }

        /* === KHUSUS HALAMAN 4: LIST KELOMPOK & TABEL ULASAN KELOMPOK === */
        QListWidget#listKelompok {
            background-color: #0E1A35;
            color: #F3E7CF;
            padding: 6px;
        }
        QListWidget#listKelompok::item {
            background-color: #0E1A35;
            color: #F3E7CF;
            padding: 12px 14px;
            border-bottom: 1px solid #1B2C55;
            border-radius: 6px;
        }
        QListWidget#listKelompok::item:hover {
            background-color: #182B54;
            color: #FBF5E6;
        }
        QListWidget#listKelompok::item:selected {
            background-color: #D4A94F;
            color: #0F1E3D;
            font-weight: bold;
        }

        /* Tabel ulasan kelompok di Halaman 4: background terang EKSPLISIT + teks navy gelap EKSPLISIT */
        QTableWidget#tabelUlasanKelompok {
            background-color: #0E1A35;
            alternate-background-color: #F1DDA6;
            color: #0F1E3D;
            gridline-color: #C9B07A;
        }
        QTableWidget#tabelUlasanKelompok::item {
            background-color: #F3E7CF;
            color: #0F1E3D;
            padding: 10px 12px;
            border-bottom: 2px solid #0E1A35;
        }
        QTableWidget#tabelUlasanKelompok::item:alternate {
            background-color: #F1DDA6;
            color: #0F1E3D;
        }
        QTableWidget#tabelUlasanKelompok::item:hover {
            background-color: #EAD28F;
            color: #0F1E3D;
        }
        QTableWidget#tabelUlasanKelompok::item:selected {
            background-color: #D4A94F;
            color: #0F1E3D;
        }

        /* === DIALOG PESAN (QMessageBox) - KONTRAS TINGGI === */
        QMessageBox,
        QDialog#TambahKaryaDialog QMessageBox {
            background-color: #0A1428;
            color: #F3E7CF;
        }
        QMessageBox QLabel,
        QDialog#TambahKaryaDialog QMessageBox QLabel {
            color: #F3E7CF;
            background-color: transparent;
            font-weight: normal;
            font-size: 15px;
        }
        QMessageBox QPushButton,
        QDialog#TambahKaryaDialog QMessageBox QPushButton {
            background-color: #D4A94F;
            color: #0F1E3D;
            font-size: 14px;
            font-weight: bold;
            border: 1px solid #F1D58A;
            border-radius: 6px;
            padding: 8px 22px;
            min-width: 88px;
        }
        QMessageBox QPushButton:hover,
        QDialog#TambahKaryaDialog QMessageBox QPushButton:hover {
            background-color: #E2B85E;
        }

        /* === SCROLLBAR HALUS === */
        QScrollBar:vertical {
            background: #0A1428;
            width: 12px;
            margin: 2px;
            border-radius: 6px;
        }
        QScrollBar::handle:vertical {
            background: #8C6B2E;
            min-height: 28px;
            border-radius: 6px;
        }
        QScrollBar::handle:vertical:hover {
            background: #D4A94F;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
    )");

    MainWindow w;
    w.show();

    return app.exec();
}
