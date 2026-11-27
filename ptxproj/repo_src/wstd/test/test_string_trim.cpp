#include <wago/string_trim.hpp>

#include <gtest/gtest.h>


TEST(wstd_string_trim, trim_empty)
{
    std::string empty;

    wago::trim_front(empty);
    ASSERT_TRUE(empty.empty()) << "Failed: wago::trim_front";

    wago::trim_back(empty);
    ASSERT_TRUE(empty.empty()) << "Failed: wago::trim_back";

    wago::trim(empty);
    ASSERT_TRUE(empty.empty()) << "Failed: wago::trim";

    const std::string efront = wago::trimmed_front(empty);
    ASSERT_TRUE(efront.empty()) << "Failed: wago::trimmed_front";

    const std::string eback = wago::trimmed_back(empty);
    ASSERT_TRUE(eback.empty()) << "Failed: wago::trimmed_back";

    const std::string etrim = wago::trimmed(empty);
    ASSERT_TRUE(etrim.empty()) << "Failed: wago::trimmed";
}


TEST(wstd_string_trim, trim_whitespaces_only)
{
    const std::string wh(" \f\n\r\t\v \f\n\r\t\v \f\n\r\t\v \f\n\r\t\v \f\n\r\t\v \f\n\r\t\v");
    std::string empty;

    empty = wh;
    wago::trim_front(empty);
    ASSERT_TRUE(empty.empty()) << "Failed: wago::trim_front";

    empty = wh;
    wago::trim_back(empty);
    ASSERT_TRUE(empty.empty()) << "Failed: wago::trim_back";

    empty = wh;
    wago::trim(empty);
    ASSERT_TRUE(empty.empty()) << "Failed: wago::trim";

    const std::string efront = wago::trimmed_front(wh);
    ASSERT_TRUE(efront.empty()) << "Failed: wago::trimmed_front";

    const std::string eback = wago::trimmed_back(wh);
    ASSERT_TRUE(eback.empty()) << "Failed: wago::trimmed_back";

    const std::string etrim = wago::trimmed(wh);
    ASSERT_TRUE(etrim.empty()) << "Failed: wago::trimmed";
}


TEST(wstd_string_trim, trim_non_wh)
{
    const std::string wh("this is non white spaces");
    std::string processed;

    processed = wh;
    wago::trim_front(processed);
    ASSERT_EQ(wh, processed) << "Failed: wago::trim_front";

    processed = wh;
    wago::trim_back(processed);
    ASSERT_EQ(wh, processed) << "Failed: wago::trim_back";

    processed = wh;
    wago::trim(processed);
    ASSERT_EQ(wh, processed) << "Failed: wago::trim";

    const std::string nefront = wago::trimmed_front(wh);
    ASSERT_EQ(wh, nefront) << "Failed: wago::trimmed_front";

    const std::string neback = wago::trimmed_back(wh);
    ASSERT_EQ(wh, neback) << "Failed: wago::trimmed_back";

    const std::string netrim = wago::trimmed(wh);
    ASSERT_EQ(wh, netrim) << "Failed: wago::trimmed";
}


TEST(wstd_string_trim, trim_front_wh)
{
    const std::string fwh("       \f\n\r\t\v      this is non white spaces");
    const std::string wh("this is non white spaces");
    std::string processed;

    processed = fwh;
    wago::trim_front(processed);
    ASSERT_EQ(wh, processed) << "Failed: wago::trim_front";

    processed = fwh;
    wago::trim_back(processed);
    ASSERT_EQ(fwh, processed) << "Failed: wago::trim_back";

    processed = fwh;
    wago::trim(processed);
    ASSERT_EQ(wh, processed) << "Failed: wago::trim";

    const std::string nefront = wago::trimmed_front(fwh);
    ASSERT_EQ(wh, nefront) << "Failed: wago::trimmed_front";

    const std::string neback = wago::trimmed_back(fwh);
    ASSERT_EQ(fwh, neback) << "Failed: wago::trimmed_back";

    const std::string netrim = wago::trimmed(fwh);
    ASSERT_EQ(wh, netrim) << "Failed: wago::trimmed";
}


TEST(wstd_string_trim, trim_back_wh)
{
    const std::string bwh("this is non white spaces       \f\n\r\t\v      ");
    const std::string wh("this is non white spaces");
    std::string processed;

    processed = bwh;
    wago::trim_front(processed);
    ASSERT_EQ(bwh, processed) << "Failed: wago::trim_front";

    processed = bwh;
    wago::trim_back(processed);
    ASSERT_EQ(wh, processed) << "Failed: wago::trim_back";

    processed = bwh;
    wago::trim(processed);
    ASSERT_EQ(wh, processed) << "Failed: wago::trim";

    const std::string nefront = wago::trimmed_front(bwh);
    ASSERT_EQ(bwh, nefront) << "Failed: wago::trimmed_front";

    const std::string neback = wago::trimmed_back(bwh);
    ASSERT_EQ(wh, neback) << "Failed: wago::trimmed_back";

    const std::string netrim = wago::trimmed(bwh);
    ASSERT_EQ(wh, netrim) << "Failed: wago::trimmed";
}


TEST(wstd_string_trim, trim_front_back_wh)
{
    const std::string fbwh("       \f\n\r\t\v      this is non white spaces       \f\n\r\t\v      ");
    const std::string fwh("       \f\n\r\t\v      this is non white spaces");
    const std::string bwh("this is non white spaces       \f\n\r\t\v      ");
    const std::string wh("this is non white spaces");
    std::string processed;

    processed = fbwh;
    wago::trim_front(processed);
    ASSERT_EQ(bwh, processed) << "Failed: wago::trim_front";

    processed = fbwh;
    wago::trim_back(processed);
    ASSERT_EQ(fwh, processed) << "Failed: wago::trim_back";

    processed = fbwh;
    wago::trim(processed);
    ASSERT_EQ(wh, processed) << "Failed: wago::trim";

    const std::string nefront = wago::trimmed_front(fbwh);
    ASSERT_EQ(bwh, nefront) << "Failed: wago::trimmed_front";

    const std::string neback = wago::trimmed_back(fbwh);
    ASSERT_EQ(fwh, neback) << "Failed: wago::trimmed_back";

    const std::string netrim = wago::trimmed(fbwh);
    ASSERT_EQ(wh, netrim) << "Failed: wago::trimmed";
}
