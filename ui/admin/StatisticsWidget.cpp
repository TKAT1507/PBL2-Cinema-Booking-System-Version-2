#include "StatisticsWidget.h"
#include "../common/Theme.h"
#include "managers/TicketManager.h"
#include "managers/ShowtimeManager.h"
#include "managers/MovieManager.h"
#include "managers/StatisticManager.h"
#include "models/Movie.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDate>

StatisticsWidget::StatisticsWidget(TicketManager* ticketMgr, ShowtimeManager* showtimeMgr, MovieManager* movieMgr, QWidget* parent)
    : QWidget(parent), ticketManager(ticketMgr), showtimeManager(showtimeMgr), movieManager(movieMgr),
      useDateFilter(false)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(26, 22, 26, 20);
    mainLayout->setSpacing(16);

    QVBoxLayout* titleCol = new QVBoxLayout();
    titleCol->setSpacing(2);
    QLabel* lblTitle = new QLabel("Thống kê doanh thu", this);
    lblTitle->setStyleSheet(Theme::sectionTitleStyle());
    titleCol->addWidget(lblTitle);
    mainLayout->addLayout(titleCol);

    // Unified Filter Card
    QFrame* filterCard = new QFrame(this);
    filterCard->setObjectName("statFilterCard");
    filterCard->setStyleSheet("QFrame#statFilterCard { background-color: #FFFFFF; border: 1px solid #E5E7EB; border-radius: 10px; }");
    QVBoxLayout* filterCardLayout = new QVBoxLayout(filterCard);
    filterCardLayout->setContentsMargins(20, 16, 20, 14);
    filterCardLayout->setSpacing(10);

    QHBoxLayout* filterRow = new QHBoxLayout();
    filterRow->setSpacing(10);

    auto makeCap = [filterCard](const QString& text) {
        QLabel* l = new QLabel(text, filterCard);
        l->setStyleSheet("color: #64748B; font-size: 12px; font-weight: 600; border: none; background: transparent;");
        return l;
    };

    dateFrom = new QDateEdit(QDate::currentDate(), filterCard);
    dateFrom->setCalendarPopup(true);
    dateFrom->setDisplayFormat("dd/MM/yyyy");
    dateFrom->setFixedWidth(145);
    dateFrom->setFixedHeight(38);

    dateTo = new QDateEdit(QDate::currentDate(), filterCard);
    dateTo->setCalendarPopup(true);
    dateTo->setDisplayFormat("dd/MM/yyyy");
    dateTo->setFixedWidth(145);
    dateTo->setFixedHeight(38);

    cbMovies = new QComboBox(filterCard);
    cbMovies->setMinimumWidth(220);
    cbMovies->setFixedHeight(38);

    btnApplyFilter = new QPushButton("Thống Kê", filterCard);
    btnApplyFilter->setCursor(Qt::PointingHandCursor);
    btnApplyFilter->setStyleSheet(Theme::primaryButtonStyle(38, 13));

    btnAllTime = new QPushButton("Toàn Bộ Thời Gian", filterCard);
    btnAllTime->setCursor(Qt::PointingHandCursor);
    btnAllTime->setStyleSheet(Theme::secondaryButtonStyle(38, 13));

    filterRow->addWidget(makeCap("Từ ngày:"));
    filterRow->addWidget(dateFrom);
    filterRow->addWidget(makeCap("Đến ngày:"));
    filterRow->addWidget(dateTo);
    filterRow->addWidget(makeCap("Phim:"));
    filterRow->addWidget(cbMovies, 1);
    filterRow->addWidget(btnApplyFilter);
    filterRow->addWidget(btnAllTime);

    lblFilterNote = new QLabel("Phạm vi: Toàn bộ thời gian", filterCard);
    lblFilterNote->setStyleSheet("color: #64748B; font-size: 12px; border: none; background: transparent;");

    filterCardLayout->addLayout(filterRow);
    filterCardLayout->addWidget(lblFilterNote);
    mainLayout->addWidget(filterCard);

    // Row 2: 2 KPI Cards
    QHBoxLayout* kpiRow = new QHBoxLayout();
    kpiRow->setSpacing(16);

    QFrame* revCard = new QFrame(this);
    revCard->setObjectName("kpiRevCard");
    revCard->setStyleSheet("QFrame#kpiRevCard { background-color: #FFFFFF; border: 1px solid #E5E7EB; border-radius: 10px; }");
    QVBoxLayout* revCardLayout = new QVBoxLayout(revCard);
    revCardLayout->setContentsMargins(22, 18, 22, 18);
    revCardLayout->setSpacing(4);

    QLabel* lblRevCap = new QLabel("Tổng doanh thu", revCard);
    lblRevCap->setStyleSheet("color: #64748B; font-size: 12px; font-weight: 600; border: none; background: transparent;");
    lblTotalRevenue = new QLabel("0 VND", revCard);
    lblTotalRevenue->setStyleSheet("color: #D97706; font-size: 26px; font-weight: 600; border: none; background: transparent;");
    revCardLayout->addWidget(lblRevCap);
    revCardLayout->addWidget(lblTotalRevenue);

    QFrame* tktCard = new QFrame(this);
    tktCard->setObjectName("kpiTktCard");
    tktCard->setStyleSheet("QFrame#kpiTktCard { background-color: #FFFFFF; border: 1px solid #E5E7EB; border-radius: 10px; }");
    QVBoxLayout* tktCardLayout = new QVBoxLayout(tktCard);
    tktCardLayout->setContentsMargins(22, 18, 22, 18);
    tktCardLayout->setSpacing(4);

    QLabel* lblTktCap = new QLabel("Vé đã bán", tktCard);
    lblTktCap->setStyleSheet("color: #64748B; font-size: 12px; font-weight: 600; border: none; background: transparent;");
    lblTotalTickets = new QLabel("0 vé", tktCard);
    lblTotalTickets->setStyleSheet("color: #1E293B; font-size: 26px; font-weight: 600; border: none; background: transparent;");
    tktCardLayout->addWidget(lblTktCap);
    tktCardLayout->addWidget(lblTotalTickets);

    kpiRow->addWidget(revCard, 1);
    kpiRow->addWidget(tktCard, 1);
    mainLayout->addLayout(kpiRow);

    // Row 3: Movie Revenue Ranking Table
    QLabel* lblRankTitle = new QLabel("Bảng xếp hạng doanh thu theo phim", this);
    lblRankTitle->setStyleSheet("color: #1E293B; font-size: 14px; font-weight: 600; background: transparent;");
    mainLayout->addWidget(lblRankTitle);

    tableRanking = new QTableWidget(0, 7, this);
    tableRanking->setHorizontalHeaderLabels({"Hạng", "Mã Phim", "Tên Phim", "Trạng Thái", "Số Vé Bán", "Doanh Thu", "Tỷ Trọng"});
    tableRanking->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableRanking->setSelectionMode(QAbstractItemView::SingleSelection);
    tableRanking->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableRanking->setAlternatingRowColors(true);
    tableRanking->verticalHeader()->setDefaultSectionSize(42);
    tableRanking->verticalHeader()->setVisible(false);
    tableRanking->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    tableRanking->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    tableRanking->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tableRanking->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    tableRanking->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    tableRanking->horizontalHeader()->setSectionResizeMode(5, QHeaderView::ResizeToContents);
    tableRanking->horizontalHeader()->setSectionResizeMode(6, QHeaderView::ResizeToContents);
    mainLayout->addWidget(tableRanking, 1);

    connect(btnApplyFilter, &QPushButton::clicked, this, &StatisticsWidget::onApplyFilter);
    connect(btnAllTime, &QPushButton::clicked, this, &StatisticsWidget::onAllTime);
    connect(cbMovies, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) {
        if (cbMovies->count() > 0) {
            updateStatisticsView();
        }
    });

    syncDefaultDateRange();
    refreshData();
}

