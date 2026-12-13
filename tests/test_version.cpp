

#include <doctest/doctest.h>
#include "pricer/version.hpp"

static_assert(pricer::version() == "0.1.0");

TEST_CASE("Version") {
    CHECK_EQ(pricer::version(), "0.1.0");
}


