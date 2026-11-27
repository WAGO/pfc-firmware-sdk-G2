#include <wago/scope_guard.hpp>

#include <gtest/gtest.h>


TEST(wstd_scope_guard, out_of_scope_with_dismiss)
{
    int executed = 0;

    {
        wago::scope_guard g([&executed] () noexcept { ++executed; });

        ASSERT_EQ(0, executed);

        g.dismiss();
    }

    ASSERT_EQ(0, executed);
}


TEST(wstd_scope_guard, out_of_scope_no_dismiss)
{
    int executed = 0;

    {
        wago::scope_guard g([&executed] () noexcept { ++executed; });

        ASSERT_EQ(0, executed);
    }

    ASSERT_EQ(1, executed);
}


TEST(wstd_scope_guard, exception_with_dismiss)
{
    int executed = 0;

    {
        try
        {
            wago::scope_guard g([&executed] () noexcept { ++executed; });

            g.dismiss();

            throw 1;
        }
        catch (...)
        {
        }
    }

    ASSERT_EQ(0, executed);
}


TEST(wstd_scope_guard, exception_no_dismiss)
{
    int executed = 0;

    {
        try
        {
            wago::scope_guard g([&executed] () noexcept { ++executed; });

            throw 1;
        }
        catch (...)
        {
        }
    }

    ASSERT_EQ(1, executed);
}
