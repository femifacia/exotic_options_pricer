#include <doctest/doctest.h>
#include "pricer/version.hpp"

static_assert(pricer::project_name() == "OptionPricer");

TEST_CASE("Project Name") {
    CHECK_EQ(pricer::project_name(), "OptionPricer");
}