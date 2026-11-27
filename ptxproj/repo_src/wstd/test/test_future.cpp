#include <wago/future.hpp>

#include <gtest/gtest.h>

#include <array>
#include <list>
#include <thread>
#include <vector>


TEST(wstd_future, empty_future)
{
    wago::future<int> f;

	ASSERT_FALSE(f.valid()) << "Empty future must be invalid.";
	ASSERT_FALSE(f.ready()) << "Empty future must not be ready.";
	ASSERT_FALSE(f.dismissed()) << "Empty future must not be dismissed.";

	ASSERT_FALSE(f.has_value()) << "Empty future must not have value.";
	ASSERT_FALSE(f.has_exception()) << "Empty future must not have exception (value).";


    try {
        (void)f.get();
        FAIL() << "Empty future should throw on 'get'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'get' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'get' - unknown exception thrown instead.";
    }


    try {
        (void)f.get_exception();
        FAIL() << "Empty future should throw on 'get_exception'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'get_exception' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'get_exception'"\
                  " - unknown exception thrown instead.";
    }


    try {
        f.wait();
        FAIL() << "Empty future should throw on 'wait'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'wait' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'wait' - unknown exception thrown instead.";
    }


    try {
        (void)f.wait_for(std::chrono::milliseconds(30));
        FAIL() << "Empty future should throw on 'wait_for'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'wait_for' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'wait_for' - unknown exception thrown instead.";
    }


    try {
        (void)f.wait_until(std::chrono::system_clock::now() + std::chrono::milliseconds(30));
        FAIL() << "Empty future should throw on 'wait_until'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'wait_until' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'wait_until'"\
                  " - unknown exception thrown instead.";
    }


    try {
        f.dismiss();
    }
    catch (...) {
        FAIL() << "Empty future should allow dismissal without throwing exceptions.";
    }


    try {
        f.set_notifier([](int) {});
        FAIL() << "Empty future should throw on 'set_notifier'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'set_notifier' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'set_notifier'"\
                  " - unknown exception thrown instead.";
    }


    try {
        f.set_exception_notifier([](std::exception_ptr) {});
        FAIL() << "Empty future should throw on 'set_exception_notifier'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'set_exception_notifier' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'set_exception_notifier'"\
                  " - unknown exception thrown instead.";
    }
}


TEST(wstd_future, move)
{
    wago::promise<int> pA;
    wago::future<int> fA;

    try {
        wago::promise<int> p1;
        wago::future<int> f1(p1.get_future());
        wago::promise<int> p2(std::move(p1));
        wago::future<int> f2(std::move(f1));

        pA = std::move(p2);
        fA = std::move(f2);
    }
    catch (...) {
        FAIL() << "Moving future or promise failed (1).";
    }

    try {
        wago::promise<int> pB(std::move(pA));
        wago::future<int> fB(std::move(fA));

        pB = wago::promise<int>();
        fB = wago::future<int>();
    }
    catch (...) {
        FAIL() << "Moving future or promise failed (2).";
    }
}


TEST(wstd_future, basic_promise)
{
    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();

        ASSERT_TRUE(f.valid()) << "Freshly constructed promise shall return valide future.";
        ASSERT_TRUE(p.execute()) << "Freshly constructed promise shall be in 'execute' state.";
    }

    {
        wago::promise<int> p;

        try {
            p.set_value(3);
        }
        catch (...) {
            FAIL() << "Freshly constructed promise shall allow to set value.";
        }
    }

    {
        wago::promise<int> p;

        try {
            p.set_exception(std::make_exception_ptr(std::runtime_error("an exception")));
        }
        catch (...) {
            FAIL() << "Freshly constructed promise shall allow to set exception.";
        }
    }
}


TEST(wstd_future, single_future_get)
{
    using namespace std::chrono_literals;

    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(3); });

    ASSERT_TRUE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());

    const int result = f.get();

    th.join();

    ASSERT_FALSE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
    ASSERT_TRUE(3 == result);
}


// This test check if future can return a valid result if the source promise is already gone.
// This checks if there is a bug present with deallocated memory usage. Unfortunately this bug
// does not necessarily cause failure of the unit tests as the memory is phisically still available.
// Results are visible only under valgrind.
TEST(wstd_future, promise_gone_single_future_get)
{
    using namespace std::chrono_literals;

    wago::future<int> f;

    {
        wago::promise<int> p;
        f = p.get_future();

        std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(3); });

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        th.join();
    }

    const int result = f.get();

    ASSERT_FALSE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
    ASSERT_TRUE(3 == result);
}


// This test check if future can return a valid result if the source promise is already gone.
// This checks if there is a bug present with deallocated memory usage. Unfortunately this bug
// does not necessarily cause failure of the unit tests as the memory is phisically still available.
// Results are visible only under valgrind.
TEST(wstd_future, promise_gone_single_future_exception)
{
    using namespace std::chrono_literals;

    wago::future<int> f;

    {
        wago::promise<int> p;
        f = p.get_future();

        std::thread th([&p]
        {
            std::this_thread::sleep_for(10ms);
            p.set_exception(std::make_exception_ptr(std::runtime_error("an exception")));
        });

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        th.join();
    }

    const std::exception_ptr result = f.get_exception();

    ASSERT_FALSE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
    ASSERT_TRUE(nullptr != result);
}


TEST(wstd_future, future_notifier)
{
    using namespace std::chrono_literals;

    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();
        int result = 0;

        f.set_notifier([&result](int&& value) { result = value; });

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        p.set_value(3);

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(3 == result);
    }
    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();
        int result = 0;

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        p.set_value(3);
        f.set_notifier([&result](int&& value) { result = value; });

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(3 == result);
    }
    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();
        std::mutex guard;
        std::condition_variable cv_guard;
        int result = 0;

        f.set_notifier([&result, &guard, &cv_guard](int&& value)
            {
                std::unique_lock<std::mutex> lock(guard);
                result = value;
                cv_guard.notify_all();
            });

        std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(3); });

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::unique_lock<std::mutex> lock(guard);
        const bool success = cv_guard.wait_for(lock, 50ms, [&result] { return 3 == result; });

        th.join();

        ASSERT_TRUE(success);
        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(3 == result);
    }
}


// The purpose of this class is to detect when it was copied.
// Objects of this class should be always moved, despite the fact
// that copy ctor and operator exist.
// If any object was copied along of what should be a chain of moves
// it is considered a fatal error.
struct tmove
{
    bool copied = false;
    bool moved = false;
    int value = 0;          // This is just a test value.

    inline tmove() = default;

    inline tmove(int v) noexcept
        : value(v) {}

    inline tmove(const tmove& rhs) noexcept
        : copied(true), value(rhs.value)
    {
        //std::cout << "tmove: copy ctor." << std::endl;
    }

    inline tmove(tmove&& rhs) noexcept
        : copied(rhs.copied), moved(true), value(std::exchange(rhs.value, 0))
    {
        rhs.moved = true;
        //std::cout << "tmove: move ctor." << std::endl;
    }

    inline tmove& operator=(const tmove& rhs) noexcept
    {
        if (this != &rhs)
        {
            copied = true;
            value = rhs.value;
        }
        //std::cout << "tmove: copy operator." << std::endl;
        return *this;
    }

    inline tmove& operator=(tmove&& rhs) noexcept
    {
        copied = rhs.copied;
        moved = true;
        rhs.moved = true;
        std::swap(value, rhs.value);
        //std::cout << "tmove: move operator." << std::endl;
        return *this;
    }

    inline bool is_consistent() const noexcept
        { return !(copied && moved); }
};


TEST(wstd_future, tmove)
{
    // Just to check if tmove does what it should do.

    tmove t1(3);
    tmove t2 = t1;

    ASSERT_TRUE(t2.is_consistent());
    ASSERT_TRUE(t2.copied);

    tmove t3 = std::move(t1);

    ASSERT_TRUE(t3.is_consistent());
    ASSERT_TRUE(t3.moved);
    ASSERT_TRUE(0 == t1.value);
    ASSERT_TRUE(3 == t3.value);

    tmove t4 = std::move(t2);

    ASSERT_FALSE(t4.is_consistent());
    ASSERT_TRUE(t4.copied);
    ASSERT_TRUE(t4.moved);
}


TEST(wstd_future, value_move_get)
{
    wago::promise<tmove> p;
    wago::future<tmove> f = p.get_future();

    tmove src_val(3);

    // p.set_value(src_val); // This statement should fail compilation.
    p.set_value(std::move(src_val));
    ASSERT_TRUE(0 == src_val.value);
    ASSERT_TRUE(src_val.is_consistent());
    ASSERT_FALSE(src_val.copied);
    ASSERT_TRUE(src_val.moved);

    tmove res_val = f.get();
    ASSERT_TRUE(3 == res_val.value);
    ASSERT_TRUE(res_val.is_consistent());
    ASSERT_FALSE(res_val.copied);
    ASSERT_TRUE(res_val.moved);
}


