#include "OrderBook.h"

using std::cin;

int main() {
    OrderBook orderBook;
    orderBook.addOrder("order1", OrderBook::Side::BID, 95, 5);
    orderBook.addOrder("order2", OrderBook::Side::BID, 96, 5);
    orderBook.addOrder("order3", OrderBook::Side::ASK, 105, 5);
    orderBook.addOrder("order4", OrderBook::Side::ASK, 104, 5);
    cout << "best bid is " << orderBook.getBestBid() << endl;
    cout << "best ask is " << orderBook.getBestAsk() << endl;
    orderBook.cancelOrder("order2");
    orderBook.cancelOrder("order1");
    orderBook.cancelOrder("order3");
    orderBook.cancelOrder("order4");
    cout << "best bid is " << orderBook.getBestBid() << endl;
    cout << "best ask is " << orderBook.getBestAsk() << endl;
}