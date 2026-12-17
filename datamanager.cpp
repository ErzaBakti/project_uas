#include "datamanager.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

DataManager::DataManager() = default;

void DataManager::setPathCSV(const std::string &fileKarya,
                             const std::string &fileUlasan,
                             const std::string &fileKelompok)
{
    pathKarya = fileKarya;
    pathUlasan = fileUlasan;
    pathKelompok = fileKelompok;
}

std::string DataManager::toLower(const std::string &teks)
{
    std::string hasil = teks;
    std::transform(hasil.begin(), hasil.end(), hasil.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return hasil;
}

std::string DataManager::trim(const std::string &teks)
{
    size_t awal = teks.find_first_not_of(" \t\r\n");
    if (awal == std::string::npos) return "";
    size_t akhir = teks.find_last_not_of(" \t\r\n");
    return teks.substr(awal, akhir - awal + 1);
}

std::string DataManager::sanitasiCSV(const std::string &teks)
{
    std::string hasil = trim(teks);
    for (char &c : hasil) {
        if (c == ';') c = ',';
        if (c == '\n' || c == '\r') c = ' ';
    }
    return hasil;
}

std::vector<std::string> DataManager::splitBarisCSV(const std::string &baris, char pemisah)
{
    std::vector<std::string> kolom;
    std::stringstream ss(baris);
    std::string item;
    while (std::getline(ss, item, pemisah)) {
        kolom.push_back(trim(item));
    }
    return kolom;
}

bool DataManager::muatDataCSV(const std::string &fileKarya,
                              const std::string &fileUlasan,
                              const std::string &fileKelompok)
{
    setPathCSV(fileKarya, fileUlasan, fileKelompok);
    daftarKarya.clear();
    daftarUlasan.clear();
    daftarKelompok.clear();

    {
        std::ifstream fin(fileKarya);
        if (fin.is_open()) {
            std::string baris;
            while (std::getline(fin, baris)) {
                if (trim(baris).empty()) continue;
                auto col = splitBarisCSV(baris);
                if (col.size() < 6) continue;
                try {
                    Karya k;
                    k.idKarya = std::stoi(col[0]);
                    k.jenis = col[1];
                    k.judul = col[2];
                    k.kreator = col[3];
                    k.penerbit = col[4];
                    k.tahunTerbit = std::stoi(col[5]);
                    daftarKarya.push_back(k);
                } catch (...) {
                }
            }
        }
    }

    {
        std::ifstream fin(fileUlasan);
        if (fin.is_open()) {
            std::string baris;
            while (std::getline(fin, baris)) {
                if (trim(baris).empty()) continue;
                auto col = splitBarisCSV(baris);
                if (col.size() < 6) continue;
                try {
                    Ulasan u;
                    u.idUlasan = std::stoi(col[0]);
                    u.idKarya = std::stoi(col[1]);
                    u.namaPengguna = col[2];
                    u.rating = std::stoi(col[3]);
                    u.teksUlasan = col[4];
                    u.namaKelompok = col[5];
                    daftarUlasan.push_back(u);
                } catch (...) {
                }
            }
        }
    }

    {
        std::ifstream fin(fileKelompok);
        if (fin.is_open()) {
            std::string baris;
            while (std::getline(fin, baris)) {
                if (trim(baris).empty()) continue;
                auto col = splitBarisCSV(baris);
                if (col.size() < 4) continue;
                try {
                    Kelompok klp;
                    klp.idKelompok = std::stoi(col[0]);
                    klp.namaKelompok = col[1];
                    klp.pembuat = col[2];
                    klp.deskripsi = col[3];
                    daftarKelompok.push_back(klp);
                } catch (...) {
                }
            }
        }
    }

    return true;
}

bool DataManager::simpanDataCSV(const std::string &fileKarya,
                                const std::string &fileUlasan,
                                const std::string &fileKelompok)
{
    bool sukses = true;

    {
        std::ofstream fout(fileKarya);
        if (!fout.is_open()) {
            sukses = false;
        } else {
            for (const auto &k : daftarKarya) {
                fout << k.idKarya << ";"
                     << sanitasiCSV(k.jenis) << ";"
                     << sanitasiCSV(k.judul) << ";"
                     << sanitasiCSV(k.kreator) << ";"
                     << sanitasiCSV(k.penerbit) << ";"
                     << k.tahunTerbit << "\n";
            }
        }
    }

    {
        std::ofstream fout(fileUlasan);
        if (!fout.is_open()) {
            sukses = false;
        } else {
            for (const auto &u : daftarUlasan) {
                fout << u.idUlasan << ";"
                     << u.idKarya << ";"
                     << sanitasiCSV(u.namaPengguna) << ";"
                     << u.rating << ";"
                     << sanitasiCSV(u.teksUlasan) << ";"
                     << sanitasiCSV(u.namaKelompok) << "\n";
            }
        }
    }

    {
        std::ofstream fout(fileKelompok);
        if (!fout.is_open()) {
            sukses = false;
        } else {
            for (const auto &klp : daftarKelompok) {
                fout << klp.idKelompok << ";"
                     << sanitasiCSV(klp.namaKelompok) << ";"
                     << sanitasiCSV(klp.pembuat) << ";"
                     << sanitasiCSV(klp.deskripsi) << "\n";
            }
        }
    }

    return sukses;
}

bool DataManager::simpanSemua()
{
    return simpanDataCSV(pathKarya, pathUlasan, pathKelompok);
}

bool DataManager::tambahKarya(Karya dataBaru)
{
    dataBaru.jenis = sanitasiCSV(dataBaru.jenis);
    dataBaru.judul = sanitasiCSV(dataBaru.judul);
    dataBaru.kreator = sanitasiCSV(dataBaru.kreator);
    dataBaru.penerbit = sanitasiCSV(dataBaru.penerbit);

    if (dataBaru.judul.empty() || dataBaru.kreator.empty() || dataBaru.tahunTerbit <= 0) {
        return false;
    }
    if (dataBaru.penerbit.empty()) {
        dataBaru.penerbit = "-";
    }

    int maxId = 0;
    for (const auto &k : daftarKarya) {
        if (k.idKarya > maxId) maxId = k.idKarya;
    }
    dataBaru.idKarya = maxId + 1;

    daftarKarya.push_back(dataBaru);
    return simpanSemua();
}

bool DataManager::simpanUlasan(Ulasan ulasanBaru)
{
    ulasanBaru.namaPengguna = sanitasiCSV(ulasanBaru.namaPengguna);
    ulasanBaru.teksUlasan = sanitasiCSV(ulasanBaru.teksUlasan);
    ulasanBaru.namaKelompok = sanitasiCSV(ulasanBaru.namaKelompok);

    if (ulasanBaru.namaPengguna.empty() || ulasanBaru.teksUlasan.empty()) {
        return false;
    }
    if (ulasanBaru.rating < 1 || ulasanBaru.rating > 5) {
        return false;
    }
    if (ulasanBaru.namaKelompok.empty()) {
        ulasanBaru.namaKelompok = "Umum";
    }

    int maxId = 100;
    for (const auto &u : daftarUlasan) {
        if (u.idUlasan > maxId) maxId = u.idUlasan;
    }
    ulasanBaru.idUlasan = maxId + 1;

    daftarUlasan.push_back(ulasanBaru);
    return simpanSemua();
}

bool DataManager::editHapusUlasan(int idUlasan, const std::string &aksi, const Ulasan &dataBaru)
{
    for (auto it = daftarUlasan.begin(); it != daftarUlasan.end(); ++it) {
        if (it->idUlasan == idUlasan) {
            if (aksi == "hapus") {
                daftarUlasan.erase(it);
                return simpanSemua();
            } else if (aksi == "edit") {
                std::string teksBersih = sanitasiCSV(dataBaru.teksUlasan);
                std::string namaBersih = sanitasiCSV(dataBaru.namaPengguna);
                if (teksBersih.empty() || dataBaru.rating < 1 || dataBaru.rating > 5) {
                    return false;
                }
                if (!namaBersih.empty()) {
                    it->namaPengguna = namaBersih;
                }
                it->rating = dataBaru.rating;
                it->teksUlasan = teksBersih;
                it->namaKelompok = sanitasiCSV(dataBaru.namaKelompok);
                return simpanSemua();
            }
        }
    }
    return false;
}

double DataManager::hitungRataRataRating(int idKarya) const
{
    int total = 0;
    int jumlah = 0;
    for (const auto &u : daftarUlasan) {
        if (u.idKarya == idKarya) {
            total += u.rating;
            ++jumlah;
        }
    }
    if (jumlah == 0) return 0.0;
    return static_cast<double>(total) / jumlah;
}

std::vector<Karya> DataManager::cariKarya(const std::string &kataKunci,
                                          const std::string &filterJenis) const
{
    std::vector<Karya> hasil;
    std::string kunci = toLower(trim(kataKunci));

    for (const auto &k : daftarKarya) {
        if (filterJenis != "Semua" && toLower(k.jenis) != toLower(filterJenis)) {
            continue;
        }

        bool cocokJudul = toLower(k.judul).find(kunci) != std::string::npos;
        bool cocokKreator = toLower(k.kreator).find(kunci) != std::string::npos;

        if (kunci.empty() || cocokJudul || cocokKreator) {
            hasil.push_back(k);
        }
    }
    return hasil;
}

std::vector<Ulasan> DataManager::filterUlasanByKelompok(const std::string &namaKelompok) const
{
    std::vector<Ulasan> hasil;
    std::string target = toLower(trim(namaKelompok));

    for (const auto &u : daftarUlasan) {
        if (toLower(u.namaKelompok) == target) {
            hasil.push_back(u);
        }
    }
    return hasil;
}

bool DataManager::tambahKelompok(Kelompok kelompokBaru)
{
    kelompokBaru.namaKelompok = sanitasiCSV(kelompokBaru.namaKelompok);
    kelompokBaru.pembuat = sanitasiCSV(kelompokBaru.pembuat);
    kelompokBaru.deskripsi = sanitasiCSV(kelompokBaru.deskripsi);

    if (kelompokBaru.namaKelompok.empty() || kelompokBaru.pembuat.empty()) {
        return false;
    }

    for (const auto &klp : daftarKelompok) {
        if (toLower(klp.namaKelompok) == toLower(kelompokBaru.namaKelompok)) {
            return false;
        }
    }

    int maxId = 0;
    for (const auto &klp : daftarKelompok) {
        if (klp.idKelompok > maxId) maxId = klp.idKelompok;
    }
    kelompokBaru.idKelompok = maxId + 1;

    daftarKelompok.push_back(kelompokBaru);
    return simpanSemua();
}

std::vector<Ulasan> DataManager::getUlasanByKarya(int idKarya) const
{
    std::vector<Ulasan> hasil;
    for (const auto &u : daftarUlasan) {
        if (u.idKarya == idKarya) {
            hasil.push_back(u);
        }
    }
    return hasil;
}

const Karya* DataManager::cariKaryaById(int idKarya) const
{
    for (const auto &k : daftarKarya) {
        if (k.idKarya == idKarya) return &k;
    }
    return nullptr;
}