void StatisticsWidget::syncDefaultDateRange() {
    auto& tickets = ticketManager->getAllTickets();
    QDate minDate;
    QDate maxDate;
    for (int i = 0; i < tickets.size(); ++i) {
        if (tickets[i].getTrangThai() == "CANCELLED") continue;
        QDate d = QDate::fromString(QString::fromStdString(tickets[i].getNgayMua()), "dd/MM/yyyy");
        if (!d.isValid()) continue;
        if (!minDate.isValid() || d < minDate) minDate = d;
        if (!maxDate.isValid() || d > maxDate) maxDate = d;
    }
    if (minDate.isValid() && maxDate.isValid()) {
        dateFrom->setDate(minDate);
        dateTo->setDate(maxDate);
    } else {
        dateFrom->setDate(QDate::currentDate());
        dateTo->setDate(QDate::currentDate());
    }
}

void StatisticsWidget::refreshData() {
    QString currentSelection = cbMovies->currentData().toString();
    cbMovies->blockSignals(true);
    cbMovies->clear();
    cbMovies->addItem("Tất cả phim", "");

    auto& allMovies = movieManager->getAllMovies();
    for (int i = 0; i < allMovies.size(); ++i) {
        QString label = QString::fromStdString(allMovies[i].getTenPhim());
        if (!allMovies[i].getTrangThai()) {
            label += " (Ngừng chiếu)";
        }
        cbMovies->addItem(label, QString::fromStdString(allMovies[i].getMaPhim()));
    }

    int idx = cbMovies->findData(currentSelection);
    cbMovies->setCurrentIndex(idx >= 0 ? idx : 0);
    cbMovies->blockSignals(false);

    if (!useDateFilter) {
        syncDefaultDateRange();
    }
    updateStatisticsView();
}

