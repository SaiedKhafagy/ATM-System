#include "SupportManager.h"
#include <iostream>
#include <limits>

using std::cout;
using std::cin;
using std::string;
using std::unique_ptr;


bool SupportManager::createTicket(DatabaseManager& db, int userId, const string& category, int priority, const string& description) {
    if (db.insertSupportTicket(userId, category, priority, description)) {
        loadOpenTickets(db);
        return true;
    }
    return false;
}

void SupportManager::loadOpenTickets(DatabaseManager& db) {
    while (!ticketHeap.empty()) {
        ticketHeap.pop();
    }

    std::vector<SupportTicket> openTickets = db.getOpenSupportTickets();

    for (const auto& ticket : openTickets) {
        ticketHeap.push(ticket);
    }
}

void SupportManager::processNextUrgentTicket(DatabaseManager& db) {

    if (ticketHeap.empty()) {
        cout << "\n[Support Queue] No open tickets right now. All clear!\n";
        cout << "-----------------------------------\n";
        return;
    }

    SupportTicket topTicket = ticketHeap.top();

    string priorityLabel = (topTicket.priorityLevel == 3) ? "HIGH (URGENT)" :
        (topTicket.priorityLevel == 2) ? "MEDIUM" : "LOW";

    cout << "\n=== MOST URGENT SUPPORT TICKET ===\n";
    cout << "Ticket ID   : #" << topTicket.ticketId << "\n";
    cout << "User ID     : " << topTicket.userId << "\n";
    cout << "Priority    : [" << topTicket.priorityLevel << "] " << priorityLabel << "\n";
    cout << "Category    : " << topTicket.category << "\n";
    cout << "Description : " << topTicket.description << "\n";
    cout << "Remaining Open Tickets: " << ticketHeap.size() << "\n";
    cout << "==================================\n";

    string ans;
    cout << "Mark this ticket as RESOLVED? (yes/no): ";
    cin >> ans;

    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (ans == "yes" || ans == "Yes" || ans == "y" || ans == "Y") {
        if (db.resolveSupportTicket(topTicket.ticketId)) {
            ticketHeap.pop();
            cout << "[Success] Ticket #" << topTicket.ticketId << " resolved and removed from queue.\n";
            cout << "-----------------------------------\n";
        }
    }
    else {
        cout << "[Info] Ticket kept open at the top of the queue.\n";
        cout << "-----------------------------------\n";
    }
}

int SupportManager::getOpenTicketsCount() const {
    return static_cast<int>(ticketHeap.size());
}

void SupportManager::displayResolvedTickets(DatabaseManager& db) {
    std::vector<SupportTicket> resolved = db.getResolvedSupportTickets();

    if (resolved.empty()) {
        std::cout << "\n[Support History] No resolved tickets yet.\n";
        std::cout << "-----------------------------------\n";
        return;
    }

    std::cout << "\n=== RESOLVED SUPPORT TICKETS ===\n";
    for (const auto& t : resolved) {
        std::string priorityLabel = (t.priorityLevel == 3) ? "HIGH" :
            (t.priorityLevel == 2) ? "MEDIUM" : "LOW";
        std::cout << "Ticket #" << t.ticketId
            << " | User ID: " << t.userId
            << " | [" << priorityLabel << "] " << t.category << "\n"
            << "   Issue: " << t.description << "\n"
            << "-----------------------------------\n";
    }
}