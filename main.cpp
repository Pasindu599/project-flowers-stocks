
#include "Order.h"
#include "ExecutionReport.h"
#include "Exchange.h"



#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include <stdexcept>


// functions for csv files 


static std::vector<std::string> splitCSV(const std::string& line){

    std::vector<std::string> fields;

    std::istringstream ss(line);

    std::string token;

    while ( std::getline(ss, token , ',') ) {

        const auto* ws = " \t\r\n";
        const auto  s  = token.find_first_not_of(ws);
        const auto  e  = token.find_last_not_of(ws);
        fields.push_back(s == std::string::npos ? "" : token.substr(s, e - s + 1));

    }
    return fields;

}


static std::vector<Order> readOrders(const std::string& filename){
    std::ifstream in(filename);
    if (!in.is_open()){

        throw std::runtime_error("Could not open file: " + filename);

    }

    std::vector<Order> orders;

    std::string line;

    std::getline(in, line); // skip the header line

    while (std::getline(in,line))
    {
        if(line.empty()) continue; // skip empty lines

        const auto fileds = splitCSV(line);

        if (fileds.size() < 5){
            std::cerr << "Warning: skipping malformed line: " << line << std::endl;
            continue;
        }

        Order order;
        order.clientOrderId = fileds[0];
        order.instrument = fileds[1];


        try
        {
            order.side = std::stoi(fileds[2]);      // check if side is a valid integer
            order.quantity = std::stoi(fileds[3]);
            order.price = std::stod(fileds[4]);
            orders.push_back(order);
        }
        catch(...)
        {
            std::cerr << "Warning: skipping malformed line: " << line << std::endl;

        }
        
    }

    return orders;
    
}


static const char* execStatusStr(ExecutionStatus status){
    switch (status)
    {
    case ExecutionStatus::New:
        return "New";
    case ExecutionStatus::Rejected:
        return "Rejected";
    case ExecutionStatus::Fill:
        return "Fill";
    case ExecutionStatus::PFill:
        return "PFill";
    default:
        return "Unknown";
    }
}   



static void writeReports(const std::string& filename, const std::vector<ExecutionReport>& reports){
    std::ofstream out(filename);
    if (!out.is_open()){
        throw std::runtime_error("Could not open file: " + filename);
    }

    // write header
    out << "orderId,clientOrderId,instrument,side,status,quantity,price,reason,timestamp\n";

    for (const auto& report : reports){
        out << report.orderId << ","
            << report.clientOrderId << ","
            << report.instrument << ","
            << report.side << ","
            << execStatusStr(report.status) << ","
            << report.quantity << ","
            << report.price << ","
            << report.reason << ","
            << report.timestamp << "\n";
    }

    std::cout << "Execution reports written to: " << filename << std::endl;
}


int main(int argc, char* argv[]) {

    const std::string inputFile = (argc > 1) ? argv[1] : "orders.csv";
    const std::string outputFile = (argc > 2) ? argv[2] : "execution_rep.csv";


    try{

        std::cout << "Reading orders from: " << inputFile << std::endl;
        const auto orders = readOrders(inputFile);

        std::cout << "Loaded " << orders.size() << " orders. Processing..." << std::endl;


        Exchange exchange;

        for (const auto& order : orders){
            exchange.processOrder(order);
        }

        writeReports(outputFile, exchange.getReports());

    


    } catch (const std::exception& ex){
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }


    return 0;

}




