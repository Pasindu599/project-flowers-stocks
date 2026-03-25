#include "OrderBookSide.h"

#include <stdexcept>




OrderBookSide::OrderBookSide(SideType side) : sideType_(side) {}

void OrderBookSide::addOrder(const Order& order) {

    auto it = orders_.begin();


    if ( sideType_ == SideType::Buy ) {

        while ( it != orders_.end() && it->price >= order.price){

            ++it;

        }
    }else{
        while ( it != orders_.end() && it->price <= order.price){

            ++it;

        }
    }

    orders_.insert(it,order);
    
}



Order& OrderBookSide::getBestOrder() {
    if (orders_.empty()) {
        throw std::runtime_error("No orders on the side");
    }

    return orders_.front();
}


const Order& OrderBookSide::getBestOrder() const {
    if (orders_.empty()) {
        throw std::runtime_error("No orders on the side");
    }

    return orders_.front();
}


void OrderBookSide::removeBest(){
    if (orders_.empty()) {
        throw std::runtime_error("No orders on the side");
    }

    orders_.erase(orders_.begin());
}


bool OrderBookSide::isEmpty() const {
    return orders_.empty();
}