TEST(wstd_future, value_move_notifier)
{
    {
        wago::promise<tmove> p;
        wago::future<tmove> f = p.get_future();
        tmove res_val;

        f.set_notifier([&res_val](tmove&& value)
        {
            res_val = std::move(value);
        });

        tmove src_val(3);

        p.set_value(std::move(src_val));

        ASSERT_TRUE(0 == src_val.value);
        ASSERT_TRUE(src_val.is_consistent());
        ASSERT_FALSE(src_val.copied);
        ASSERT_TRUE(src_val.moved);

        ASSERT_TRUE(3 == res_val.value);
        ASSERT_TRUE(res_val.is_consistent());
        ASSERT_FALSE(res_val.copied);
        ASSERT_TRUE(res_val.moved);
    }
    {
        wago::promise<tmove> p;
        wago::future<tmove> f = p.get_future();
        tmove res_val;

        tmove src_val(3);

        p.set_value(std::move(src_val));

        f.set_notifier([&res_val](tmove&& value)
        {
            res_val = std::move(value);
        });

        ASSERT_TRUE(0 == src_val.value);
        ASSERT_TRUE(src_val.is_consistent());
        ASSERT_FALSE(src_val.copied);
        ASSERT_TRUE(src_val.moved);

        ASSERT_TRUE(3 == res_val.value);
        ASSERT_TRUE(res_val.is_consistent());
        ASSERT_FALSE(res_val.copied);
        ASSERT_TRUE(res_val.moved);
    }
}


TEST(wstd_future, future_wait)
{
    using namespace std::chrono_literals;

    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(3); });

    ASSERT_TRUE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());

    f.wait();
    th.join();

    ASSERT_TRUE(f.valid());
    ASSERT_TRUE(f.ready());
    ASSERT_TRUE(f.has_value());
    ASSERT_FALSE(f.has_exception());

    const int result = f.get();

    ASSERT_FALSE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
}


TEST(wstd_future, future_wait_for)
{
    using namespace std::chrono_literals;

    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(3); });
        std::future_status fs = f.wait_for(30ms);

        ASSERT_TRUE(std::future_status::ready == fs);
        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_TRUE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        const int result = f.get();
        th.join();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::thread th([&p] { std::this_thread::sleep_for(30ms); p.set_value(3); });
        std::future_status fs = f.wait_for(10ms);

        ASSERT_TRUE(std::future_status::timeout == fs);
        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        const int result = f.get();
        th.join();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
}


TEST(wstd_future, future_wait_until)
{
    using namespace std::chrono_literals;

    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(3); });
        std::future_status fs = f.wait_until(std::chrono::system_clock::now() + 30ms);

        ASSERT_TRUE(std::future_status::ready == fs);
        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_TRUE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        const int result = f.get();
        th.join();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::thread th([&p] { std::this_thread::sleep_for(30ms); p.set_value(3); });
        std::future_status fs = f.wait_until(std::chrono::system_clock::now() + 10ms);

        ASSERT_TRUE(std::future_status::timeout == fs);
        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        const int result = f.get();
        th.join();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
}


TEST(wstd_future, wait_for_any)
{
    using namespace std::chrono_literals;

    constexpr std::size_t size = 100;
    constexpr std::size_t active = 33;

    std::array<wago::promise<int>, size> promises;
    std::array<wago::future<int>, size> futures;

    for (std::size_t i = 0; i < size; ++i)
        futures[i] = promises[i].get_future();

    std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(33); });

    auto first = wago::wait_for_any(std::begin(futures), std::end(futures));

    th.join();

    ASSERT_TRUE(first != std::begin(futures));
    ASSERT_TRUE(first != std::end(futures));
    ASSERT_TRUE(33 == first->get());
}


TEST(wstd_future, wait_for_any_vector)
{
    using namespace std::chrono_literals;

    constexpr std::size_t size = 100;
    constexpr std::size_t active = 33;

    std::array<wago::promise<int>, size> promises;
    std::vector<wago::future<int>> futures;

    for (wago::promise<int>& p : promises)
        futures.push_back(p.get_future());

    ASSERT_TRUE(size == futures.size());

    std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(33); });

    auto first = wago::wait_for_any(std::begin(futures), std::end(futures));

    th.join();

    ASSERT_TRUE(first != std::begin(futures));
    ASSERT_TRUE(first != std::end(futures));
    ASSERT_TRUE(33 == first->get());
}


TEST(wstd_future, wait_for_any_list)
{
    using namespace std::chrono_literals;

    constexpr std::size_t size = 100;
    constexpr std::size_t active = 33;

    std::array<wago::promise<int>, size> promises;
    std::list<wago::future<int>> futures;

    for (wago::promise<int>& p : promises)
        futures.push_back(p.get_future());

    ASSERT_TRUE(size == futures.size());

    std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(33); });

    auto first = wago::wait_for_any(std::begin(futures), std::end(futures));

    th.join();

    ASSERT_TRUE(first != std::begin(futures));
    ASSERT_TRUE(first != std::end(futures));
    ASSERT_TRUE(33 == first->get());
}


TEST(wstd_future, wait_for_any_for)
{
    using namespace std::chrono_literals;

    {
        constexpr std::size_t size = 100;
        constexpr std::size_t active = 33;

        std::array<wago::promise<int>, size> promises;
        std::array<wago::future<int>, size> futures;

        for (std::size_t i = 0; i < size; ++i)
            futures[i] = promises[i].get_future();

        std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(33); });

        auto first = wago::wait_for_any_for(std::begin(futures), std::end(futures), 50ms);

        th.join();

        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first != std::end(futures));
        ASSERT_TRUE(33 == first->get());
    }
    {
        constexpr std::size_t size = 100;
        constexpr std::size_t active = 33;

        std::array<wago::promise<int>, size> promises;
        std::array<wago::future<int>, size> futures;

        for (std::size_t i = 0; i < size; ++i)
            futures[i] = promises[i].get_future();

        std::thread th([&promises] { std::this_thread::sleep_for(20ms); promises[active].set_value(33); });

        auto first = wago::wait_for_any_for(std::begin(futures), std::end(futures), 10ms);


        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first == std::end(futures));

        first = wago::wait_for_any(std::begin(futures), std::end(futures));
        th.join();

        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first != std::end(futures));
        ASSERT_TRUE(33 == first->get());
    }
}


TEST(wstd_future, wait_for_any_until)
{
    using namespace std::chrono_literals;

    {
        constexpr std::size_t size = 100;
        constexpr std::size_t active = 33;

        std::array<wago::promise<int>, size> promises;
        std::array<wago::future<int>, size> futures;

        for (std::size_t i = 0; i < size; ++i)
            futures[i] = promises[i].get_future();

        std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(33); });

        auto first = wago::wait_for_any_until(std::begin(futures), std::end(futures),
                                              std::chrono::system_clock::now() + 50ms);

        th.join();

        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first != std::end(futures));
        ASSERT_TRUE(33 == first->get());
    }
    {
        constexpr std::size_t size = 100;
        constexpr std::size_t active = 33;

        std::array<wago::promise<int>, size> promises;
        std::array<wago::future<int>, size> futures;

        for (std::size_t i = 0; i < size; ++i)
            futures[i] = promises[i].get_future();

        std::thread th([&promises] { std::this_thread::sleep_for(20ms); promises[active].set_value(33); });

        auto first = wago::wait_for_any_until(std::begin(futures), std::end(futures),
                                              std::chrono::system_clock::now() + 10ms);


        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first == std::end(futures));

        first = wago::wait_for_any(std::begin(futures), std::end(futures));
        th.join();

        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first != std::end(futures));
        ASSERT_TRUE(33 == first->get());
    }
}


TEST(wstd_future, resolved_future_value)
{
    using namespace std::chrono_literals;

    {
        wago::future<int> f = wago::resolved_future(55);

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_TRUE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        const int result = f.get();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(55 == result);
    }
    {
        const int result = wago::resolved_future(66).get();

        ASSERT_TRUE(66 == result);
    }
}


TEST(wstd_future, resolved_future_exception)
{
    using namespace std::chrono_literals;

    {
        wago::future<int> f = wago::resolved_future<int>(
                    std::make_exception_ptr(std::runtime_error("an exception")));

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_TRUE(f.has_exception());

        const std::exception_ptr result = f.get_exception();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(nullptr != result);
    }
    {
        const std::exception_ptr result = wago::resolved_future<int>(
                    std::make_exception_ptr(std::runtime_error("an exception"))).get_exception();

        ASSERT_TRUE(nullptr != result);
    }
}


