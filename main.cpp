#include "order_book.h"
#include <iostream>

int main()
{
    Order order1{7521, 1025, 200, Side::Bid};
    Order order2{7522, 1025, 50, Side::Bid};
    Order order3{7523, 1030, 100, Side::Bid};
    Order order4{ 7524, 1010, 150, Side::Bid };
    Order order5{ 7525, 1040, 300, Side::Bid };
    Order order6{ 7526, 1020, 100, Side::Bid };
    Order order7{ 7527, 1050, 100, Side::Ask };
    Order order8{ 7528, 1030, 200, Side::Ask };
    Order order9{ 7529, 1040, 150, Side::Ask };

    OrderBook orderbook;
    orderbook.add(order1);
    orderbook.add(order2);
    orderbook.add(order3);
    orderbook.add(order3);
    orderbook.add(order4);
    orderbook.add(order5);
    orderbook.add(order6);
    orderbook.add(order7);
    orderbook.add(order8);
    orderbook.add(order9);

    printf("\nBID PRICES: \n");
    for (size i = 0; i < orderbook.bid_prices_.size(); i++) {
        std::cout << i + 1 << ". " << orderbook.bid_prices_[i] << '\n';
    }

    printf("\nASK PRICES: \n");
    for (size i = 0; i < orderbook.ask_prices_.size(); i++) {
        std::cout << i + 1 << ". " << orderbook.ask_prices_[i] << '\n';
    }

    return 0;
}
