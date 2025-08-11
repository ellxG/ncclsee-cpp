#include "ncclsee/utils/EventPool.hpp"

#include <gtest/gtest.h>

#include <string>
#include <thread>

static constexpr size_t POOL_SIZE = 10'000;

static constexpr size_t CONCURRENT_THREADS = 4;

TEST(EventPoolTest, Emplace) {
    EventPool<std::string> pool(POOL_SIZE);

    for (size_t i = 0; i < POOL_SIZE; ++i) {
        auto [key, it, inserted] = pool.emplace("Event" + std::to_string(i));
        ASSERT_TRUE(inserted);
        ASSERT_TRUE(it != pool.end());
        ASSERT_EQ(key, i);
        ASSERT_EQ(it->second, "Event" + std::to_string(i));
    }
}

TEST(EventPoolTest, EmplaceOverflow) {
    EventPool<std::string> pool(POOL_SIZE);

    for (size_t i = 0; i < POOL_SIZE; ++i) {
        std::ignore = pool.emplace("Event" + std::to_string(i));
    }

    // Pool is full, adding another should flush the content
    auto [key, it, inserted] = pool.emplace("EventOverflow");
    ASSERT_TRUE(inserted);
    ASSERT_EQ(pool.size(), 1);
    ASSERT_EQ(key, POOL_SIZE);
    ASSERT_EQ(it->second, "EventOverflow");
}

TEST(EventPoolTest, EmplaceOverflowEven) {
    std::size_t removed = 0;
    auto removeEven = [&](const size_t key,
                          [[maybe_unused]] const auto &value) {
        if (key % 2 == 0) {
            ++removed;
            return FlushDecision::Remove;
        }
        return FlushDecision::Keep;
    };
    EventPool<std::string> pool(POOL_SIZE, removeEven);

    for (int i = 0; i < POOL_SIZE; ++i) {
        std::ignore = pool.emplace("Event" + std::to_string(i));
    }

    // Pool is full, adding another should flush the content
    auto [key, it, inserted] = pool.emplace("EventOverflow");
    ASSERT_TRUE(inserted);
    ASSERT_EQ(pool.size(), POOL_SIZE / 2 + 1); // Half of the events removed
    ASSERT_EQ(key, POOL_SIZE);
    ASSERT_EQ(it->second, "EventOverflow");
}

TEST(EventPoolTest, Insert) {
    EventPool<std::string> pool(POOL_SIZE);

    for (size_t i = 0; i < POOL_SIZE; ++i) {
        auto [key, it, inserted] = pool.insert("Event" + std::to_string(i));
        ASSERT_TRUE(inserted);
        ASSERT_EQ(key, i);
        ASSERT_EQ(it->second, "Event" + std::to_string(i));
    }
}

TEST(EventPoolTest, InsertOverflow) {
    EventPool<std::string> pool(POOL_SIZE);

    for (size_t i = 0; i < POOL_SIZE; ++i) {
        auto [key, it, inserted] = pool.insert("Event" + std::to_string(i));
    }

    // Pool is full, adding another should remove the oldest
    auto [key, it, inserted] = pool.insert("EventOverflow");
    ASSERT_TRUE(inserted);
    ASSERT_EQ(pool.size(), 1);
    ASSERT_EQ(key, POOL_SIZE);
    ASSERT_EQ(it->second, "EventOverflow");
}

TEST(EventPoolTest, InsertConcurrently) {
    EventPool<std::string> pool(CONCURRENT_THREADS * POOL_SIZE);

    auto inserter = [&](const int id) {
        for (int i = 0; i < POOL_SIZE; ++i) {
            pool.emplace("Event" + std::to_string(id * POOL_SIZE + i));
        }
    };

    std::vector<std::thread> threads;
    for (int i = 0; i < CONCURRENT_THREADS; ++i) {
        threads.emplace_back(inserter, i);
    }
    for (auto &th : threads) {
        th.join();
    }

    ASSERT_EQ(pool.size(), CONCURRENT_THREADS * POOL_SIZE);
    // Check that all events are present
    std::set<std::string> expected_events;
    for (int i = 0; i < CONCURRENT_THREADS * POOL_SIZE; ++i) {
        expected_events.insert("Event" + std::to_string(i));
    }
    std::set<std::string> actual_events;
    for (const auto &pair : pool) {
        actual_events.insert(pair.second);
    }
    for (const auto &event : expected_events) {
        ASSERT_TRUE(actual_events.find(event) != actual_events.end())
            << "Missing event: " << event;
    }
}

// TEST(EventPoolTest, OperatorBracket) {
//     EventPool<std::string> pool(POOL_SIZE);
//
//     for (size_t i = 0; i < POOL_SIZE; ++i) {
//         pool.emplace("Event" + std::to_string(i));
//     }
//
//     for (size_t i = 0; i < POOL_SIZE; ++i) {
//         ASSERT_EQ(pool[i], "Event" + std::to_string(i));
//     }
// }

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