TEST(wstd_future, dismissal_notifier_promise_ctor)
{
    int value = 0;
    wago::promise<int> prom = wago::promise<int>::create_with_dismiss_notifier([&value]() { value = 1; });
    wago::future<int> fut(prom.get_future());

    ASSERT_EQ(0, value);

    fut.dismiss();

    ASSERT_EQ(1, value);

    fut.dismiss();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_future_set_notifier_double_future)
{
    int value = 0;


    wago::promise<int> promB = wago::promise<int>::create_with_dismiss_notifier([&value]() { ++value; });
    wago::future<int> futB(promB.get_future());


    wago::promise<int> promF = wago::promise<int>::create_with_dismiss_notifier([&futB]() { futB.dismiss(); });
    wago::future<int> futF(promF.get_future());


    ASSERT_EQ(0, value);

    futF.dismiss();

    ASSERT_EQ(1, value);

    futF.dismiss();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_future_set_notifier_double_future_2)
{
    using namespace std::chrono_literals;

    std::mutex prot;
    std::condition_variable guard;
    int value = 0;

    wago::promise<int> promB = wago::promise<int>::create_with_dismiss_notifier([&prot, &guard, &value]() {
            std::unique_lock<std::mutex> lock(prot);
            ++value;
            guard.notify_all();
        });
    wago::future<int> futB(promB.get_future());

    wago::promise<int> promF = wago::promise<int>::create_with_dismiss_notifier([&futB]() { futB.dismiss(); });
    wago::future<int> futF(promF.get_future());

    ASSERT_EQ(0, value);

    std::thread th([&futF] { std::this_thread::sleep_for(20ms); futF.dismiss(); });

    ASSERT_EQ(0, value);

    {
        std::unique_lock<std::mutex> lock(prot);

        guard.wait(lock, [&value] { return 0 < value; });
    }

    th.join();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, void_type_empty_future)
{
    wago::future<void> f;

	ASSERT_FALSE(f.valid()) << "Empty future must be invalid.";
	ASSERT_FALSE(f.ready()) << "Empty future must not be ready.";
	ASSERT_FALSE(f.dismissed()) << "Empty future must not be dismissed.";

	ASSERT_FALSE(f.has_value()) << "Empty future must not have value.";
	ASSERT_FALSE(f.has_exception()) << "Empty future must not have exception (value).";


    try {
        f.get();
        FAIL() << "Empty future should throw on 'get'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'get' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'get' - unknown exception thrown instead.";
    }


    try {
        f.get_exception();
        FAIL() << "Empty future should throw on 'get_exception'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'get_exception' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'get_exception'"\
                  " - unknown exception thrown instead.";
    }


    try {
        f.wait();
        FAIL() << "Empty future should throw on 'wait'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'wait' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'wait' - unknown exception thrown instead.";
    }


    try {
        (void)f.wait_for(std::chrono::milliseconds(30));
        FAIL() << "Empty future should throw on 'wait_for'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'wait_for' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'wait_for' - unknown exception thrown instead.";
    }


    try {
        (void)f.wait_until(std::chrono::system_clock::now() + std::chrono::milliseconds(30));
        FAIL() << "Empty future should throw on 'wait_until'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'wait_until' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'wait_until'"\
                  " - unknown exception thrown instead.";
    }


    try {
        f.dismiss();
    }
    catch (...) {
        FAIL() << "Empty future should allow dismissal without throwing exceptions.";
    }


    try {
        f.set_notifier([]() {});
        FAIL() << "Empty future should throw on 'set_notifier'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'set_notifier' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'set_notifier'"\
                  " - unknown exception thrown instead.";
    }


    try {
        f.set_exception_notifier([](std::exception_ptr) {});
        FAIL() << "Empty future should throw on 'set_exception_notifier'.";
    }
    catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code()) <<
            "Empty future should throw std::future_error on 'set_exception_notifier' with "\
            "std::future_errc::future_already_retrieved error code.";
    }
    catch (...) {
        FAIL() << "Empty future should throw std::future_error on 'set_exception_notifier'"\
                  " - unknown exception thrown instead.";
    }
}


TEST(wstd_future, void_type_move)
{
    wago::promise<void> pA;
    wago::future<void> fA;

    try {
        wago::promise<void> p1;
        wago::future<void> f1(p1.get_future());
        wago::promise<void> p2(std::move(p1));
        wago::future<void> f2(std::move(f1));

        pA = std::move(p2);
        fA = std::move(f2);
    }
    catch (...) {
        FAIL() << "Moving future or promise failed (1).";
    }

    try {
        wago::promise<void> pB(std::move(pA));
        wago::future<void> fB(std::move(fA));

        pB = wago::promise<void>();
        fB = wago::future<void>();
    }
    catch (...) {
        FAIL() << "Moving future or promise failed (2).";
    }
}


TEST(wstd_future, void_type_basic_promise)
{
    {
        wago::promise<void> p;
        wago::future<void> f = p.get_future();

        ASSERT_TRUE(f.valid()) << "Freshly constructed promise shall return valide future.";
        ASSERT_TRUE(p.execute()) << "Freshly constructed promise shall be in 'execute' state.";
    }

    {
        wago::promise<void> p;

        try {
            p.set_value();
        }
        catch (...) {
            FAIL() << "Freshly constructed promise shall allow to set value.";
        }
    }

    {
        wago::promise<void> p;

        try {
            p.set_exception(std::make_exception_ptr(std::runtime_error("an exception")));
        }
        catch (...) {
            FAIL() << "Freshly constructed promise shall allow to set exception.";
        }
    }
}


TEST(wstd_future, void_type_single_future_get)
{
    using namespace std::chrono_literals;

    wago::promise<void> p;
    wago::future<void> f = p.get_future();

    std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(); });

    ASSERT_TRUE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());

    f.get();

    th.join();

    ASSERT_FALSE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
}


// This test check if future can return a valid result if the source promise is already gone.
// This checks if there is a bug present with deallocated memory usage. Unfortunately this bug
// does not necessarily cause failure of the unit tests as the memory is phisically still available.
// Results are visible only under valgrind.
TEST(wstd_future, void_type_promise_gone_single_future_get)
{
    using namespace std::chrono_literals;

    wago::future<void> f;

    {
        wago::promise<void> p;
        f = p.get_future();

        std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(); });

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        th.join();
    }

    f.get();

    ASSERT_FALSE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
}


// This test check if future can return a valid result if the source promise is already gone.
// This checks if there is a bug present with deallocated memory usage. Unfortunately this bug
// does not necessarily cause failure of the unit tests as the memory is phisically still available.
// Results are visible only under valgrind.
TEST(wstd_future, void_type_promise_gone_single_future_exception)
{
    using namespace std::chrono_literals;

    wago::future<void> f;

    {
        wago::promise<void> p;
        f = p.get_future();

        std::thread th([&p]
        {
            std::this_thread::sleep_for(10ms);
            p.set_exception(std::make_exception_ptr(std::runtime_error("an exception")));
        });

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        th.join();
    }

    const std::exception_ptr result = f.get_exception();

    ASSERT_FALSE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
    ASSERT_TRUE(nullptr != result);
}


TEST(wstd_future, void_type_future_notifier)
{
    using namespace std::chrono_literals;

    {
        wago::promise<void> p;
        wago::future<void> f = p.get_future();
        int result = 0;

        f.set_notifier([&result]() { result = 3; });

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        p.set_value();

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(3 == result);
    }
    {
        wago::promise<void> p;
        wago::future<void> f = p.get_future();
        int result = 0;

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        p.set_value();
        f.set_notifier([&result]() { result = 3; });

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(3 == result);
    }
    {
        wago::promise<void> p;
        wago::future<void> f = p.get_future();
        std::mutex guard;
        std::condition_variable cv_guard;
        int result = 0;

        f.set_notifier([&result, &guard, &cv_guard]()
            {
                std::unique_lock<std::mutex> lock(guard);
                result = 3;
                cv_guard.notify_all();
            });

        std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(); });

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::unique_lock<std::mutex> lock(guard);
        const bool success = cv_guard.wait_for(lock, 50ms, [&result] { return 3 == result; });

        th.join();

        ASSERT_TRUE(success);
        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(3 == result);
    }
}


TEST(wstd_future, void_type_future_wait)
{
    using namespace std::chrono_literals;

    wago::promise<void> p;
    wago::future<void> f = p.get_future();

    std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(); });

    ASSERT_TRUE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());

    f.wait();
    th.join();

    ASSERT_TRUE(f.valid());
    ASSERT_TRUE(f.ready());
    ASSERT_TRUE(f.has_value());
    ASSERT_FALSE(f.has_exception());

    f.get();

    ASSERT_FALSE(f.valid());
    ASSERT_FALSE(f.ready());
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
}


TEST(wstd_future, void_type_future_wait_for)
{
    using namespace std::chrono_literals;

    {
        wago::promise<void> p;
        wago::future<void> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(); });
        std::future_status fs = f.wait_for(30ms);

        ASSERT_TRUE(std::future_status::ready == fs);
        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_TRUE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        f.get();
        th.join();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
    {
        wago::promise<void> p;
        wago::future<void> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::thread th([&p] { std::this_thread::sleep_for(30ms); p.set_value(); });
        std::future_status fs = f.wait_for(10ms);

        ASSERT_TRUE(std::future_status::timeout == fs);
        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        f.get();
        th.join();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
}


TEST(wstd_future, void_type_future_wait_until)
{
    using namespace std::chrono_literals;

    {
        wago::promise<void> p;
        wago::future<void> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::thread th([&p] { std::this_thread::sleep_for(10ms); p.set_value(); });
        std::future_status fs = f.wait_until(std::chrono::system_clock::now() + 30ms);

        ASSERT_TRUE(std::future_status::ready == fs);
        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_TRUE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        f.get();
        th.join();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
    {
        wago::promise<void> p;
        wago::future<void> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        std::thread th([&p] { std::this_thread::sleep_for(30ms); p.set_value(); });
        std::future_status fs = f.wait_until(std::chrono::system_clock::now() + 10ms);

        ASSERT_TRUE(std::future_status::timeout == fs);
        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        f.get();
        th.join();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
}


TEST(wstd_future, void_type_wait_for_any)
{
    using namespace std::chrono_literals;

    constexpr std::size_t size = 100;
    constexpr std::size_t active = 33;

    std::array<wago::promise<void>, size> promises;
    std::array<wago::future<void>, size> futures;

    for (std::size_t i = 0; i < size; ++i)
        futures[i] = promises[i].get_future();

    std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(); });

    auto first = wago::wait_for_any(std::begin(futures), std::end(futures));

    th.join();

    ASSERT_TRUE(first != std::begin(futures));
    ASSERT_TRUE(first != std::end(futures));
}


