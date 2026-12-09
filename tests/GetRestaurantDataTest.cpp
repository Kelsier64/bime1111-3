#include "GetRestaurantData.h"
#include "TemporaryCsv.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

namespace {

TEST(GetRestaurantDataTest, SkipsHeaderAndEmptyLinesAndReadsCrLfRecordsInFileOrder) {
    const TemporaryCsv file;
    file.write("this header does not have to be valid CSV\r\n"
               "\r\n"
               "8,Noodle, Rice & Tea,30,44\r\n"
               "7,\"Tea, Rice & Soup\",20,45\r\n"
               "\r\n"
               "9,Chef \"Special\",0,50\r\n"
               "1,\"Say \"\"hi\"\"\",10,42\r\n");

    const auto records = getRestaurantData(file.path());
    ASSERT_EQ(records.size(), 4u);
    EXPECT_EQ(records[0].id, 8);
    EXPECT_EQ(records[0].name, "Noodle, Rice & Tea");
    EXPECT_EQ(records[0].deliveryFee, 30);
    EXPECT_EQ(records[0].rating, 44);
    EXPECT_EQ(records[1].id, 7);
    EXPECT_EQ(records[1].name, "Tea, Rice & Soup");
    EXPECT_EQ(records[2].id, 9);
    EXPECT_EQ(records[2].name, "Chef \"Special\"");
    EXPECT_EQ(records[3].id, 1);
    EXPECT_EQ(records[3].name, "Say \"\"hi\"\"");
}

TEST(GetRestaurantDataTest, ReturnsNoRecordsForAnEmptyFile) {
    const TemporaryCsv file;
    file.write("");
    EXPECT_TRUE(getRestaurantData(file.path()).empty());
}

TEST(GetRestaurantDataTest, ThrowsForAMissingFile) {
    const TemporaryCsv file;
    EXPECT_THROW(getRestaurantData(file.path()), std::runtime_error);
}

TEST(GetRestaurantDataTest, RejectsMalformedNumericFields) {
    const TemporaryCsv file;
    for (const char* row : {"7,Tea,30,4.5", "3abc,Tea,30,45", "7,Tea,,45"}) {
        SCOPED_TRACE(row);
        file.write(std::string("id,name,deliveryFee,rating\n") + row + "\n");
        EXPECT_THROW(getRestaurantData(file.path()), std::runtime_error);
    }
}

TEST(GetRestaurantDataTest, RejectsLinesWithFewerThanFourFields) {
    const TemporaryCsv file;
    file.write("id,name,deliveryFee,rating\n7,Tea,30\n");
    EXPECT_THROW(getRestaurantData(file.path()), std::runtime_error);
}

}  // namespace
