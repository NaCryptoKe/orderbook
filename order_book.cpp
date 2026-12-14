#include "order_book.h"
#include <iterator> // For std::prev
#include <iostream>
#include <cstdio>
#include <cassert>

void OrderBook::add(const Order& order) {
    // Conditional operator to check which side the order is
    auto& level_map = (order.side == Side::Bid) ? bid_level_ : ask_level_;
    auto& prices    = (order.side == Side::Bid) ? bid_prices_ : ask_prices_; 

    std::cout << "Id:\t" << order.id << "\n";
    std::cout << "Price:\t$" << order.price << "\n";
    std::cout << "Shares:\t" << order.shares << '\n';
    printf("Side:\t%s\n\n", (order.side == Side::Bid) ? "BID" : "ASK");

    /* 
     * Search through the unordered_map using order.price as key
     * it receives the iterator pointing to the matching element, if it exists.
    */
    auto it = level_map.find(order.price);

    size slot;

    if (it != level_map.end()) {
        // Price exists in the map
        std::cout << "Level map value: " << it->second;
        slot = it->second;
    }
    else {
        printf("Price doesn't exist yet.\n");
        // Price doesn't exist in the map
        // Lets add a new empty std::list<Order> to the vector levels_
        levels_.emplace_back();

        // Get the index of the last element
        slot = levels_.size() - 1;

        level_map.emplace(order.price, slot);
        levels_[slot].push_back(order);

        size iterator = 0;

        if (order.side == Side::Bid) {
            while (iterator < prices.size() && prices[iterator] < order.price)
                ++iterator;
        }
        else {
            while (iterator < prices.size() && prices[iterator] > order.price)
                ++iterator;
        }

        prices.insert(prices.begin() + iterator, order.price);
    }
}

bool OrderBook::cancel(std::uint64_t id) {
    return false;
}