TEST(wstd_future, void_type_wait_for_any_vector)
{
    using namespace std::chrono_literals;

    constexpr std::size_t size = 100;
    constexpr std::size_t active = 33;

    std::array<wago::promise<void>, size> promises;
    std::vector<wago::future<void>> futures;

    for (wago::promise<void>& p : promises)
        futures.push_back(p.get_future());

    ASSERT_TRUE(size == futures.size());

    std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(); });

    auto first = wago::wait_for_any(std::begin(futures), std::end(futures));

    th.join();

    ASSERT_TRUE(first != std::begin(futures));
    ASSERT_TRUE(first != std::end(futures));
}


TEST(wstd_future, void_type_wait_for_any_list)
{
    using namespace std::chrono_literals;

    constexpr std::size_t size = 100;
    constexpr std::size_t active = 33;

    std::array<wago::promise<void>, size> promises;
    std::list<wago::future<void>> futures;

    for (wago::promise<void>& p : promises)
        futures.push_back(p.get_future());

    ASSERT_TRUE(size == futures.size());

    std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(); });

    auto first = wago::wait_for_any(std::begin(futures), std::end(futures));

    th.join();

    ASSERT_TRUE(first != std::begin(futures));
    ASSERT_TRUE(first != std::end(futures));
}


TEST(wstd_future, void_type_wait_for_any_for)
{
    using namespace std::chrono_literals;

    {
        constexpr std::size_t size = 100;
        constexpr std::size_t active = 33;

        std::array<wago::promise<void>, size> promises;
        std::array<wago::future<void>, size> futures;

        for (std::size_t i = 0; i < size; ++i)
            futures[i] = promises[i].get_future();

        std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(); });

        auto first = wago::wait_for_any_for(std::begin(futures), std::end(futures), 50ms);

        th.join();

        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first != std::end(futures));
    }
    {
        constexpr std::size_t size = 100;
        constexpr std::size_t active = 33;

        std::array<wago::promise<void>, size> promises;
        std::array<wago::future<void>, size> futures;

        for (std::size_t i = 0; i < size; ++i)
            futures[i] = promises[i].get_future();

        std::thread th([&promises] { std::this_thread::sleep_for(20ms); promises[active].set_value(); });

        auto first = wago::wait_for_any_for(std::begin(futures), std::end(futures), 10ms);


        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first == std::end(futures));

        first = wago::wait_for_any(std::begin(futures), std::end(futures));
        th.join();

        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first != std::end(futures));
    }
}


TEST(wstd_future, void_type_wait_for_any_until)
{
    using namespace std::chrono_literals;

    {
        constexpr std::size_t size = 100;
        constexpr std::size_t active = 33;

        std::array<wago::promise<void>, size> promises;
        std::array<wago::future<void>, size> futures;

        for (std::size_t i = 0; i < size; ++i)
            futures[i] = promises[i].get_future();

        std::thread th([&promises] { std::this_thread::sleep_for(10ms); promises[active].set_value(); });

        auto first = wago::wait_for_any_until(std::begin(futures), std::end(futures),
                                              std::chrono::system_clock::now() + 50ms);

        th.join();

        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first != std::end(futures));
    }
    {
        constexpr std::size_t size = 100;
        constexpr std::size_t active = 33;

        std::array<wago::promise<void>, size> promises;
        std::array<wago::future<void>, size> futures;

        for (std::size_t i = 0; i < size; ++i)
            futures[i] = promises[i].get_future();

        std::thread th([&promises] { std::this_thread::sleep_for(20ms); promises[active].set_value(); });

        auto first = wago::wait_for_any_until(std::begin(futures), std::end(futures),
                                              std::chrono::system_clock::now() + 10ms);


        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first == std::end(futures));

        first = wago::wait_for_any(std::begin(futures), std::end(futures));
        th.join();

        ASSERT_TRUE(first != std::begin(futures));
        ASSERT_TRUE(first != std::end(futures));
    }
}


TEST(wstd_future, void_type_resolved_future_value)
{
    using namespace std::chrono_literals;

    {
        wago::future<void> f = wago::resolved_future();

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_TRUE(f.has_value());
        ASSERT_FALSE(f.has_exception());

        f.get();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
    }
    {
        wago::resolved_future().get();
    }
}


TEST(wstd_future, void_type_resolved_future_exception)
{
    using namespace std::chrono_literals;

    {
        wago::future<void> f = wago::resolved_future<void>(
                    std::make_exception_ptr(std::runtime_error("an exception")));

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_TRUE(f.has_exception());

        const std::exception_ptr result = f.get_exception();

        ASSERT_FALSE(f.valid());
        ASSERT_FALSE(f.ready());
        ASSERT_FALSE(f.has_value());
        ASSERT_FALSE(f.has_exception());
        ASSERT_TRUE(nullptr != result);
    }
    {
        const std::exception_ptr result = wago::resolved_future<void>(
                    std::make_exception_ptr(std::runtime_error("an exception"))).get_exception();

        ASSERT_TRUE(nullptr != result);
    }
}


TEST(wstd_future, void_type_dismissal_notifier_promise_ctor)
{
    int value = 0;
    wago::promise<void> prom = wago::promise<void>::create_with_dismiss_notifier([&value]() { value = 1; });
    wago::future<void> fut(prom.get_future());

    ASSERT_EQ(0, value);

    fut.dismiss();

    ASSERT_EQ(1, value);

    fut.dismiss();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, void_type_dismissal_notifier_future_set_notifier_double_future)
{
    int value = 0;


    wago::promise<void> promB = wago::promise<void>::create_with_dismiss_notifier([&value]() { ++value; });
    wago::future<void> futB(promB.get_future());


    wago::promise<void> promF = wago::promise<void>::create_with_dismiss_notifier([&futB]() { futB.dismiss(); });
    wago::future<void> futF(promF.get_future());


    ASSERT_EQ(0, value);

    futF.dismiss();

    ASSERT_EQ(1, value);

    futF.dismiss();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, void_type_dismissal_notifier_future_set_notifier_double_future_2)
{
    using namespace std::chrono_literals;

    std::mutex prot;
    std::condition_variable guard;
    int value = 0;

    wago::promise<void> promB = wago::promise<void>::create_with_dismiss_notifier([&prot, &guard, &value]() {
            std::unique_lock<std::mutex> lock(prot);
            ++value;
            guard.notify_all();
        });
    wago::future<void> futB(promB.get_future());

    wago::promise<void> promF = wago::promise<void>::create_with_dismiss_notifier([&futB]() { futB.dismiss(); });
    wago::future<void> futF(promF.get_future());

    ASSERT_EQ(0, value);

    std::thread th([&futF] { std::this_thread::sleep_for(20ms); futF.dismiss(); });

    ASSERT_EQ(0, value);

    {
        std::unique_lock<std::mutex> lock(prot);

        guard.wait(lock, [&value] { return 0 < value; });
    }

    th.join();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter)
{
    wago::promise<int> prom;
    wago::future<int> fut(prom.get_future());

    int value = 0;

    prom.set_dismiss_notifier([&value] { value = 1; });

    ASSERT_EQ(0, value);

    fut.dismiss();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_2)
{
    wago::promise<int> prom;
    wago::future<int> fut(prom.get_future());

    int value = 0;

    fut.dismiss();
    prom.set_dismiss_notifier([&value] { value = 1; });

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_void)
{
    wago::promise<void> prom;
    wago::future<void> fut(prom.get_future());

    int value = 0;

    prom.set_dismiss_notifier([&value] { value = 1; });

    ASSERT_EQ(0, value);

    fut.dismiss();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_void_2)
{
    wago::promise<void> prom;
    wago::future<void> fut(prom.get_future());

    int value = 0;

    fut.dismiss();
    prom.set_dismiss_notifier([&value] { value = 1; });

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_thread)
{
    using namespace std::chrono_literals;

    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    std::thread th([&f] { std::this_thread::sleep_for(10ms); f.dismiss(); });

    int value = 0;

    p.set_dismiss_notifier([&value] { value = 1; });

    ASSERT_EQ(0, value);

    th.join();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_thread_2)
{
    using namespace std::chrono_literals;

    wago::promise<int> p;
    int value = 0;

    p.set_dismiss_notifier([&value] { value = 1; });

    wago::future<int> f = p.get_future();

    std::thread th([&f] { std::this_thread::sleep_for(10ms); f.dismiss(); });

    ASSERT_EQ(0, value);

    th.join();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_thread_void)
{
    using namespace std::chrono_literals;

    wago::promise<void> p;
    wago::future<void> f = p.get_future();

    std::thread th([&f] { std::this_thread::sleep_for(10ms); f.dismiss(); });

    int value = 0;

    p.set_dismiss_notifier([&value] { value = 1; });

    ASSERT_EQ(0, value);

    th.join();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_thread_void_2)
{
    using namespace std::chrono_literals;

    wago::promise<void> p;
    int value = 0;

    p.set_dismiss_notifier([&value] { value = 1; });

    wago::future<void> f = p.get_future();

    std::thread th([&f] { std::this_thread::sleep_for(10ms); f.dismiss(); });

    ASSERT_EQ(0, value);

    th.join();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_double_dismiss)
{
    wago::promise<int> prom;
    wago::future<int> fut(prom.get_future());

    int value = 0;

    prom.set_dismiss_notifier([&value] { ++value; });

    ASSERT_EQ(0, value);

    fut.dismiss();
    fut.dismiss();
    fut.dismiss();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_double_notifer_set)
{
    wago::promise<int> prom;
    wago::future<int> fut(prom.get_future());

    int value = 0;

    prom.set_dismiss_notifier([&value] { value = 5; });
    prom.set_dismiss_notifier([&value] { value = 6; });
    prom.set_dismiss_notifier([&value] { ++value; });

    ASSERT_EQ(0, value);

    fut.dismiss();
    fut.dismiss();
    fut.dismiss();

    ASSERT_EQ(1, value);

    prom.set_dismiss_notifier([&value] { value = 2; });

    ASSERT_EQ(2, value);

    prom.set_dismiss_notifier([&value] { ++value; });

    ASSERT_EQ(3, value);

    fut.dismiss();
    fut.dismiss();

    ASSERT_EQ(3, value);
}


