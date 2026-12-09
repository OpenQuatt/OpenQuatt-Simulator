# Duo v1.5 hydraulic reference fixture

The existing individual ODU models remain the default. In the combined
simulator, enable **ODU Duo v1.5 hydraulic reference** to model the common
Duo circuit. **ODU hydraulic flow factor** (0..1.5, default 1.0) changes the
hydraulic resistance approximation. Switch off the reference mode to restore
the legacy fixture. The ODU register profiles remain independently selectable;
this hydraulic fixture is calibrated only for a V1.5 Duo.

## Calibration and limits

From 562 selected-flow samples, synchronized to the latest reported equal
pump commands (iPWM 198..543), the fitted linear curve was
Q = 1373.603 - 1.426845 * iPWM (L/h, R² = 0.9864). Use the rounded reference
Q = 1380 - 1.45 * iPWM (in-sample MAE 8.1 L/h). The raw capture is not included.
The fit describes one installation, not all V1.5 systems or a manufacturer's
pump map.

When both pumps run, the common circuit flow is the root-mean-square of
both reference contributions, multiplied by the flow factor. With only one
pump running, the 1/sqrt(2) factor is a synthetic approximation. Different
commands, extrapolation outside 198..543, a 1 s start delay and the 5 s time
constant have not been independently measured.

The common circuit target follows R2010 (relay enabled) and R2015 (inverse
PWM, 1000 = stop). Both ODUs receive the same physical flow before their
thermal update. `force_no_flow` on either unit represents a blockage of the
series circuit; the target becomes zero. The external pump switch supplies
an assumed independent 800 L/h minimum flow unless blocked. Manual sensor
telemetry overrides remain available; they may intentionally differ from
physical flow. R2137 pump power telemetry is unchanged.

The header `quatt_hydraulic_model.h` is intended as the canonical portable
source to vendor in OpenQuatt Emulator. The reference mode is opt-in to keep
existing HIL tests reproducible.

## Validation

CI automatically compiles both new `tests/*_test.cpp` files. Run the existing
host and ESPHome compile checks before merging. Validate calibrated closed-loop
flow control and lowflow behavior with the physical HIL separately; the
current calibration is only static and not a full hydraulic validation.
