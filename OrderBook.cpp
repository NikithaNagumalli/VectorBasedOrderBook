#include "OrderBook.h"

void OrderBook::addOrder(string orderId, int side, double price, int qty) {
    if (orderMap.find(orderId) != orderMap.end()) {
        cout << "Duplicate OrderId" << endl;
        return;
    }

    OrderInfo orderInfo;
    //orderInfo.orderIds.insert(orderId);
    orderInfo.price = price;
    orderInfo.qty = qty;
    orderInfo.side = side;
    int index = getIndex(price);
    if (side == Side::BID) {
        bids[index] += qty;
        if (price > getBestBid(false) || getBestBid(false) == -1) {
            bestBidIndex = index;
        }
    }
    
    if (side == Side::ASK) {
        asks[index] += qty;
        if (price < getBestAsk(false) || getBestAsk(false) == -1) {
            bestAskIndex = index;
        }
    }
    
    orderMap[orderId] = orderInfo;
    return;
}

void OrderBook::cancelOrder(string orderId) {
    if (orderMap.find(orderId) == orderMap.end()) {
        cout << "Non-existent OrderId" << endl;
        return;
    }
    OrderInfo orderInfo = orderMap[orderId];
    int index = getIndex(orderInfo.price);
    if (orderInfo.side == Side::BID) {
        bids[index] -= orderInfo.qty;
        if (bids[index] == 0) {
            for (int i = index; i >= 0; i--) {
                if (bids[i] != 0) {
                    bestBidIndex = i;
                    break;
                }
            }

            if (bestBidIndex == index) {
                bestBidIndex = -1;
            }
        }
    }
    if (orderInfo.side == Side::ASK) {
        asks[index] -= orderInfo.qty;
        if (asks[index] == 0) {
            for (int i = index; i < asks.size(); i++) {
                if (asks[i] != 0) {
                    bestAskIndex = i;
                    break;
                }
            }

            if (bestAskIndex == index) {
                bestAskIndex = -1;
            }
        }
    }
    orderMap.erase(orderId);
    return;
}

double OrderBook::getBestBid(bool print) {
    if (bestBidIndex == -1) {
        if (print) {
            cout << "No bids in the book" << endl;
        }
        return -1;
    }
    return bestBidIndex * tick_size + basePrice;
}

double OrderBook::getBestAsk(bool print) {
    if (bestAskIndex == -1) {
        if (print) {
            cout << "No asks in the book" << endl;
        }
        return -1;
    }
    return bestAskIndex * tick_size + basePrice;
}

void OrderBook::printBook() {
    return;
}