TEST(wstd_future, dismissal_notifier_setter_double_dismiss_void)
{
    wago::promise<void> prom;
    wago::future<void> fut(prom.get_future());

    int value = 0;

    prom.set_dismiss_notifier([&value] { ++value; });

    ASSERT_EQ(0, value);

    fut.dismiss();
    fut.dismiss();
    fut.dismiss();

    ASSERT_EQ(1, value);
}


TEST(wstd_future, dismissal_notifier_setter_double_notifer_set_void)
{
    wago::promise<void> prom;
    wago::future<void> fut(prom.get_future());

    int value = 0;

    prom.set_dismiss_notifier([&value] { value = 5; });
    prom.set_dismiss_notifier([&value] { value = 6; });
    prom.set_dismiss_notifier([&value] { ++value; });

    ASSERT_EQ(0, value);

    fut.dismiss();
    fut.dismiss();
    fut.dismiss();

    ASSERT_EQ(1, value);

    prom.set_dismiss_notifier([&value] { value = 2; });

    ASSERT_EQ(2, value);

    prom.set_dismiss_notifier([&value] { ++value; });

    ASSERT_EQ(3, value);

    fut.dismiss();
    fut.dismiss();

    ASSERT_EQ(3, value);
}


TEST(wstd_future, dismiss_remove_before_dismiss)
{
    using namespace std::chrono_literals;

    std::atomic_bool kill_switch(true);
    std::thread th([&kill_switch] {
            std::this_thread::sleep_for(10ms);
            if (kill_switch)
            {
                std::thread kill_me([] { std::this_thread::sleep_for(10ms); exit(-1); });
                FAIL() << "Deletion of dismissed promise resulted in a deadlock. The test will be terminated.";
            }
        });

    std::unique_ptr<wago::promise<int>> prom = std::make_unique<wago::promise<int>>();
    wago::future<int> fut(prom->get_future());

    prom->set_dismiss_notifier([&prom] { prom.reset(); });

    fut.dismiss();

    kill_switch = false;
    th.join();
}


TEST(wstd_future, dismiss_remove_after_dismiss)
{
    using namespace std::chrono_literals;

    std::atomic_bool kill_switch(true);
    std::thread th([&kill_switch] {
            std::this_thread::sleep_for(10ms);
            if (kill_switch)
            {
                std::thread kill_me([] { std::this_thread::sleep_for(10ms); exit(-1); });
                FAIL() << "Deletion of dismissed promise resulted in a deadlock. The test will be terminated.";
            }
        });

    std::unique_ptr<wago::promise<int>> prom = std::make_unique<wago::promise<int>>();
    wago::future<int> fut(prom->get_future());

    fut.dismiss();

    prom->set_dismiss_notifier([&prom] { prom.reset(); });

    kill_switch = false;
    th.join();
}


TEST(wstd_future, dismiss_remove_before_dismiss_void)
{
    using namespace std::chrono_literals;

    std::atomic_bool kill_switch(true);
    std::thread th([&kill_switch] {
            std::this_thread::sleep_for(10ms);
            if (kill_switch)
            {
                std::thread kill_me([] { std::this_thread::sleep_for(10ms); exit(-1); });
                FAIL() << "Deletion of dismissed promise resulted in a deadlock. The test will be terminated.";
            }
        });

    std::unique_ptr<wago::promise<void>> prom = std::make_unique<wago::promise<void>>();
    wago::future<void> fut(prom->get_future());

    prom->set_dismiss_notifier([&prom] { prom.reset(); });

    fut.dismiss();

    kill_switch = false;
    th.join();
}


namespace wago {
    class future_test {
    public:
        template <typename T>
        static inline std::weak_ptr<impl::future_shared_state<T>> get_shared_state(future<T>& f) {
            return f.state;
        }
    };
}


TEST(wstd_future, dismiss_remove_after_dismiss_void)
{
    using namespace std::chrono_literals;

    std::atomic_bool kill_switch(true);
    std::thread th([&kill_switch] {
            std::this_thread::sleep_for(10ms);
            if (kill_switch)
            {
                std::thread kill_me([] { std::this_thread::sleep_for(10ms); exit(-1); });
                FAIL() << "Deletion of dismissed promise resulted in a deadlock. The test will be terminated.";
            }
        });

    std::unique_ptr<wago::promise<void>> prom = std::make_unique<wago::promise<void>>();

    std::weak_ptr<wago::impl::future_shared_state<void>> shared_state;
    {
        wago::future<void> fut(prom->get_future());
        shared_state = wago::future_test::get_shared_state(fut);
        ASSERT_FALSE(shared_state.expired());

        fut.dismiss();

        prom->set_dismiss_notifier([&prom] { prom.reset(); });
    }
    ASSERT_TRUE(shared_state.expired());

    kill_switch = false;
    th.join();
}


TEST(wstd_future, drop_notifier_when_future_is_gone)
{
    auto shared_int = std::make_shared<int>(42);
    {
        wago::promise<void> promise;
        {
            wago::future<void> future = promise.get_future();
            future.set_exception_notifier([shared_int](std::exception_ptr) {
                // Nothing to handle
                *shared_int = 1;
            });
            ASSERT_EQ(2, shared_int.use_count());

            future.set_notifier([shared_int]() {
                // Nothing to handle
                *shared_int = 2;
            });
            ASSERT_EQ(3, shared_int.use_count());
        }
        ASSERT_EQ(3, shared_int.use_count());
        ASSERT_EQ(42, *shared_int);
    }
    ASSERT_EQ(1, shared_int.use_count());
}


TEST(wstd_future, solve_mapped_future)
{
    std::unique_ptr<wago::promise<bool>> prom = std::make_unique<wago::promise<bool>>();
    wago::future<bool> fut(prom->get_future());
    auto shared_state = wago::future_test::get_shared_state(fut);
    ASSERT_FALSE(shared_state.expired());

    {
        wago::future<std::string> mapped_fut = wago::map_future<bool, std::string>(std::move(fut), [](bool val) {
            return val ? "true" : "false";
        });

        prom->set_value(true);
        prom.reset();

        ASSERT_TRUE(mapped_fut.valid());
        ASSERT_TRUE(mapped_fut.ready());
        ASSERT_TRUE(mapped_fut.has_value());
        ASSERT_TRUE(mapped_fut.get() == "true");
    }
    ASSERT_TRUE(shared_state.expired());
}


TEST(wstd_future, solve_mapped_future_by_exception)
{
    std::unique_ptr<wago::promise<bool>> prom = std::make_unique<wago::promise<bool>>();
    wago::future<bool> fut(prom->get_future());
    auto shared_state = wago::future_test::get_shared_state(fut);
    ASSERT_FALSE(shared_state.expired());

    {
        wago::future<std::string> mapped_fut = wago::map_future<bool, std::string>(std::move(fut), [](bool val) {
            return val ? "true" : "false";
        });

        prom->set_exception(std::make_exception_ptr(std::runtime_error("Test exception")));
        prom.reset();

        ASSERT_TRUE(mapped_fut.valid());
        ASSERT_TRUE(mapped_fut.ready());
        ASSERT_TRUE(mapped_fut.has_exception());
        ASSERT_THROW(mapped_fut.get(), std::runtime_error);
    }
    ASSERT_TRUE(shared_state.expired());
}


