# Features

Status: Accepted 2026-08-29.

## Existing feature inventory

- `FEAT-001-climate-sensing`: reads DHT11 temperature/humidity, averages analog gas samples, and reports LDR brightness.
- `FEAT-002-ventilation-control`: applies gas-sensor hysteresis to a DC ventilation motor; disabled in the current sketch.
- `FEAT-003-curtain-control`: moves a servo curtain in response to LDR brightness; disabled in the current sketch.
- `FEAT-004-distance-display`: measures ultrasonic distance and renders it on a multiplexed 4-digit display.
- `FEAT-005-gate-control`: opens and closes a stepper-driven gate from ultrasonic distance thresholds.
- `FEAT-006-status-indication`: controls a red status LED alongside gate proximity decisions.
- `FEAT-007-tft-display`: renders climate readings or sensor errors on an ST7735 TFT; the sketch currently passes ultrasonic distance as the first display value, which requires product-intent confirmation.

Create one `FEAT-<number>-<slug>.md` file per feature using the `feature-workflow` template.
