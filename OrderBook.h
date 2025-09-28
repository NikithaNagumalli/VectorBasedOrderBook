#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <set>
#include <unordered_map>

using std::cout;
using std::endl;
using std::stod;
using std::stoi;
using std::vector;
using std::string;
using std::set;
using std::unordered_map;

struct OrderInfo {
    //set<string> orderIds; 
    double price{};
    int qty{};
    int side;
};

class OrderBook {
    private:
        const double basePrice = 95.00;
        const size_t range = 1000; // number of ticks
        const double tick_size = 0.01; // in dollars
        vector<int> bids = vector<int>(range); // side = 1
        vector<int> asks = vector<int>(range); // side = 2
        int bestBidIndex = -1;
        int bestAskIndex = -1;
        unordered_map<string, OrderInfo> orderMap;

        int getIndex(double price) {
            return floor((price - basePrice) / tick_size);
        }
    
    public:
        enum Side {
            BID,
            ASK
        };
        void addOrder(string orderId, int side, double price, int qty);
        void cancelOrder(string orderId);
        double getBestBid(bool print = true);
        double getBestAsk(bool print = true);
        void printBook();
};