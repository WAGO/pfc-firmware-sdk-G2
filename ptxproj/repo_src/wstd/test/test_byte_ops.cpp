#include <wago/byte_ops.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>


TEST(wstd_byte_ops, load_zero)
{
    const uint8_t storage[] = { 0, 0, 0, 0, 0, 0, 0, 0 };

    ASSERT_EQ(0, wago::load_be<uint8_t>(storage));
    ASSERT_EQ(0, wago::load_be<uint16_t>(storage));
    ASSERT_EQ(0, wago::load_be<uint32_t>(storage));
    ASSERT_EQ(0, wago::load_be<uint64_t>(storage));

    ASSERT_EQ(0, wago::load_be<int8_t>(storage));
    ASSERT_EQ(0, wago::load_be<int16_t>(storage));
    ASSERT_EQ(0, wago::load_be<int32_t>(storage));
    ASSERT_EQ(0, wago::load_be<int64_t>(storage));

    ASSERT_EQ(0, wago::load_be<std::size_t>(storage));


    ASSERT_EQ(0, wago::load_le<uint8_t>(storage));
    ASSERT_EQ(0, wago::load_le<uint16_t>(storage));
    ASSERT_EQ(0, wago::load_le<uint32_t>(storage));
    ASSERT_EQ(0, wago::load_le<uint64_t>(storage));

    ASSERT_EQ(0, wago::load_le<int8_t>(storage));
    ASSERT_EQ(0, wago::load_le<int16_t>(storage));
    ASSERT_EQ(0, wago::load_le<int32_t>(storage));
    ASSERT_EQ(0, wago::load_le<int64_t>(storage));

    ASSERT_EQ(0, wago::load_le<std::size_t>(storage));
}


TEST(wstd_byte_ops, load_one)
{
    {
        ASSERT_EQ(1, wago::load_be<uint8_t>(std::array<uint8_t,8>{ 1, 0, 0, 0, 0, 0, 0, 0 }.data()));
        ASSERT_EQ(1, wago::load_be<uint16_t>(std::array<uint8_t,8>{ 0, 1, 0, 0, 0, 0, 0, 0 }.data()));
        ASSERT_EQ(1, wago::load_be<uint32_t>(std::array<uint8_t,8>{ 0, 0, 0, 1, 0, 0, 0, 0 }.data()));
        ASSERT_EQ(1, wago::load_be<uint64_t>(std::array<uint8_t,8>{ 0, 0, 0, 0, 0, 0, 0, 1 }.data()));

        ASSERT_EQ(1, wago::load_be<int8_t>(std::array<uint8_t,8>{ 1, 0, 0, 0, 0, 0, 0, 0 }.data()));
        ASSERT_EQ(1, wago::load_be<int16_t>(std::array<uint8_t,8>{ 0, 1, 0, 0, 0, 0, 0, 0 }.data()));
        ASSERT_EQ(1, wago::load_be<int32_t>(std::array<uint8_t,8>{ 0, 0, 0, 1, 0, 0, 0, 0 }.data()));
        ASSERT_EQ(1, wago::load_be<int64_t>(std::array<uint8_t,8>{ 0, 0, 0, 0, 0, 0, 0, 1 }.data()));

        ASSERT_TRUE(4 == sizeof(std::size_t) || 8 == sizeof(std::size_t));

        if (8 == sizeof(std::size_t))
            ASSERT_EQ(1, wago::load_be<std::size_t>(std::array<uint8_t,8>{ 0, 0, 0, 0, 0, 0, 0, 1 }.data()));
        else
            ASSERT_EQ(1, wago::load_be<std::size_t>(std::array<uint8_t,8>{ 0, 0, 0, 1, 0, 0, 0, 0 }.data()));
    }

    {
        const uint8_t storage[] = { 1, 0, 0, 0, 0, 0, 0, 0 };

        ASSERT_EQ(1, wago::load_le<uint8_t>(storage));
        ASSERT_EQ(1, wago::load_le<uint16_t>(storage));
        ASSERT_EQ(1, wago::load_le<uint32_t>(storage));
        ASSERT_EQ(1, wago::load_le<uint64_t>(storage));

        ASSERT_EQ(1, wago::load_le<int8_t>(storage));
        ASSERT_EQ(1, wago::load_le<int16_t>(storage));
        ASSERT_EQ(1, wago::load_le<int32_t>(storage));
        ASSERT_EQ(1, wago::load_le<int64_t>(storage));

        ASSERT_EQ(1, wago::load_le<std::size_t>(storage));
    }
}