TEST(wstd_future, dismiss_mapped_future)
{
    using namespace std::chrono_literals;

    std::atomic_bool kill_switch(true);
    std::thread th([&kill_switch] {
            std::this_thread::sleep_for(10ms);
            if (kill_switch)
            {
                std::thread kill_me([] { std::this_thread::sleep_for(10ms); exit(-1); });
                FAIL() << "Deletion of dismissed promise resulted in a deadlock. The test will be terminated.";
            }
        });

    std::unique_ptr<wago::promise<bool>> prom = std::make_unique<wago::promise<bool>>();
    wago::future<bool> fut(prom->get_future());
    std::weak_ptr<wago::impl::future_shared_state<bool>> shared_state = wago::future_test::get_shared_state(fut);
    std::weak_ptr<wago::impl::future_shared_state<std::string>> shared_state_mapped;
    ASSERT_FALSE(shared_state.expired());
    {
        wago::future<std::string> mapped_fut = wago::map_future<bool, std::string>(std::move(fut), [](bool val) {
            return val ? "true" : "false";
        });
        shared_state_mapped = wago::future_test::get_shared_state(mapped_fut);
        ASSERT_FALSE(shared_state.expired());
        ASSERT_FALSE(shared_state_mapped.expired());
        ASSERT_EQ(2, shared_state_mapped.use_count());

        mapped_fut.dismiss(); // This should release notifiers holding inner promise
        ASSERT_EQ(1, shared_state_mapped.use_count());

        prom->set_dismiss_notifier([&prom] { prom.reset(); });
    }
    kill_switch = false;
    th.join();

    ASSERT_EQ(nullptr, prom.get());
    ASSERT_TRUE(shared_state.expired());
    ASSERT_TRUE(shared_state_mapped.expired());
}


TEST(wstd_future, resolved_mapped_future)
{
    wago::future<bool> fut = wago::resolved_future<bool>(true);
    auto shared_state = wago::future_test::get_shared_state(fut);
    ASSERT_FALSE(shared_state.expired());

    {
        wago::future<std::string> mapped_fut = wago::map_future<bool, std::string>(std::move(fut), [](bool val) {
            return val ? "true" : "false";
        });

        ASSERT_TRUE(mapped_fut.valid());
        ASSERT_TRUE(mapped_fut.ready());
        ASSERT_TRUE(mapped_fut.has_value());
        ASSERT_TRUE(mapped_fut.get() == "true");
    }
    ASSERT_TRUE(shared_state.expired());
}


TEST(wstd_future, resolved_mapped_future_by_exception)
{
    std::unique_ptr<wago::promise<bool>> prom = std::make_unique<wago::promise<bool>>();
    wago::future<bool> fut(prom->get_future());
    prom->set_exception(std::make_exception_ptr(std::runtime_error("Test exception")));
    prom.reset();
    auto shared_state = wago::future_test::get_shared_state(fut);
    ASSERT_FALSE(shared_state.expired());

    {
        wago::future<std::string> mapped_fut = wago::map_future<bool, std::string>(std::move(fut), [](bool val) {
            return val ? "true" : "false";
        });

        ASSERT_TRUE(mapped_fut.valid());
        ASSERT_TRUE(mapped_fut.ready());
        ASSERT_TRUE(mapped_fut.has_exception());
        ASSERT_THROW(mapped_fut.get(), std::runtime_error);
    }
    ASSERT_TRUE(shared_state.expired());
}


TEST(wstd_future, map_future_basic_transform)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    auto mapped_f = wago::map_future<int, std::string>(std::move(f), [](int&& value) {
        return std::to_string(value * 2);
    });

    ASSERT_TRUE(mapped_f.valid()) << "Mapped future should be valid";
    ASSERT_FALSE(mapped_f.ready()) << "Mapped future should not be ready initially";

    p.set_value(42);

    ASSERT_TRUE(mapped_f.ready()) << "Mapped future should be ready after source is set";
    ASSERT_TRUE(mapped_f.has_value()) << "Mapped future should have value";

    std::string result = mapped_f.get();
    ASSERT_EQ("84", result) << "Mapped value should be correctly transformed";
}


TEST(wstd_future, map_future_exception_propagation)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    auto mapped_f = wago::map_future<int, std::string>(std::move(f), [](int&& value) {
        return std::to_string(value);
    });

    std::exception_ptr test_exception = std::make_exception_ptr(std::runtime_error("test error"));
    p.set_exception(test_exception);

    ASSERT_TRUE(mapped_f.ready()) << "Mapped future should be ready after exception";
    ASSERT_TRUE(mapped_f.has_exception()) << "Mapped future should have exception";

    try {
        mapped_f.get();
        FAIL() << "Should have thrown exception";
    } catch (const std::runtime_error& e) {
        ASSERT_STREQ("test error", e.what()) << "Exception should be propagated correctly";
    }
}


TEST(wstd_future, map_future_transform_exception)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    auto mapped_f = wago::map_future<int, std::string>(std::move(f), [](int&& value) -> std::string {
        if (value < 0) {
            throw std::invalid_argument("negative value");
        }
        return std::to_string(value);
    });

    p.set_value(-5);

    ASSERT_TRUE(mapped_f.ready()) << "Mapped future should be ready";
    ASSERT_TRUE(mapped_f.has_exception()) << "Mapped future should have exception from transformer";

    try {
        mapped_f.get();
        FAIL() << "Should have thrown exception from transformer";
    } catch (const std::invalid_argument& e) {
        ASSERT_STREQ("negative value", e.what()) << "Transformer exception should be caught";
    }
}


TEST(wstd_future, map_future_dismissal_propagation)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    auto mapped_f = wago::map_future<int, std::string>(std::move(f), [](int&& value) {
        return std::to_string(value);
    });

    ASSERT_TRUE(p.execute()) << "Original promise should be executing initially";

    mapped_f.dismiss();

    ASSERT_FALSE(p.execute()) << "Original promise should be dismissed when mapped future is dismissed";
}


TEST(wstd_future, map_future_to_void)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    bool transformation_called = false;
    auto mapped_f = wago::map_future<int, void>(std::move(f), [&transformation_called](int&& value) {
        transformation_called = true;
        EXPECT_EQ(123, value) << "Value should be passed to transformer";
    });

    p.set_value(123);

    ASSERT_TRUE(mapped_f.ready()) << "Mapped void future should be ready";
    ASSERT_TRUE(mapped_f.has_value()) << "Mapped void future should have value";
    ASSERT_TRUE(transformation_called) << "Transformation should have been called";

    mapped_f.get(); // Should not throw
}


TEST(wstd_future, map_future_notifier_integration)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    std::string notified_value;
    auto mapped_f = wago::map_future<int, std::string>(std::move(f), [](int&& value) {
        return "result_" + std::to_string(value);
    });

    mapped_f.set_notifier([&notified_value](std::string&& value) {
        notified_value = std::move(value);
    });

    p.set_value(77);

    ASSERT_EQ("result_77", notified_value) << "Notifier should receive transformed value";
    ASSERT_TRUE(mapped_f.ready()) << "Future should be ready";
    ASSERT_FALSE(mapped_f.has_value()) << "Future should not have value after notifier consumed it";
}


TEST(wstd_future, create_with_dismiss_notifier_basic)
{
    bool dismiss_called = false;
    auto p = wago::promise<int>::create_with_dismiss_notifier([&dismiss_called]() {
        dismiss_called = true;
    });

    wago::future<int> f = p.get_future();

    ASSERT_TRUE(f.valid()) << "Future from create_with_dismiss_notifier should be valid";
    ASSERT_TRUE(p.execute()) << "Promise should be executing initially";
    ASSERT_FALSE(dismiss_called) << "Dismiss notifier should not be called initially";

    f.dismiss();

    ASSERT_TRUE(dismiss_called) << "Dismiss notifier should be called when future is dismissed";
    ASSERT_FALSE(p.execute()) << "Promise should not be executing after dismissal";
}


TEST(wstd_future, create_with_dismiss_notifier_void)
{
    int dismiss_count = 0;
    auto p = wago::promise<void>::create_with_dismiss_notifier([&dismiss_count]() {
        dismiss_count++;
    });

    wago::future<void> f = p.get_future();

    ASSERT_TRUE(f.valid()) << "Void future from create_with_dismiss_notifier should be valid";
    ASSERT_TRUE(p.execute()) << "Void promise should be executing initially";
    ASSERT_EQ(0, dismiss_count) << "Dismiss notifier should not be called initially";

    f.dismiss();

    ASSERT_EQ(1, dismiss_count) << "Dismiss notifier should be called once";

    // Additional dismiss should not call notifier again
    f.dismiss();
    ASSERT_EQ(1, dismiss_count) << "Dismiss notifier should only be called once";
}


TEST(wstd_future, create_with_dismiss_notifier_with_value)
{
    bool dismiss_called = false;
    auto p = wago::promise<std::string>::create_with_dismiss_notifier([&dismiss_called]() {
        dismiss_called = true;
    });

    wago::future<std::string> f = p.get_future();

    // Set value before dismissal
    p.set_value("test_value");

    ASSERT_TRUE(f.ready()) << "Future should be ready after value is set";
    ASSERT_FALSE(dismiss_called) << "Dismiss notifier should not be called when value is set";

    std::string result = f.get();
    ASSERT_EQ("test_value", result) << "Value should be retrieved correctly";
    ASSERT_FALSE(dismiss_called) << "Dismiss notifier should not be called after get";
}


