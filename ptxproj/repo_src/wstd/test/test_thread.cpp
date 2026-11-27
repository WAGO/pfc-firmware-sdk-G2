#include <wago/thread.hpp>

#include <gtest/gtest.h>

#include <chrono>
#include <iostream>

using namespace std;


using namespace std::chrono_literals;


TEST(wstd_thread, setting_getting_thread_names)
{
    std::thread thread([] { std::this_thread::sleep_for(1s); });

    std::string name = wago::get_thread_name(thread);
    ASSERT_FALSE(name.empty());

    wago::set_thread_name(thread, "test_name");
    name = wago::get_thread_name(thread);
    ASSERT_FALSE(name.empty());
    ASSERT_EQ("test_name", name);

    thread.join();
}
