#include "Exchange.h"

#include <chrono>
#include <algorithm>
#include <stdexcept>
#include <ctime>


const std::set<std::string> Exchange::VALID_INSTRUMENTS = {
    "Rose", "Lavender", "Lotus", "Tulip", "Orchid"
};


Exchange::Exchange(){

    for (const auto& instrument : VALID_INSTRUMENTS){

        orderBooks_.emplace(instrument, OrderBook());

    }


}


void Exchange::processOrder(Order order){

    order.orderId = generateOrderId();
    order.timestamp = getCurrentTimestamp();



    std::string rejectionReason;

    if (!validateOrder(order, rejectionReason)){
        reports_.push_back(makeReport(order, ExecutionStatus::Rejected, 0, 0, rejectionReason));
        return;
    }

    OrderBook& book = orderBooks_.at(order.instrument);

    if (isAggressive(order, book)){
        match(order, book);
    }else{
        reports_.push_back(makeReport(order, ExecutionStatus::New, order.quantity, order.price));
        addToBook(order, book);
    }
  
}

const std::vector<ExecutionReport>& Exchange::getReports() const {
    return reports_;
}


std::string Exchange::generateOrderId(){
    return "ord" + std::to_string(++orderCounter_);
}


std::string Exchange::getCurrentTimestamp() const {
    using namespace std::chrono;

    auto now = system_clock::now();
    auto ms  = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
    std::time_t t = system_clock::to_time_t(now);

    std::tm tm_buf{};
    gmtime_r(&t, &tm_buf);   // thread-safe POSIX variant

    char timePart[24];
    std::strftime(timePart, sizeof(timePart), "%Y%m%d-%H%M%S", &tm_buf);

    char result[32];
    std::snprintf(result, sizeof(result), "%s.%03lld",
                  timePart, static_cast<long long>(ms.count()));
    return result;
}


bool Exchange::validateOrder(const Order& order , std::string& reason) const{
    if (VALID_INSTRUMENTS.find(order.instrument) == VALID_INSTRUMENTS.end()){
        reason = "Invalid instrument";
        return false;
    }

    if (order.side != 1 && order.side != 2){
        reason = "Invalid side";
        return false;
    }

    if (order.price <= 0.0){
        reason = "Invalid price";
        return false;
    }

    if (order.quantity < 10 || order.quantity > 1000 || order.quantity % 10 != 0) {
        reason = "Invalid quantity";
        return false;
    }

    return true;
    
}


bool Exchange::isAggressive(const Order& order , const OrderBook& book) const{

    if (order.side == 1 ){
        return !book.sellSide.isEmpty() && order.price >= book.sellSide.getBestOrder().price;
    }else{
        return !book.buySide.isEmpty() && order.price <= book.buySide.getBestOrder().price;
    }
}


void Exchange::addToBook(const Order& order, OrderBook& book){
    if (order.side == 1){
        book.buySide.addOrder(order);
    }else{
        book.sellSide.addOrder(order);
    }
}



ExecutionReport Exchange::makeReport(const Order& order, ExecutionStatus status, int quantity, double price, const std::string& reason) const{
    ExecutionReport report;
    report.orderId = order.orderId;
    report.clientOrderId = order.clientOrderId;
    report.instrument = order.instrument;
    report.side = order.side;
    report.status = status;
    report.quantity = quantity;
    report.price = price;
    report.reason = reason;
    report.timestamp = order.timestamp;
    return report;
}


void Exchange::match(Order& order, OrderBook& book){

    OrderBookSide& oppositeSide = ( order.side == 1 ) ? book.sellSide : book.buySide;

    while( order.quantity > 0 &&  !oppositeSide.isEmpty()){
        Order& passiveOrder = oppositeSide.getBestOrder();

        const bool canMatch = ( order.side == 1) ? order.price >= passiveOrder.price : order.price <= passiveOrder.price;

        if (!canMatch){
            break;
        }


        const int executedQuantity = std::min(order.quantity , passiveOrder.quantity);

        const double executedPrice = passiveOrder.price;

        const std::string executedTime = getCurrentTimestamp();

        order.quantity -= executedQuantity;
        passiveOrder.quantity -= executedQuantity;

        const ExecutionStatus aggressiveStatus = ( order.quantity == 0) ? ExecutionStatus::Fill : ExecutionStatus::PFill;

        ExecutionReport aggressiveReport = makeReport(order, aggressiveStatus, executedQuantity, executedPrice);

        aggressiveReport.timestamp = executedTime;

        reports_.push_back(aggressiveReport);

        const ExecutionStatus passiveStatus = ( passiveOrder.quantity == 0) ? ExecutionStatus::Fill : ExecutionStatus::PFill;
        ExecutionReport passiveReport = makeReport(passiveOrder, passiveStatus, executedQuantity, executedPrice);

        passiveReport.timestamp = executedTime;

        reports_.push_back(passiveReport);

        if (passiveOrder.quantity == 0 ){
            oppositeSide.removeBest();
        }
    }

    if (order.quantity > 0){
        addToBook(order, book);
    }
}