TEST(wstd_future, edge_case_multiple_set_value)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    p.set_value(42);

    // Second set_value should throw
    try {
        p.set_value(99);
        FAIL() << "Second set_value should throw future_error";
    } catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::promise_already_satisfied, fe.code())
            << "Should throw promise_already_satisfied error";
    }

    ASSERT_EQ(42, f.get()) << "Original value should be preserved";
}


TEST(wstd_future, edge_case_set_value_after_exception)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    p.set_exception(std::make_exception_ptr(std::runtime_error("test error")));

    // set_value after exception should throw
    try {
        p.set_value(42);
        FAIL() << "set_value after exception should throw future_error";
    } catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::promise_already_satisfied, fe.code())
            << "Should throw promise_already_satisfied error";
    }
}


TEST(wstd_future, edge_case_set_exception_after_value)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    p.set_value(42);

    // set_exception after value should throw
    try {
        p.set_exception(std::make_exception_ptr(std::runtime_error("test error")));
        FAIL() << "set_exception after value should throw future_error";
    } catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::promise_already_satisfied, fe.code())
            << "Should throw promise_already_satisfied error";
    }
}


TEST(wstd_future, edge_case_double_get_future)
{
    wago::promise<int> p;
    wago::future<int> f1 = p.get_future();

    // Second get_future should throw
    try {
        wago::future<int> f2 = p.get_future();
        FAIL() << "Second get_future should throw future_error";
    } catch (const std::future_error& fe) {
        ASSERT_EQ(std::future_errc::future_already_retrieved, fe.code())
            << "Should throw future_already_retrieved error";
    }
}


TEST(wstd_future, edge_case_multiple_dismiss_calls)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    int dismiss_count = 0;
    p.set_dismiss_notifier([&dismiss_count]() {
        dismiss_count++;
    });

    ASSERT_TRUE(p.execute()) << "Promise should be executing initially";

    f.dismiss();
    ASSERT_EQ(1, dismiss_count) << "First dismiss should call notifier";
    ASSERT_FALSE(p.execute()) << "Promise should not be executing after dismiss";

    f.dismiss();
    ASSERT_EQ(1, dismiss_count) << "Second dismiss should not call notifier again";
    ASSERT_FALSE(p.execute()) << "Promise should still not be executing";
}


TEST(wstd_future, edge_case_dismiss_after_completion)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    bool dismiss_called = false;
    p.set_dismiss_notifier([&dismiss_called]() {
        dismiss_called = true;
    });

    p.set_value(42);
    ASSERT_FALSE(dismiss_called) << "Dismiss notifier should not be called when value is set";

    f.dismiss();
    ASSERT_FALSE(dismiss_called) << "Dismiss notifier should not be called after completion";

    ASSERT_EQ(42, f.get()) << "Value should still be retrievable";
}


TEST(wstd_future, map_future_int_to_void_transform)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    bool transform_called = false;
    int received_value = 0;
    auto mapped_f = wago::map_future<int, void>(std::move(f), [&transform_called, &received_value](int&& value) {
        transform_called = true;
        received_value = value;
    });

    ASSERT_TRUE(mapped_f.valid()) << "Mapped int->void future should be valid";
    ASSERT_FALSE(mapped_f.ready()) << "Mapped future should not be ready initially";

    p.set_value(123);

    ASSERT_TRUE(mapped_f.ready()) << "Mapped future should be ready";
    ASSERT_TRUE(mapped_f.has_value()) << "Mapped void future should have value";
    ASSERT_TRUE(transform_called) << "Transform function should have been called";
    ASSERT_EQ(123, received_value) << "Value should be passed to transformer";

    mapped_f.get(); // Should not throw
}


TEST(wstd_future, map_future_complex_type_transformations)
{
    struct ComplexType {
        int value;
        std::string name;
        std::vector<int> data;

        bool operator==(const ComplexType& other) const {
            return value == other.value && name == other.name && data == other.data;
        }
    };

    wago::promise<ComplexType> p;
    wago::future<ComplexType> f = p.get_future();

    auto mapped_f = wago::map_future<ComplexType, std::string>(std::move(f),
        [](ComplexType&& ct) {
            return ct.name + "_" + std::to_string(ct.value) + "_size:" + std::to_string(ct.data.size());
        });

    ComplexType input{42, "test", {1, 2, 3, 4, 5}};
    p.set_value(std::move(input));

    ASSERT_TRUE(mapped_f.ready()) << "Mapped future should be ready";
    ASSERT_TRUE(mapped_f.has_value()) << "Mapped future should have value";

    std::string result = mapped_f.get();
    ASSERT_EQ("test_42_size:5", result) << "Complex type should be correctly transformed";
}


TEST(wstd_future, map_future_chain_transformations)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    // Chain: int -> string -> int -> string
    auto f1 = wago::map_future<int, std::string>(std::move(f), [](int&& i) {
        return "value_" + std::to_string(i);
    });

    auto f2 = wago::map_future<std::string, int>(std::move(f1), [](std::string&& s) {
        // Extract number from "value_X" format
        return std::stoi(s.substr(6));
    });

    auto f3 = wago::map_future<int, std::string>(std::move(f2), [](int&& i) {
        return "final_" + std::to_string(i * 2);
    });

    p.set_value(21);

    ASSERT_TRUE(f3.ready()) << "Final mapped future should be ready";
    ASSERT_TRUE(f3.has_value()) << "Final mapped future should have value";

    std::string result = f3.get();
    ASSERT_EQ("final_42", result) << "Chained transformations should work correctly";
}


TEST(wstd_future, map_future_dismissal_chain_propagation)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    auto f1 = wago::map_future<int, std::string>(std::move(f), [](int&& i) {
        return std::to_string(i);
    });

    auto f2 = wago::map_future<std::string, double>(std::move(f1), [](std::string&& s) {
        return std::stod(s) / 2.0;
    });

    ASSERT_TRUE(p.execute()) << "Original promise should be executing";

    f2.dismiss();

    ASSERT_FALSE(p.execute()) << "Original promise should be dismissed when chain is dismissed";
}


TEST(wstd_future, boundary_empty_notifier_calls)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    // Test setting empty notifiers
    f.set_notifier(nullptr);
    f.set_exception_notifier(nullptr);

    p.set_value(42);

    ASSERT_TRUE(f.ready()) << "Future should be ready even with null notifiers";
    ASSERT_TRUE(f.has_value()) << "Future should have value";
    ASSERT_EQ(42, f.get()) << "Value should be retrievable";
}


TEST(wstd_future, boundary_notifier_replacement)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    int first_notifier_calls = 0;
    int second_notifier_calls = 0;

    f.set_notifier([&first_notifier_calls](int&& value) {
        first_notifier_calls++;
    });

    // Replace with second notifier
    f.set_notifier([&second_notifier_calls](int&& value) {
        second_notifier_calls++;
    });

    p.set_value(42);

    ASSERT_EQ(0, first_notifier_calls) << "First notifier should not be called";
    ASSERT_EQ(1, second_notifier_calls) << "Second notifier should be called once";
}


TEST(wstd_future, boundary_exception_notifier_replacement)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    int first_ex_notifier_calls = 0;
    int second_ex_notifier_calls = 0;

    f.set_exception_notifier([&first_ex_notifier_calls](std::exception_ptr) {
        first_ex_notifier_calls++;
    });

    // Replace with second exception notifier
    f.set_exception_notifier([&second_ex_notifier_calls](std::exception_ptr) {
        second_ex_notifier_calls++;
    });

    p.set_exception(std::make_exception_ptr(std::runtime_error("test")));

    ASSERT_EQ(0, first_ex_notifier_calls) << "First exception notifier should not be called";
    ASSERT_EQ(1, second_ex_notifier_calls) << "Second exception notifier should be called once";
}


TEST(wstd_future, boundary_large_data_transfer)
{
    struct LargeData {
        std::vector<int> data;
        std::string description;

        LargeData() : data(10000, 42), description("Large data structure with many elements") {}

        bool operator==(const LargeData& other) const {
            return data == other.data && description == other.description;
        }
    };

    wago::promise<LargeData> p;
    wago::future<LargeData> f = p.get_future();

    LargeData original_data;
    LargeData received_data;

    f.set_notifier([&received_data](LargeData&& data) {
        received_data = std::move(data);
    });

    p.set_value(std::move(original_data));

    ASSERT_EQ(10000, received_data.data.size()) << "Large data should be transferred correctly";
    ASSERT_EQ("Large data structure with many elements", received_data.description)
        << "String data should be transferred correctly";
    ASSERT_EQ(42, received_data.data[0]) << "Data content should be correct";
    ASSERT_EQ(42, received_data.data[9999]) << "Data content should be correct throughout";
}


