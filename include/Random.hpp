#pragma once


namespace random {
  template<ranges::input_range Range>
  requires(ranges::sized_range<Range>)
  auto choose(Range&& range) {
    size_t len = ranges::size(range);
    if (len == 0) {
      throw invalid_argument("random::choose() empty range.");
    }

    mt19937 random{random_device{}()};
    size_t idx = uniform_int_distribution<size_t>{0, len - 1}(random);

    return *ranges::next(
      ranges::begin(range), 
      static_cast<ranges::range_difference_t<Range>>(idx)
    );
  }

  template<ranges::forward_range Range>
  auto sample(Range&& range, size_t count) -> vector<ranges::range_value_t<Range>> {
    mt19937 random{random_device{}()};
    vector<ranges::range_value_t<Range>> elements { };

    if constexpr(ranges::sized_range<Range>) {
      count = min(count, ranges::size(range));
      elements.reserve(count);
    } else count = min(count, numeric_limits<ranges::range_difference_t<Range>>::max());

    ranges::sample(range, back_inserter(elements), count, random);
    return elements;
  }
}