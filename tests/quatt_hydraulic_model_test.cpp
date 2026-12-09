#include "../components/quatt_odu_simulator/quatt_hydraulic_model.h"

#include <cassert>
#include <cmath>

namespace h = esphome::quatt_odu_simulator::hydraulics;

static bool near(float actual, float expected, float tolerance = 0.02f) {
  return std::fabs(actual - expected) <= tolerance;
}

int main() {
  const h::PumpCommand off{false, 300}, stop{true, 1000}, p300{true, 300}, p400{true, 400};
  assert(near(h::target_flow(p300, p300, 1, false), 945));
  assert(near(h::target_flow(p400, p400, 1, false), 800));
  assert(near(h::target_flow({true, 198}, {true, 198}, 1, false), 1092.9f));
  assert(near(h::target_flow({true, 543}, {true, 543}, 1, false), 592.65f));
  assert(near(h::target_flow(p300, off, 1, false), 945 / std::sqrt(2.0f)));
  assert(near(h::target_flow(p300, p400, 1, false), std::sqrt((945.f * 945.f + 800.f * 800.f) / 2)));
  assert(near(h::target_flow(p300, p300, 0.5f, false), 472.5f));
  assert(h::target_flow(p300, p300, 1, true) == 0);
  assert(h::target_flow(stop, off, 1, false) == 0);
  assert(h::target_flow(off, off, 1, false, 800) == 800);
  assert(h::target_flow(off, off, 1, true, 800) == 0);
  assert(h::target_flow(p300, p300, -1, false) == 0);
  h::Sample small{}, large{};
  for (int i = 0; i < 10; ++i) small = h::advance(small, 800, 0.1f);
  assert(near(small.flow_lph, 0));
  for (int i = 0; i < 50; ++i) small = h::advance(small, 800, 0.1f);
  large = h::advance(large, 800, 6);
  assert(near(small.flow_lph, large.flow_lph));
  assert(near(large.flow_lph, 800 * (1 - std::exp(-1.0f))));
  auto decay = h::advance(large, 0, 5);
  assert(near(decay.flow_lph, large.flow_lph * std::exp(-1.0f)));
  assert(decay.start_elapsed_s == 0);
  assert(h::advance(decay, 0, 100).flow_lph == 0);
}