TEST(wstd_future, boundary_rapid_promise_destruction)
{
    using namespace std::chrono_literals;

    constexpr int num_iterations = 1000;
    int completed_futures = 0;

    for (int i = 0; i < num_iterations; ++i) {
        std::unique_ptr<wago::promise<int>> p = std::make_unique<wago::promise<int>>();
        wago::future<int> f = p->get_future();

        if (i % 2 == 0) {
            // Set value before destroying promise
            int value = i;
            p->set_value(std::move(value));
            p.reset();

            if (f.ready() && f.has_value()) {
                ASSERT_EQ(i, f.get()) << "Value should be preserved after promise destruction";
                completed_futures++;
            }
        } else {
            // Destroy promise without setting value
            p.reset();

            // Future should eventually get broken_promise exception
            try {
                f.get();
                FAIL() << "Should have received broken_promise exception";
            } catch (const std::future_error& fe) {
                ASSERT_EQ(std::future_errc::broken_promise, fe.code())
                    << "Should receive broken_promise error";
                completed_futures++;
            }
        }
    }

    ASSERT_EQ(num_iterations, completed_futures) << "All futures should be completed";
}


TEST(wstd_future, boundary_timeout_precision)
{
    using namespace std::chrono_literals;

    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    auto start_time = std::chrono::steady_clock::now();

    std::future_status status = f.wait_for(100ms);

    auto end_time = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    ASSERT_EQ(std::future_status::timeout, status) << "Should timeout as expected";
    ASSERT_GE(elapsed.count(), 90) << "Should wait at least close to requested time";
    ASSERT_LE(elapsed.count(), 150) << "Should not wait too much longer than requested";
}


TEST(wstd_future, boundary_move_semantics_verification)
{
    struct MoveTracker {
        int value;
        mutable int copy_count = 0;
        mutable int move_count = 0;

        MoveTracker(int v = 0) : value(v) {}

        MoveTracker(const MoveTracker& other) : value(other.value) {
            copy_count = other.copy_count + 1;
            move_count = other.move_count;
        }

        MoveTracker(MoveTracker&& other) noexcept : value(other.value) {
            copy_count = other.copy_count;
            move_count = other.move_count + 1;
        }

        MoveTracker& operator=(const MoveTracker& other) {
            if (this != &other) {
                value = other.value;
                copy_count = other.copy_count + 1;
                move_count = other.move_count;
            }
            return *this;
        }

        MoveTracker& operator=(MoveTracker&& other) noexcept {
            if (this != &other) {
                value = other.value;
                copy_count = other.copy_count;
                move_count = other.move_count + 1;
            }
            return *this;
        }
    };

    wago::promise<MoveTracker> p;
    wago::future<MoveTracker> f = p.get_future();

    MoveTracker received_obj{0};
    f.set_notifier([&received_obj](MoveTracker&& obj) {
        received_obj = std::move(obj);
    });

    MoveTracker original_obj{42};
    p.set_value(std::move(original_obj));

    ASSERT_EQ(42, received_obj.value) << "Value should be transferred correctly";
    ASSERT_GT(received_obj.move_count, 0) << "Move semantics should be used";
    ASSERT_EQ(0, received_obj.copy_count) << "No unnecessary copies should occur";
}


TEST(wstd_future, notifier_throws_exception)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    // Set a notifier that throws an exception
    f.set_notifier([](int&&) { throw std::runtime_error("notifier throw"); });

    ASSERT_TRUE(f.valid());
    ASSERT_FALSE(f.ready());

    // When the promise sets a value, the notifier should be called and throw
    // The exception from the notifier propagates to the promise setter
    ASSERT_ANY_THROW(p.set_value(42));

    // The future should still be in a valid state
    ASSERT_TRUE(f.valid());
    ASSERT_TRUE(f.ready());

    // The future should not have the value anymore since notifier consumed it
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
}


TEST(wstd_future, exception_notifier_throws_exception)
{
    wago::promise<int> p;
    wago::future<int> f = p.get_future();

    // Set an exception notifier that throws an exception
    f.set_exception_notifier([](std::exception_ptr) { throw std::logic_error("notifier failed"); });

    ASSERT_TRUE(f.valid());
    ASSERT_FALSE(f.ready());

    // When the promise sets an exception, the exception notifier should be called and throw
    // The exception from the notifier propagates to the promise setter
    auto original_exception = std::make_exception_ptr(std::invalid_argument("original error"));
    ASSERT_ANY_THROW(p.set_exception(original_exception));

    // The future should still be in a valid state
    ASSERT_TRUE(f.valid());
    ASSERT_TRUE(f.ready());

    // The future should not have the exception anymore since notifier consumed it
    ASSERT_FALSE(f.has_value());
    ASSERT_FALSE(f.has_exception());
}


TEST(wstd_future, wait_for_zero_timeout)
{
    using namespace std::chrono_literals;

    // Test with unready future
    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();

        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());

        // wait_for with zero timeout should return timeout immediately
        auto status = f.wait_for(std::chrono::microseconds(0));
        ASSERT_EQ(std::future_status::timeout, status);

        // Future should still be valid and unready
        ASSERT_TRUE(f.valid());
        ASSERT_FALSE(f.ready());
    }

    // Test with ready future
    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();

        // Set value to make future ready
        p.set_value(42);

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());

        // wait_for with zero timeout should return ready immediately for ready future
        auto status = f.wait_for(std::chrono::microseconds(0));
        ASSERT_EQ(std::future_status::ready, status);

        // Future should still be valid and ready
        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.ready());
        ASSERT_TRUE(f.has_value());
    }

    // Test with dismissed future
    {
        wago::promise<int> p;
        wago::future<int> f = p.get_future();

        // Dismiss the future
        f.dismiss();

        ASSERT_TRUE(f.valid());
        ASSERT_TRUE(f.dismissed());

        // wait_for with zero timeout should return ready for dismissed future
        auto status = f.wait_for(std::chrono::microseconds(0));
        ASSERT_EQ(std::future_status::timeout, status);
    }
}


struct async_actor
{
    std::unique_ptr<wago::promise<int>> internal_promise;

    wago::future<int> do_something_async()
    {
        internal_promise = std::make_unique<wago::promise<int>>();
        return internal_promise->get_future();
    }

    void solve_async_action()
    {
        if(internal_promise)
        {
            internal_promise->set_value(42);
        }
    }

    void solve_with_exception(std::exception_ptr ex_ptr)
    {
        if(internal_promise)
        {
            internal_promise->set_exception(ex_ptr);
        }
    }

    bool dismissed() const
    {
        return internal_promise == nullptr || !internal_promise->execute();
    }
};


TEST(wstd_future, setup_next_async_action)
{
    async_actor actor;

    auto my_promise = std::make_shared<wago::promise<int>>();

    auto task_future = actor.do_something_async();
    next_async(my_promise, std::move(task_future), [my_promise](int result) {
        my_promise->set_value(result * 2);
    });

    auto my_future = my_promise->get_future();
    ASSERT_FALSE(my_future.ready());

    actor.solve_async_action();
    ASSERT_TRUE(my_future.ready());
    ASSERT_TRUE(my_future.has_value());
    ASSERT_EQ(84, my_future.get());
}


TEST(wstd_future, setup_next_async_action_with_auto_exception_notifier)
{
    async_actor actor;

    auto my_promise = std::make_shared<wago::promise<int>>();

    auto task_future = actor.do_something_async();
    next_async(my_promise, std::move(task_future), [my_promise](int result) {
        FAIL() << "This should not be called since the task future will be set with an exception.";
    });

    auto my_future = my_promise->get_future();
    ASSERT_FALSE(my_future.ready());

    actor.solve_with_exception(std::make_exception_ptr(std::runtime_error("test error")));
    ASSERT_TRUE(my_future.ready());
    ASSERT_TRUE(my_future.has_exception());
    try
    {
        my_future.get();
        FAIL() << "Should have thrown exception";
    }
    catch(const std::runtime_error& e)
    {
        ASSERT_STREQ("test error", e.what()) << "Exception should be propagated correctly";
    }
}


TEST(wstd_future, setup_next_async_action_with_custom_exception_notifier)
{
    async_actor actor;

    auto my_promise = std::make_shared<wago::promise<int>>();

    auto task_future = actor.do_something_async();
    next_async(my_promise, std::move(task_future),
               [my_promise](int result) {
                   FAIL() << "This should not be called since the task future will be set with an exception.";
               },
               [my_promise](std::exception_ptr ex_ptr) {
                   my_promise->set_value(-1); // Custom exception handling: set a default value instead of propagating the exception
               });

    auto my_future = my_promise->get_future();
    ASSERT_FALSE(my_future.ready());

    actor.solve_with_exception(std::make_exception_ptr(std::runtime_error("test error")));
    ASSERT_TRUE(my_future.ready());
    ASSERT_TRUE(my_future.has_value());
    ASSERT_EQ(-1, my_future.get());
}


TEST(wstd_future, setup_next_async_action_skipped_by_dismissal)
{
    async_actor actor;

    auto my_promise = std::make_shared<wago::promise<int>>();

    auto task_future = actor.do_something_async();
    next_async(my_promise, std::move(task_future), [my_promise](int result) {
        FAIL() << "This should not be called since the task should be skipped by dismissal.";
    });

    auto my_future = my_promise->get_future();
    ASSERT_FALSE(my_future.ready());

    my_future.dismiss(); // Dismiss the future before the task is solved
    ASSERT_FALSE(my_future.ready());
    ASSERT_TRUE(actor.dismissed()) << "The async action should be dismissed, so the actor's promise should not be executing.";
}
