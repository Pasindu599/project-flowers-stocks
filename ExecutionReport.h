#pragma once

#include <string>

enum class ExecutionStatus {
    New = 0,
    Rejected = 1,
    Fill = 2, 
    PFill = 3
};


struct ExecutionReport {
    std::string  orderId;
    std::string clientOrderId;
    std::string instrument;
    int side{0};
    ExecutionStatus status{ExecutionStatus::New};
    int quantity{0};
    double price{0.0};
    std::string reason;
    std::string timestamp;

};