TEST(wstd_byte_ops, load_full)
{
    {
        ASSERT_EQ(0x0000000000000002ull, wago::load_be<uint8_t>(std::array<uint8_t,8> { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0000000000000203ull, wago::load_be<uint16_t>(std::array<uint8_t,8>{ 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0000000002030405ull, wago::load_be<uint32_t>(std::array<uint8_t,8>{ 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0203040506070809ull, wago::load_be<uint64_t>(std::array<uint8_t,8>{ 2, 3, 4, 5, 6, 7, 8, 9 }.data()));

        ASSERT_EQ(0x0000000000000002ull, wago::load_be<int8_t>(std::array<uint8_t,8>  { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0000000000000203ull, wago::load_be<int16_t>(std::array<uint8_t,8> { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0000000002030405ull, wago::load_be<int32_t>(std::array<uint8_t,8> { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0203040506070809ull, wago::load_be<int64_t>(std::array<uint8_t,8> { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));

        ASSERT_TRUE(4 == sizeof(std::size_t) || 8 == sizeof(std::size_t));

        const std::size_t value = (8 == sizeof(std::size_t)) ? static_cast<std::size_t>(0x0203040506070809ull) :
                                                               static_cast<std::size_t>(0x02030405ull);

        ASSERT_EQ(value, wago::load_be<std::size_t>(std::array<uint8_t,8>{ 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
    }

    {
        ASSERT_EQ(0x0000000000000002ull, wago::load_le<uint8_t>(std::array<uint8_t,8> { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0000000000000302ull, wago::load_le<uint16_t>(std::array<uint8_t,8>{ 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0000000005040302ull, wago::load_le<uint32_t>(std::array<uint8_t,8>{ 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0908070605040302ull, wago::load_le<uint64_t>(std::array<uint8_t,8>{ 2, 3, 4, 5, 6, 7, 8, 9 }.data()));

        ASSERT_EQ(0x0000000000000002ull, wago::load_le<int8_t>(std::array<uint8_t,8>  { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0000000000000302ull, wago::load_le<int16_t>(std::array<uint8_t,8> { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0000000005040302ull, wago::load_le<int32_t>(std::array<uint8_t,8> { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
        ASSERT_EQ(0x0908070605040302ull, wago::load_le<int64_t>(std::array<uint8_t,8> { 2, 3, 4, 5, 6, 7, 8, 9 }.data()));

        const std::size_t value = static_cast<std::size_t>(0x0908070605040302ull);
        ASSERT_EQ(value, wago::load_le<std::size_t>(std::array<uint8_t,8>{ 2, 3, 4, 5, 6, 7, 8, 9 }.data()));
    }
}


namespace {


bool compare(uint8_t const * const bin1, uint8_t const * const bin2, std::size_t length)
{
    return std::equal(bin1, bin1 + length, bin2, bin2 + length);
}


} // namespace


TEST(wstd_byte_ops, store_zero)
{
    {
        const uint8_t reference[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_be(uint8_t(0), storage);
        ASSERT_TRUE(compare(reference, storage, 1));
    }
    {
        const uint8_t reference[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_be(uint64_t(0), storage);
        ASSERT_TRUE(compare(reference, storage, 8));
    }
    {
        const uint8_t reference[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_le(uint8_t(0), storage);
        ASSERT_TRUE(compare(reference, storage, 1));
    }
    {
        const uint8_t reference[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_le(uint64_t(0), storage);
        ASSERT_TRUE(compare(reference, storage, 8));
    }
}


TEST(wstd_byte_ops, store_one)
{
    {
        const uint8_t reference[] = { 1, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_be(uint8_t(1), storage);
        ASSERT_TRUE(compare(reference, storage, 1));
    }
    {
        const uint8_t reference[] = { 0, 0, 0, 0, 0, 0, 0, 1 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_be(uint64_t(1), storage);
        ASSERT_TRUE(compare(reference, storage, 8));
    }
    {
        const uint8_t reference[] = { 1, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_le(uint8_t(1), storage);
        ASSERT_TRUE(compare(reference, storage, 1));
    }
    {
        const uint8_t reference[] = { 1, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_le(uint64_t(1), storage);
        ASSERT_TRUE(compare(reference, storage, 8));
    }
}


TEST(wstd_byte_ops, store_full)
{
    {
        const uint8_t reference[] = { 9, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_be(uint8_t(0x0203040506070809ull), storage);
        ASSERT_TRUE(compare(reference, storage, 1));
    }
    {
        const uint8_t reference[] = { 2, 3, 4, 5, 6, 7, 8, 9 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_be(uint64_t(0x0203040506070809ull), storage);
        ASSERT_TRUE(compare(reference, storage, 8));
    }
    {
        const uint8_t reference[] = { 9, 0, 0, 0, 0, 0, 0, 0 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_le(uint8_t(0x0203040506070809ull), storage);
        ASSERT_TRUE(compare(reference, storage, 1));
    }
    {
        const uint8_t reference[] = { 9, 8, 7, 6, 5, 4, 3, 2 };
        uint8_t storage[] =         { 0, 0, 0, 0, 0, 0, 0, 0 };
        wago::store_le(uint64_t(0x0203040506070809ull), storage);
        ASSERT_TRUE(compare(reference, storage, 8));
    }
}
