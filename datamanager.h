#pragma once

#include <string>
#include <vector>
#include "datamodel.h"

class DataManager
{
public:
    DataManager();

    void setPathCSV(const std::string &fileKarya,
                    const std::string &fileUlasan,
                    const std::string &fileKelompok);

    bool muatDataCSV(const std::string &fileKarya,
                     const std::string &fileUlasan,
                     const std::string &fileKelompok);

    bool simpanDataCSV(const std::string &fileKarya,
                       const std::string &fileUlasan,
                       const std::string &fileKelompok);

    bool simpanSemua();

    bool tambahKarya(Karya dataBaru);
    bool simpanUlasan(Ulasan ulasanBaru);
    bool editHapusUlasan(int idUlasan, const std::string &aksi, const Ulasan &dataBaru);
    double hitungRataRataRating(int idKarya) const;
    std::vector<Karya> cariKarya(const std::string &kataKunci,
                                 const std::string &filterJenis) const;
    std::vector<Ulasan> filterUlasanByKelompok(const std::string &namaKelompok) const;
    bool tambahKelompok(Kelompok kelompokBaru);

    const std::vector<Karya>& getDaftarKarya() const { return daftarKarya; }
    const std::vector<Ulasan>& getDaftarUlasan() const { return daftarUlasan; }
    const std::vector<Kelompok>& getDaftarKelompok() const { return daftarKelompok; }

    std::vector<Ulasan> getUlasanByKarya(int idKarya) const;
    const Karya* cariKaryaById(int idKarya) const;

private:
    std::vector<Karya> daftarKarya;
    std::vector<Ulasan> daftarUlasan;
    std::vector<Kelompok> daftarKelompok;

    std::string pathKarya;
    std::string pathUlasan;
    std::string pathKelompok;

    static std::string toLower(const std::string &teks);
    static std::string trim(const std::string &teks);
    static std::string sanitasiCSV(const std::string &teks);
    static std::vector<std::string> splitBarisCSV(const std::string &baris, char pemisah = ';');
};
