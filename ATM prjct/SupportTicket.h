#pragma once
#include <string>

struct SupportTicket {
    int ticketId;
    int userId;
    std::string category;
    int priorityLevel; // 3 = Urgent, 2 = Medium, 1 = Low
    std::string description;
    std::string status;

    bool operator < (const SupportTicket& other) const {
        if (priorityLevel != other.priorityLevel) {
            return priorityLevel < other.priorityLevel;
        }
        return ticketId > other.ticketId;
    }
};
