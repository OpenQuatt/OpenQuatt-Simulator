#include "../components/quatt_odu_simulator/quatt_odu_simulator_model.h"
#include "../components/quatt_odu_simulator/quatt_hydraulic_model.h"

#include <cassert>
#include <cmath>

namespace odu = esphome::quatt_odu_simulator;
namespace h = odu::hydraulics;

static bool near(float actual, float expected, float tolerance = 0.02f) {
  return std::fabs(actual - expected) <= tolerance;
}

static uint16_t read(odu::QuattOduSimulatorModel& model, uint16_t reg) {
  uint16_t raw = 0;
  assert(model.read_register(reg, raw));
  return raw;
}

int main() {
  odu::QuattOduSimulatorModel first, second;
  for (auto* model : {&first, &second}) {
    model->configure(odu::Profile::V1_5);
    assert(model->write_register(2010, 4096, 0));
    assert(model->write_register(2015, 300, 0));
  }
  h::Sample sample{};
  auto advance = [&](int steps, bool blocked) {
    for (int i = 0; i < steps; ++i) {
      const auto& a = first.state();
      const auto& b = second.state();
      const float target = h::target_flow({a.pump_request, a.pump_ipwm}, {b.pump_request, b.pump_ipwm}, 1, blocked);
      sample = h::advance(sample, target, 0.25f);
      h::update_model(first, 0.25f, sample);
      h::update_model(second, 0.25f, sample);
      assert(near(first.state().flow_lph, sample.flow_lph));
      assert(near(second.state().flow_lph, sample.flow_lph));
      assert(read(first, 2138) == read(second, 2138));
    }
  };
  advance(4, false);
  assert(read(first, 2138) == 0);
  advance(136, false);
  assert(near(read(first, 2138) * 0.618f, 945, 2));
  assert(read(first, 2115) & 0x2000U);
  assert(first.settings().flow_offset_lph == 950.0f);
  assert(first.settings().flow_gain_lph_per_ipwm == -1.0f);
  assert(!first.state().force_flow_without_relay);
  assert(second.write_register(2015, 1000, 0));
  advance(140, false);
  assert(near(first.state().flow_lph, 945 / std::sqrt(2.0f), 2));
  first.mutable_state().force_no_flow = true;
  advance(200, true);
  assert(first.state().force_no_flow);
  assert(read(first, 2138) == 0);
  assert(!(read(first, 2115) & 0x2000U));
  first.mutable_state().force_no_flow = false;
  advance(140, false);
  assert(near(first.state().flow_lph, 945 / std::sqrt(2.0f), 2));
  assert(first.write_register(2010, 0, 0));
  advance(200, false);
  assert(read(first, 2138) == 0);
}
