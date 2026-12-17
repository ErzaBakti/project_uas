#pragma once

#include <string>

struct Karya {
    int idKarya = 0;
    std::string jenis;
    std::string judul;
    std::string kreator;
    std::string penerbit;
    int tahunTerbit = 0;
};

struct Ulasan {
    int idUlasan = 0;
    int idKarya = 0;
    std::string namaPengguna;
    int rating = 1;
    std::string teksUlasan;
    std::string namaKelompok;
};

struct Kelompok {
    int idKelompok = 0;
    std::string namaKelompok;
    std::string pembuat;
    std::string deskripsi;
};
