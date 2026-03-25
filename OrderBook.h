#pragma once

#include "OrderBookSide.h"


class OrderBook {
    public:

        OrderBookSide buySide;
        OrderBookSide sellSide;


        OrderBook(): buySide(SideType::Buy), sellSide(SideType::Sell) {

        }
};

