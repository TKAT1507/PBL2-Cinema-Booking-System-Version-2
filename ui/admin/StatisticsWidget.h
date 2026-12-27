#pragma once
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QDateEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTableWidget>

class TicketManager;
class ShowtimeManager;
class MovieManager;

class StatisticsWidget : public QWidget {
    Q_OBJECT
public:
    explicit StatisticsWidget(TicketManager* ticketMgr, ShowtimeManager* showtimeMgr, MovieManager* movieMgr, QWidget* parent = nullptr);
    void refreshData();

private:
    TicketManager* ticketManager;
    ShowtimeManager* showtimeManager;
    MovieManager* movieManager;

    QDateEdit* dateFrom;
    QDateEdit* dateTo;
    QComboBox* cbMovies;
    QPushButton* btnApplyFilter;
    QPushButton* btnAllTime;
    QLabel* lblFilterNote;

    QLabel* lblTotalRevenue;
    QLabel* lblTotalTickets;
    QTableWidget* tableRanking;

    bool useDateFilter;

    void syncDefaultDateRange();
    void updateStatisticsView();
    void onApplyFilter();
    void onAllTime();
};