void StatisticsWidget::onApplyFilter() {
    if (dateFrom->date() > dateTo->date()) {
        QMessageBox::warning(this, "Khoảng Ngày Không Hợp Lệ", "Ngày bắt đầu không được lớn hơn ngày kết thúc!");
        return;
    }
    useDateFilter = true;
    updateStatisticsView();
}

void StatisticsWidget::onAllTime() {
    useDateFilter = false;
    syncDefaultDateRange();
    cbMovies->blockSignals(true);
    cbMovies->setCurrentIndex(0);
    cbMovies->blockSignals(false);
    updateStatisticsView();
}

void StatisticsWidget::updateStatisticsView() {
    std::string fromStr = useDateFilter ? dateFrom->date().toString("dd/MM/yyyy").toStdString() : "";
    std::string toStr = useDateFilter ? dateTo->date().toString("dd/MM/yyyy").toStdString() : "";
    std::string selectedMovieId = cbMovies->currentData().toString().toStdString();

    auto stats = StatisticManager::getMovieRevenueStats(
        ticketManager->getAllTickets(),
        showtimeManager->getAllShowtimes(),
        movieManager->getAllMovies(),
        fromStr, toStr, selectedMovieId
    );

    double totalRev = 0.0;
    int totalTickets = 0;
    for (int i = 0; i < stats.size(); ++i) {
        totalRev += stats[i].doanhThu;
        totalTickets += stats[i].soVeBan;
    }

    lblTotalRevenue->setText(QString("%L1 VND").arg(totalRev, 0, 'f', 0));
    lblTotalTickets->setText(QString("%L1 vé").arg(totalTickets));

    QString rangeText = useDateFilter
        ? QString("Từ %1 đến %2 (theo ngày mua)").arg(dateFrom->date().toString("dd/MM/yyyy"), dateTo->date().toString("dd/MM/yyyy"))
        : "Toàn bộ thời gian";
    QString movieText = selectedMovieId.empty() ? "Tất cả phim" : cbMovies->currentText();
    lblFilterNote->setText(QString("Phạm vi: %1  •  Phim: %2").arg(rangeText, movieText));

    tableRanking->setRowCount(0);
    QFont boldFont = tableRanking->font();
    boldFont.setBold(true);

    for (int i = 0; i < stats.size(); ++i) {
        tableRanking->insertRow(i);

        QTableWidgetItem* rankItem = new QTableWidgetItem(QString("#%1").arg(i + 1));
        rankItem->setTextAlignment(Qt::AlignCenter);
        rankItem->setFont(boldFont);
        rankItem->setForeground(QBrush(QColor(i < 3 && stats[i].doanhThu > 0 ? "#D97706" : "#64748B")));
        tableRanking->setItem(i, 0, rankItem);

        QTableWidgetItem* idItem = new QTableWidgetItem(QString::fromStdString(stats[i].maPhim));
        idItem->setTextAlignment(Qt::AlignCenter);
        idItem->setFont(boldFont);
        idItem->setForeground(QBrush(QColor("#64748B")));
        tableRanking->setItem(i, 1, idItem);

        QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(stats[i].tenPhim));
        nameItem->setFont(boldFont);
        tableRanking->setItem(i, 2, nameItem);

        QTableWidgetItem* statusItem = new QTableWidgetItem(stats[i].trangThai ? "Đang chiếu" : "Ngừng chiếu");
        statusItem->setTextAlignment(Qt::AlignCenter);
        statusItem->setFont(boldFont);
        statusItem->setForeground(QBrush(QColor(stats[i].trangThai ? "#059669" : "#94A3B8")));
        tableRanking->setItem(i, 3, statusItem);

        QTableWidgetItem* ticketItem = new QTableWidgetItem(QString("%L1 vé").arg(stats[i].soVeBan));
        ticketItem->setTextAlignment(Qt::AlignCenter);
        tableRanking->setItem(i, 4, ticketItem);

        QTableWidgetItem* revItem = new QTableWidgetItem(QString("%L1 VND").arg(stats[i].doanhThu, 0, 'f', 0));
        revItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        revItem->setFont(boldFont);
        revItem->setForeground(QBrush(QColor("#D97706")));
        tableRanking->setItem(i, 5, revItem);

        double share = (totalRev > 0.0) ? (stats[i].doanhThu * 100.0 / totalRev) : 0.0;
        QTableWidgetItem* shareItem = new QTableWidgetItem(QString("%1%").arg(share, 0, 'f', 1));
        shareItem->setTextAlignment(Qt::AlignCenter);
        tableRanking->setItem(i, 6, shareItem);
    }
}
