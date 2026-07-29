#include "hal_water_level.h"
#include "drv_hx710b.h"
#include "Debug.h"

#define HX710B_WATER_DENSITY   1000.0f
#define HX710B_GRAVITY         9.80665f

/*
 * 标定系数 k (kPa/raw)
 *
 * 实测标定: d=1.5cm, raw₀=3015460, raw₁=3282978
 *   P = 0.0980665 × 1.5 = 0.14710 kPa
 *   delta = 3282978 - 3015460 = 267518
 *   k = 0.14710 / 267518 = 5.498e-7 kPa/raw
 */
#define HX710B_KPA_PER_RAW    5.498e-7f

static int32_t s_hx710b_zero = 0;
static uint8_t s_hx710b_calibrated = 0;

void hal_water_level_init(void)
{
    drv_hx710b_init();
    s_hx710b_zero = 0;
    s_hx710b_calibrated = 0;
}

void hal_water_level_calibrate(void)
{
    int32_t sum = 0;
    int32_t val;
    uint8_t i;
    uint8_t ok = 0;

    debug_println("[WaterLevel] calibrating zero point...");

    for (i = 0; i < 10; i++)
    {
        if (drv_hx710b_is_ready())
        {
            val = drv_hx710b_read(DRV_HX710B_CH_A_GAIN128);
            sum += val;
            ok++;
        }
    }

    if (ok > 0)
    {
        s_hx710b_zero = sum / ok;
        s_hx710b_calibrated = 1;
        debug_println("[WaterLevel] zero=%ld", s_hx710b_zero);
    }
    else
    {
        debug_println("[WaterLevel] calibrate failed!");
    }
}

hal_water_level_data_t hal_water_level_read(void)
{
    hal_water_level_data_t data;
    int32_t raw;
    int32_t delta;
    float pressure_kpa;

    data.ready = drv_hx710b_is_ready();

    if (!data.ready)
    {
        data.raw = 0;
        data.delta = 0;
        data.level_cm = 0;
        data.pressure_kpa = 0;
        return data;
    }

    raw = drv_hx710b_read(DRV_HX710B_CH_A_GAIN128);
    data.raw = raw;

    if (!s_hx710b_calibrated)
    {
        s_hx710b_zero = raw;
        s_hx710b_calibrated = 1;
    }

    delta = raw - s_hx710b_zero;
    data.delta = delta;

    if (delta > 0)
    {
        pressure_kpa = (float)delta * HX710B_KPA_PER_RAW;
        data.pressure_kpa = pressure_kpa;
        data.level_cm = pressure_kpa / (HX710B_WATER_DENSITY * HX710B_GRAVITY / 100000.0f);
    }
    else
    {
        data.pressure_kpa = 0;
        data.level_cm = 0;
    }

    debug_println("[WaterLevel] raw=%ld delta=%ld p=%.3fkPa h=%.1fcm",
                  raw, delta, data.pressure_kpa, data.level_cm);

    return data;
}