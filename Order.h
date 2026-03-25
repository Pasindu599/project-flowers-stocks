#pragma once

#include <string>

struct Order {
    std::string orderId;       
    std::string clientOrderId;  
    std::string instrument;     
    int         side{0};        
    int         quantity{0};    
    double      price{0.0};     
    std::string timestamp;      
};

