#include "managers/StatisticManager.h"
#include "core/HashTable.h"
#include <sstream>

int StatisticManager::dateToKey(const std::string& ddmmyyyy) {
    if (ddmmyyyy.empty()) return 0;
    int d = 0, m = 0, y = 0;
    char s1 = 0, s2 = 0;
    std::istringstream iss(ddmmyyyy);
    if (!(iss >> d >> s1 >> m >> s2 >> y) || s1 != '/' || s2 != '/') {
        return 0;
    }
    return y * 10000 + m * 100 + d;
}

double StatisticManager::getRevenueByDate(const DynamicArray<Ticket>& tickets, const std::string& date) {
    double total = 0;
    for (int i = 0; i < tickets.size(); ++i) {
        if (tickets[i].getNgayMua() == date && tickets[i].getTrangThai() != "CANCELLED") {
            total += tickets[i].getGiaVe();
        }
    }
    return total;
}

double StatisticManager::getRevenueByMovie(const DynamicArray<Ticket>& tickets, const DynamicArray<Showtime>& showtimes, const std::string& maPhim) {
    DynamicArray<std::string> scIds;
    for (int i = 0; i < showtimes.size(); ++i) {
        if (showtimes[i].getMaPhim() == maPhim) {
            scIds.push_back(showtimes[i].getMaSuatChieu());
        }
    }

    double total = 0;
    for (int i = 0; i < tickets.size(); ++i) {
        if (tickets[i].getTrangThai() != "CANCELLED") {
            bool matches = false;
            for (int j = 0; j < scIds.size(); ++j) {
                if (tickets[i].getMaSuatChieu() == scIds[j]) {
                    matches = true;
                    break;
                }
            }
            if (matches) total += tickets[i].getGiaVe();
        }
    }
    return total;
}

int StatisticManager::countTicketsSold(const DynamicArray<Ticket>& tickets) {
    int count = 0;
    for (int i = 0; i < tickets.size(); ++i) {
        if (tickets[i].getTrangThai() != "CANCELLED") {
            count++;
        }
    }
    return count;
}

int StatisticManager::countTicketsUsed(const DynamicArray<Ticket>& tickets) {
    int count = 0;
    for (int i = 0; i < tickets.size(); ++i) {
        if (tickets[i].getTrangThai() == "USED") {
            count++;
        }
    }
    return count;
}

double StatisticManager::getTotalRevenue(const DynamicArray<Ticket>& tickets) {
    double total = 0;
    for (int i = 0; i < tickets.size(); ++i) {
        if (tickets[i].getTrangThai() != "CANCELLED") {
            total += tickets[i].getGiaVe();
        }
    }
    return total;
}

DynamicArray<MovieRevenueStat> StatisticManager::getMovieRevenueStats(
    const DynamicArray<Ticket>& tickets,
    const DynamicArray<Showtime>& showtimes,
    const DynamicArray<Movie>& movies,
    const std::string& fromDate,
    const std::string& toDate,
    const std::string& filterMovieId)
{
    int fromKey = dateToKey(fromDate);
    int toKey = dateToKey(toDate);

    // Map maSuatChieu -> maPhim for O(1) lookup
    HashTable<std::string, std::string> showtimeToMovie;
    for (int i = 0; i < showtimes.size(); ++i) {
        showtimeToMovie.put(showtimes[i].getMaSuatChieu(), showtimes[i].getMaPhim());
    }

    // Initialize stats for matching movies (including inactive movies)
    DynamicArray<MovieRevenueStat> stats;
    HashTable<std::string, int> movieIndexMap;
    for (int i = 0; i < movies.size(); ++i) {
        if (!filterMovieId.empty() && movies[i].getMaPhim() != filterMovieId) {
            continue;
        }
        MovieRevenueStat st;
        st.maPhim = movies[i].getMaPhim();
        st.tenPhim = movies[i].getTenPhim();
        st.trangThai = movies[i].getTrangThai();
        st.soVeBan = 0;
        st.doanhThu = 0.0;
        movieIndexMap.put(st.maPhim, stats.size());
        stats.push_back(st);
    }

    // Aggregate tickets (all non-CANCELLED) within date range
    for (int i = 0; i < tickets.size(); ++i) {
        if (tickets[i].getTrangThai() == "CANCELLED") continue;

        if (fromKey > 0 || toKey > 0) {
            int tkKey = dateToKey(tickets[i].getNgayMua());
            if (tkKey == 0) continue;
            if (fromKey > 0 && tkKey < fromKey) continue;
            if (toKey > 0 && tkKey > toKey) continue;
        }

        std::string* maPhimPtr = showtimeToMovie.get(tickets[i].getMaSuatChieu());
        if (!maPhimPtr) continue;

        int* idxPtr = movieIndexMap.get(*maPhimPtr);
        if (!idxPtr) continue;

        stats[*idxPtr].soVeBan += 1;
        stats[*idxPtr].doanhThu += tickets[i].getGiaVe();
    }

    // Sort descending by revenue, then by tickets sold
    for (int i = 0; i < stats.size() - 1; ++i) {
        int bestIdx = i;
        for (int j = i + 1; j < stats.size(); ++j) {
            if (stats[j].doanhThu > stats[bestIdx].doanhThu ||
                (stats[j].doanhThu == stats[bestIdx].doanhThu && stats[j].soVeBan > stats[bestIdx].soVeBan)) {
                bestIdx = j;
            }
        }
        if (bestIdx != i) {
            MovieRevenueStat tmp = stats[i];
            stats[i] = stats[bestIdx];
            stats[bestIdx] = tmp;
        }
    }

    return stats;
}
