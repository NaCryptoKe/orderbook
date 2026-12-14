#pragma once

#include <cstdint>
#include <cstddef>
#include <list>
#include <unordered_map>
#include <vector>

using u64   = std::uint64_t;
using i64   = std::int64_t;
using u32   = std::uint32_t;
using size  = std::size_t;

/*
 * Bid: Someone wants to buy.
 * Ask: Someone wants to sell.
 */
enum class Side : std::uint8_t { Bid, Ask };

/*
 * Represents an individual order.
 *
 * id:     Unique identifier.
 * price:  Price in cents.
 * shares: Number of shares to buy/sell.
 * side:   Bid or Ask.
 */
struct Order {
    u64  id;
    i64  price;
    u32  shares;
    Side side;
};

/*
 * A price level represents all orders at the same price.
 *
 * Example: Bid at $10.25
 *
 * HEAD
 *  |
 *  v
 * [7521: 200 shares] -> [7522: 120 shares] -> nullptr
 *
 * Orders follow FIFO (First In, First Out).
 */
// list simply means linked-list
using Level = std::list<Order>;

class OrderBook {
public: // TODO: for debugging purposes, return to private leter
    // Actual order storage.
    std::vector<Level> levels_;

    /*
     * Maps a price to its corresponding slot in levels_.
     * Average lookup complexity: O(1).
     */
    std::unordered_map<i64, size> bid_level_;
    std::unordered_map<i64, size> ask_level_;

    /*
     * Maps an order ID to its position in a price-level queue.
     * Average lookup complexity: O(1).
     */
    std::unordered_map<u64, Level::iterator> by_id_;

    /*
     * Maintain sorted price levels.
     *
     * Bids: ascending.
     * Asks: descending.
     *
     * Best prices are at the back.
     */
    std::vector<i64> bid_prices_;
    std::vector<i64> ask_prices_;

private:
    size iter;

public:
    void add(const Order& o);
    bool cancel(u64 id);
};