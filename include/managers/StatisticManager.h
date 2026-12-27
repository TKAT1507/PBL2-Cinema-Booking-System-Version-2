#ifndef STATISTICMANAGER_H
#define STATISTICMANAGER_H

#include "core/DynamicArray.h"
#include "models/Ticket.h"
#include "models/Showtime.h"
#include "models/Movie.h"
#include <string>

struct MovieRevenueStat {
    std::string maPhim;
    std::string tenPhim;
    bool trangThai;
    int soVeBan;
    double doanhThu;

    MovieRevenueStat() : trangThai(true), soVeBan(0), doanhThu(0.0) {}
};

class StatisticManager {
public:
    static int dateToKey(const std::string& ddmmyyyy);
    static double getRevenueByDate(const DynamicArray<Ticket>& tickets, const std::string& date);
    static double getRevenueByMovie(const DynamicArray<Ticket>& tickets, const DynamicArray<Showtime>& showtimes, const std::string& maPhim);
    static int countTicketsSold(const DynamicArray<Ticket>& tickets);
    static int countTicketsUsed(const DynamicArray<Ticket>& tickets);
    static double getTotalRevenue(const DynamicArray<Ticket>& tickets);

    static DynamicArray<MovieRevenueStat> getMovieRevenueStats(
        const DynamicArray<Ticket>& tickets,
        const DynamicArray<Showtime>& showtimes,
        const DynamicArray<Movie>& movies,
        const std::string& fromDate = "",
        const std::string& toDate = "",
        const std::string& filterMovieId = ""
    );
};

#endif // STATISTICMANAGER_H
