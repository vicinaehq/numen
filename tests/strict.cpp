#include "numen/numen.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("strict mode accepts grouped conversions and as") {
  numen::Numen calc;
  numen::EvalOptions opts{.parseOptions = {.strict = true, .locale = "en_US"}};
  CHECK(calc.evaluate("(1h + 30 mins) in seconds", opts) == "5,400s");
  CHECK(calc.evaluate("10m as inches", opts) == "393.700787in");
  CHECK(calc.evaluate("255 as hex", opts) == "0xff");
}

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
