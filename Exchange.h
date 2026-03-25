#pragma once

#include <map>
#include <set>
#include <vector>

#include "OrderBook.h"
#include "ExecutionReport.h"
#include "Order.h"


class Exchange {
    public:
    Exchange();

    void processOrder(Order order);

    const std::vector<ExecutionReport>& getReports() const;

    private:
    std::map<std::string, OrderBook> orderBooks_;
    std::vector<ExecutionReport> reports_;
    int orderCounter_{0};

    static const std::set<std::string> VALID_INSTRUMENTS;

    std::string generateOrderId();
    std::string getCurrentTimestamp() const;

    bool validateOrder(const Order& order , std::string& reason) const;

    bool isAggressive(const Order& order , const OrderBook& book) const;

    void match(Order& order, OrderBook& book);

    void addToBook(const Order& order, OrderBook& book);

    ExecutionReport makeReport(const Order& order, ExecutionStatus status, int quantity, double price, const std::string& reason = "") const;
};