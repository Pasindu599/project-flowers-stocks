enum class SideType {
    Buy , 
    Sell
};

#include "Order.h"
#include <vector>


class OrderBookSide {

    private:
    SideType sideType_;
    std::vector<Order> orders_;


    public:
    explicit OrderBookSide(SideType side);


    void addOrder(const Order& order);

    Order& getBestOrder();
    const Order& getBestOrder() const;

    void removeBest();

    bool isEmpty() const;

};


    
