#pragma once
#include <queue>
#include "DatabaseManager.h"
#include "SupportTicket.h"


class SupportManager {
private:
    std::priority_queue<SupportTicket> ticketHeap;

public:
    bool createTicket(DatabaseManager& db, int userId, const std::string& category, int priority, const std::string& description);
    void loadOpenTickets(DatabaseManager& db);
    void processNextUrgentTicket(DatabaseManager& db);
    int getOpenTicketsCount() const;
    void displayResolvedTickets(DatabaseManager& db);
};
