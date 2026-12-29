#include "helpers.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Should reject ill-formed in strict mode") {
  numen::Numen calc{};
  auto opts = numen::EvalOptions{.parseOptions = {.strict = true}};
  auto eval = [&](auto &&str) { return calc.evaluate(str, opts); };

  numen::EvalOptions us{.parseOptions = {.strict = true, .locale = "en_US"}};
  REQUIRE(calc.evaluate("5 323", us) == "5,323");
  REQUIRE(calc.evaluate("5 32", us) == "532");
  REQUIRE(calc.evaluate("5  32", us) == "532");
  REQUIRE_FALSE(calc.evaluate("what time is it currently", opts));
  REQUIRE_FALSE(eval("time inewoeoweiwewo"));
  REQUIRE_FALSE(eval("3 in jan"));
  REQUIRE_FALSE(eval("5 bears plus 2 rabbits"));
  REQUIRE_FALSE(eval("how many m in km"));
  REQUIRE_FALSE(eval("nvidia m"));
  REQUIRE_FALSE(eval("pdf k"));
}

TEST_CASE("Strict mode rejects trailing tokens") {
  numen::Numen calc{};
  auto opts = numen::EvalOptions{.parseOptions = {.strict = true, .locale = "en_US"}};

  for (auto input : {"1 + 2)", "(1 + 2)) * 10", "5 ) 3", "2 * 3 ) + 4", "10 km , 5",
                     "10 km ; 5", "sqrt(9))", "min(2, 3), 4"}) {
    CAPTURE(input);
    CHECK_FALSE(calc.evaluate(input, opts));
  }
}

TEST_CASE("Strict mode accepts groups and function argument separators") {
  numen::Numen calc{};
  auto opts = numen::EvalOptions{.parseOptions = {.strict = true, .locale = "en_US"}};

  CHECK(calc.evaluate("(1 + 2) * 10", opts) == "30");
  CHECK(calc.evaluate("min(2, max(3, 4))", opts) == "2");
  CHECK(calc.evaluate("min((2 + 3), 4)", opts) == "4");
  CHECK(calc.evaluate("min(2; max(3; 4))", opts) == "2");
  CHECK(calc.evaluate("1,234.5 + 1", opts) == "1,235.5");
}

TEST_CASE("Strict mode respects decimal comma and semicolon arguments") {
  if (!test::localeAvailable("fr_FR.UTF-8")) { SKIP("fr_FR.UTF-8 locale not available"); }

  numen::Numen calc{};
  auto opts = numen::EvalOptions{.parseOptions = {.strict = true, .locale = "fr_FR"}};

  CHECK(calc.evaluate("1,5 + 2,5", opts) == "4");
  CHECK(calc.evaluate("min(1,5; max(2,5; 3,5))", opts) == "1,5");
  CHECK_FALSE(calc.evaluate("10 km ; 5", opts));
}

TEST_CASE("Strict mode still accepts incomplete input at end of input") {
  numen::Numen calc{};
  auto opts = numen::EvalOptions{.parseOptions = {.strict = true, .locale = "en_US"}};

  CHECK(calc.evaluate("2 +", opts) == "2");
  CHECK(calc.evaluate("1 + 2 *", opts) == "3");
  CHECK(calc.evaluate("sqrt(4 +", opts) == "2");
  CHECK(calc.evaluate("min(2, 100", opts) == "2");
  CHECK(calc.evaluate("(1 + 2", opts) == "3");
  CHECK(calc.evaluate("2 * (3 +", opts) == "6");
}

TEST_CASE("Loose mode still ignores trailing delimiters") {
  numen::Numen calc{};
  auto opts = numen::EvalOptions{.parseOptions = {.strict = false, .locale = "en_US"}};

  CHECK(calc.evaluate("1 + 2)", opts) == "3");
  CHECK(calc.evaluate("(1 + 2)) * 10", opts) == "3");
  CHECK(calc.evaluate("5 ) 3", opts) == "5");
  CHECK(calc.evaluate("2 * 3 ) + 4", opts) == "6");
  CHECK(calc.evaluate("10 km , 5", opts) == "10km");
}
