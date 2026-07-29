#include "app_monitor.h"
#include "app_task_cfg.h"
#include "app_shared_data.h"
#include "hal_display.h"
#include "hal_esp8266.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    float tds_ppm;
    float water_level_cm;
    float pressure_kpa;
    float temperature;
    float humidity;
    int16_t tds_raw;
    int32_t hx710b_raw;
    uint8_t status;
    uint8_t ads_ok;
    uint8_t hx710b_ok;
    uint8_t sht40_ok;
} monitor_data_t;

static monitor_data_t s_prev = {0};
static uint8_t s_first_draw = 1;

/*
 * 屏幕布局定义 (240 x 320)
 *
 * ┌──────────────────────────────────────┐ 0
 * │           Water Monitor              │ 4
 * │══════════════════════════════════════│ 28~30
 * │                                      │
 * │ TDS:    150ppm(GOOD)                 │ 36
 * │ Level:  1.5cm                        │ 54
 * │ Press:  0.15kPa                      │ 72
 * │ Temp:   25.3C                        │ 90
 * │ Humi:   65.2%                        │ 108
 * │──────────────────────────────────────│ 124
 * │                                      │
 * │ TDS Bar:  ████████                   │ 130
 * │ Level Bar: ██                        │ 150
 * │ Temp Bar:  ██████                    │ 170
 * │──────────────────────────────────────│ 190
 * │                                      │
 * │ Status: NORMAL                       │ 198
 * │ ADS:2000   HX:3282978   SHT:OK      │ 222
 * └──────────────────────────────────────┘ 320
 */

#define SCREEN_W                240
#define SCREEN_H                320

#define TITLE_Y                 4
#define HLINE1_Y1               28
#define HLINE1_Y2               30

#define TDS_LABEL_X             10
#define TDS_LABEL_Y             36
#define TDS_VALUE_X             60
#define TDS_VALUE_Y             36
#define TDS_VALUE_W             (SCREEN_W - TDS_VALUE_X)
#define TDS_VALUE_H             16

#define LEVEL_LABEL_X           10
#define LEVEL_LABEL_Y           54
#define LEVEL_VALUE_X           70
#define LEVEL_VALUE_Y           54
#define LEVEL_VALUE_W           (SCREEN_W - LEVEL_VALUE_X)
#define LEVEL_VALUE_H           16

#define PRESS_LABEL_X           10
#define PRESS_LABEL_Y           72
#define PRESS_VALUE_X           70
#define PRESS_VALUE_Y           72
#define PRESS_VALUE_W           (SCREEN_W - PRESS_VALUE_X)
#define PRESS_VALUE_H           16

#define TEMP_LABEL_X            10
#define TEMP_LABEL_Y            90
#define TEMP_VALUE_X            70
#define TEMP_VALUE_Y            90
#define TEMP_VALUE_W            (SCREEN_W - TEMP_VALUE_X)
#define TEMP_VALUE_H            16

#define HUMI_LABEL_X            10
#define HUMI_LABEL_Y            108
#define HUMI_VALUE_X            70
#define HUMI_VALUE_Y            108
#define HUMI_VALUE_W            (SCREEN_W - HUMI_VALUE_X)
#define HUMI_VALUE_H            16

#define HLINE2_Y                124

#define TDS_BAR_LABEL_X         10
#define TDS_BAR_LABEL_Y         130
#define TDS_BAR_X1              85
#define TDS_BAR_Y1              132
#define TDS_BAR_X2              229
#define TDS_BAR_Y2              142
#define TDS_BAR_MAX_W           144

#define LEVEL_BAR_LABEL_X       10
#define LEVEL_BAR_LABEL_Y       150
#define LEVEL_BAR_X1            85
#define LEVEL_BAR_Y1            152
#define LEVEL_BAR_X2            229
#define LEVEL_BAR_Y2            162
#define LEVEL_BAR_MAX_W         144

#define TEMP_BAR_LABEL_X        10
#define TEMP_BAR_LABEL_Y        170
#define TEMP_BAR_X1             85
#define TEMP_BAR_Y1             172
#define TEMP_BAR_X2             229
#define TEMP_BAR_Y2             182
#define TEMP_BAR_MAX_W          144

#define HLINE3_Y                190

#define STATUS_LABEL_X          10
#define STATUS_LABEL_Y          198
#define STATUS_VALUE_X          80
#define STATUS_VALUE_Y          198
#define STATUS_VALUE_W          (SCREEN_W - STATUS_VALUE_X)
#define STATUS_VALUE_H          16

#define DEBUG_Y                 222
#define DEBUG_H                 12
#define DEBUG_ADS_X             10
#define DEBUG_HX_X              90
#define DEBUG_SHT_X             170

static void monitor_draw_hline_fast(uint16_t x, uint16_t y, uint16_t len, uint16_t color)
{
    hal_display_fill_rect(x, y, x + len - 1, y, color);
}

static void draw_static_ui(void)
{
    hal_display_clear(HAL_COLOR_WHITE);

    monitor_draw_hline_fast(0, HLINE1_Y1, SCREEN_W, HAL_COLOR_BLUE);
    monitor_draw_hline_fast(0, HLINE1_Y2, SCREEN_W, HAL_COLOR_BLUE);
    hal_display_show_string(40, TITLE_Y, 24, "Water Monitor", HAL_COLOR_BLUE);

    hal_display_show_string(TDS_LABEL_X, TDS_LABEL_Y, 16, "TDS:", HAL_COLOR_BLACK);
    hal_display_show_string(LEVEL_LABEL_X, LEVEL_LABEL_Y, 16, "Level:", HAL_COLOR_BLACK);
    hal_display_show_string(PRESS_LABEL_X, PRESS_LABEL_Y, 16, "Press:", HAL_COLOR_BLACK);
    hal_display_show_string(TEMP_LABEL_X, TEMP_LABEL_Y, 16, "Temp:", HAL_COLOR_BLACK);
    hal_display_show_string(HUMI_LABEL_X, HUMI_LABEL_Y, 16, "Humi:", HAL_COLOR_BLACK);

    monitor_draw_hline_fast(0, HLINE2_Y, SCREEN_W, HAL_COLOR_LGRAY);

    hal_display_show_string(TDS_BAR_LABEL_X, TDS_BAR_LABEL_Y, 16, "TDS Bar:", HAL_COLOR_BLACK);
    hal_display_draw_rect(TDS_BAR_X1 - 1, TDS_BAR_Y1 - 1, TDS_BAR_X2 + 1, TDS_BAR_Y2 + 1, HAL_COLOR_BLUE);

    hal_display_show_string(LEVEL_BAR_LABEL_X, LEVEL_BAR_LABEL_Y, 16, "Level Bar:", HAL_COLOR_BLACK);
    hal_display_draw_rect(LEVEL_BAR_X1 - 1, LEVEL_BAR_Y1 - 1, LEVEL_BAR_X2 + 1, LEVEL_BAR_Y2 + 1, HAL_COLOR_BLUE);

    hal_display_show_string(TEMP_BAR_LABEL_X, TEMP_BAR_LABEL_Y, 16, "Temp Bar:", HAL_COLOR_BLACK);
    hal_display_draw_rect(TEMP_BAR_X1 - 1, TEMP_BAR_Y1 - 1, TEMP_BAR_X2 + 1, TEMP_BAR_Y2 + 1, HAL_COLOR_BLUE);

    monitor_draw_hline_fast(0, HLINE3_Y, SCREEN_W, HAL_COLOR_LGRAY);
    hal_display_show_string(STATUS_LABEL_X, STATUS_LABEL_Y, 16, "Status:", HAL_COLOR_BLACK);
}

static void draw_tds_value(float ppm)
{
    char buf[32];
    uint16_t color;

    hal_display_fill_rect(TDS_VALUE_X, TDS_VALUE_Y,
                          TDS_VALUE_X + TDS_VALUE_W - 1,
                          TDS_VALUE_Y + TDS_VALUE_H - 1, HAL_COLOR_WHITE);

    if (ppm > 600.0f)
    {
        sprintf(buf, "%.0fppm(BAD)", ppm);
        color = HAL_COLOR_RED;
    }
    else if (ppm > 300.0f)
    {
        sprintf(buf, "%.0fppm(MID)", ppm);
        color = HAL_COLOR_YELLOW;
    }
    else
    {
        sprintf(buf, "%.0fppm(GOOD)", ppm);
        color = HAL_COLOR_GREEN;
    }
    hal_display_show_string(TDS_VALUE_X, TDS_VALUE_Y, 16, buf, color);
}

static void draw_level_value(float cm)
{
    char buf[32];
    hal_display_fill_rect(LEVEL_VALUE_X, LEVEL_VALUE_Y,
                          LEVEL_VALUE_X + LEVEL_VALUE_W - 1,
                          LEVEL_VALUE_Y + LEVEL_VALUE_H - 1, HAL_COLOR_WHITE);
    sprintf(buf, "%.1fcm", cm);
    hal_display_show_string(LEVEL_VALUE_X, LEVEL_VALUE_Y, 16, buf, HAL_COLOR_RED);
}

static void draw_pressure_value(float kpa)
{
    char buf[32];
    hal_display_fill_rect(PRESS_VALUE_X, PRESS_VALUE_Y,
                          PRESS_VALUE_X + PRESS_VALUE_W - 1,
                          PRESS_VALUE_Y + PRESS_VALUE_H - 1, HAL_COLOR_WHITE);
    sprintf(buf, "%.2fkPa", kpa);
    hal_display_show_string(PRESS_VALUE_X, PRESS_VALUE_Y, 16, buf, HAL_COLOR_BLUE);
}

static void draw_temp_value(float temp)
{
    char buf[32];
    hal_display_fill_rect(TEMP_VALUE_X, TEMP_VALUE_Y,
                          TEMP_VALUE_X + TEMP_VALUE_W - 1,
                          TEMP_VALUE_Y + TEMP_VALUE_H - 1, HAL_COLOR_WHITE);
    sprintf(buf, "%.1fC", temp);
    hal_display_show_string(TEMP_VALUE_X, TEMP_VALUE_Y, 16, buf, HAL_COLOR_RED);
}

static void draw_humi_value(float humi)
{
    char buf[32];
    hal_display_fill_rect(HUMI_VALUE_X, HUMI_VALUE_Y,
                          HUMI_VALUE_X + HUMI_VALUE_W - 1,
                          HUMI_VALUE_Y + HUMI_VALUE_H - 1, HAL_COLOR_WHITE);
    sprintf(buf, "%.1f%%", humi);
    hal_display_show_string(HUMI_VALUE_X, HUMI_VALUE_Y, 16, buf, HAL_COLOR_CYAN);
}

static void draw_tds_bar(float ppm)
{
    uint16_t bar_len;

    hal_display_fill_rect(TDS_BAR_X1, TDS_BAR_Y1, TDS_BAR_X2, TDS_BAR_Y2, HAL_COLOR_WHITE);

    bar_len = (uint16_t)(ppm / 1000.0f * TDS_BAR_MAX_W);
    if (bar_len > TDS_BAR_MAX_W) bar_len = TDS_BAR_MAX_W;
    if (bar_len > 0)
    {
        uint16_t bar_color = HAL_COLOR_GREEN;
        if (ppm > 600.0f) bar_color = HAL_COLOR_RED;
        else if (ppm > 300.0f) bar_color = HAL_COLOR_YELLOW;
        hal_display_fill_rect(TDS_BAR_X1, TDS_BAR_Y1, TDS_BAR_X1 + bar_len, TDS_BAR_Y2, bar_color);
    }
}

static void draw_level_bar(float cm)
{
    uint16_t bar_len;

    hal_display_fill_rect(LEVEL_BAR_X1, LEVEL_BAR_Y1, LEVEL_BAR_X2, LEVEL_BAR_Y2, HAL_COLOR_WHITE);

    bar_len = (uint16_t)(cm / 400.0f * LEVEL_BAR_MAX_W);
    if (bar_len > LEVEL_BAR_MAX_W) bar_len = LEVEL_BAR_MAX_W;
    if (bar_len > 0)
    {
        hal_display_fill_rect(LEVEL_BAR_X1, LEVEL_BAR_Y1, LEVEL_BAR_X1 + bar_len, LEVEL_BAR_Y2, HAL_COLOR_CYAN);
    }
}

static void draw_temp_bar(float temp)
{
    uint16_t bar_len;
    uint16_t bar_color;

    hal_display_fill_rect(TEMP_BAR_X1, TEMP_BAR_Y1, TEMP_BAR_X2, TEMP_BAR_Y2, HAL_COLOR_WHITE);

    if (temp < 0.0f) temp = 0.0f;
    if (temp > 50.0f) temp = 50.0f;
    bar_len = (uint16_t)(temp / 50.0f * TEMP_BAR_MAX_W);
    if (bar_len > TEMP_BAR_MAX_W) bar_len = TEMP_BAR_MAX_W;
    if (bar_len > 0)
    {
        bar_color = HAL_COLOR_GREEN;
        if (temp > 40.0f) bar_color = HAL_COLOR_RED;
        else if (temp > 30.0f) bar_color = HAL_COLOR_YELLOW;
        hal_display_fill_rect(TEMP_BAR_X1, TEMP_BAR_Y1, TEMP_BAR_X1 + bar_len, TEMP_BAR_Y2, bar_color);
    }
}

static void draw_status(uint8_t status)
{
    hal_display_fill_rect(STATUS_VALUE_X, STATUS_VALUE_Y,
                          STATUS_VALUE_X + STATUS_VALUE_W - 1,
                          STATUS_VALUE_Y + STATUS_VALUE_H - 1, HAL_COLOR_WHITE);
    switch (status)
    {
        case 0: hal_display_show_string(STATUS_VALUE_X, STATUS_VALUE_Y, 16, "IDLE", HAL_COLOR_GRAY); break;
        case 1: hal_display_show_string(STATUS_VALUE_X, STATUS_VALUE_Y, 16, "NORMAL", HAL_COLOR_GREEN); break;
        case 2: hal_display_show_string(STATUS_VALUE_X, STATUS_VALUE_Y, 16, "WARNING", HAL_COLOR_YELLOW); break;
        case 3: hal_display_show_string(STATUS_VALUE_X, STATUS_VALUE_Y, 16, "ALARM!", HAL_COLOR_RED); break;
        default: hal_display_show_string(STATUS_VALUE_X, STATUS_VALUE_Y, 16, "UNKNOWN", HAL_COLOR_GRAY); break;
    }
}

static void draw_debug_info(uint8_t ads_ok, int16_t tds_raw, uint8_t hx_ok, int32_t hx_raw, uint8_t sht_ok)
{
    char buf[32];

    hal_display_fill_rect(DEBUG_ADS_X, DEBUG_Y, SCREEN_W - 1, DEBUG_Y + DEBUG_H - 1, HAL_COLOR_WHITE);

    if (!ads_ok)
        hal_display_show_string(DEBUG_ADS_X, DEBUG_Y, 12, "ADS:OFF", HAL_COLOR_RED);
    else
    {
        sprintf(buf, "ADS:%d", tds_raw);
        hal_display_show_string(DEBUG_ADS_X, DEBUG_Y, 12, buf, HAL_COLOR_GRAY);
    }

    if (!hx_ok)
        hal_display_show_string(DEBUG_HX_X, DEBUG_Y, 12, "HX:OFF", HAL_COLOR_RED);
    else
    {
        sprintf(buf, "HX:%ld", hx_raw);
        hal_display_show_string(DEBUG_HX_X, DEBUG_Y, 12, buf, HAL_COLOR_GRAY);
    }

    if (!sht_ok)
        hal_display_show_string(DEBUG_SHT_X, DEBUG_Y, 12, "SHT:OFF", HAL_COLOR_RED);
    else
        hal_display_show_string(DEBUG_SHT_X, DEBUG_Y, 12, "SHT:OK", HAL_COLOR_GRAY);
}

static void monitor_update_display(const monitor_data_t *data)
{
    if (s_first_draw)
    {
        draw_static_ui();
        s_first_draw = 0;
    }

    if (s_prev.tds_ppm != data->tds_ppm)
        draw_tds_value(data->tds_ppm);

    if (s_prev.water_level_cm != data->water_level_cm)
        draw_level_value(data->water_level_cm);

    if (s_prev.pressure_kpa != data->pressure_kpa)
        draw_pressure_value(data->pressure_kpa);

    if (s_prev.temperature != data->temperature)
        draw_temp_value(data->temperature);

    if (s_prev.humidity != data->humidity)
        draw_humi_value(data->humidity);

    if (s_prev.tds_ppm != data->tds_ppm)
        draw_tds_bar(data->tds_ppm);

    if (s_prev.water_level_cm != data->water_level_cm)
        draw_level_bar(data->water_level_cm);

    if (s_prev.temperature != data->temperature)
        draw_temp_bar(data->temperature);

    if (s_prev.status != data->status)
        draw_status(data->status);

    if (s_prev.tds_raw != data->tds_raw || s_prev.hx710b_raw != data->hx710b_raw || s_prev.sht40_ok != data->sht40_ok)
        draw_debug_info(data->ads_ok, data->tds_raw, data->hx710b_ok, data->hx710b_raw, data->sht40_ok);

    s_prev = *data;
}

static void monitor_task(void *pvParameters)
{
    monitor_data_t local_data = {0};

    hal_display_init();
    hal_esp8266_init();
    monitor_update_display(&local_data);
    vTaskDelay(pdMS_TO_TICKS(3000));

    for (;;)
    {
        xSemaphoreTake(g_data_mutex, portMAX_DELAY);
        local_data.tds_ppm = g_shared_data.tds_ppm;
        local_data.tds_raw = g_shared_data.tds_raw;
        local_data.ads_ok = g_shared_data.ads_ok;
        local_data.water_level_cm = g_shared_data.water_level_cm;
        local_data.pressure_kpa = g_shared_data.pressure_kpa;
        local_data.hx710b_raw = g_shared_data.hx710b_raw;
        local_data.hx710b_ok = g_shared_data.hx710b_ok;
        local_data.temperature = g_shared_data.temperature;
        local_data.humidity = g_shared_data.humidity;
        local_data.sht40_ok = g_shared_data.sht40_ok;
        xSemaphoreGive(g_data_mutex);

        if (local_data.tds_ppm > 600.0f || local_data.water_level_cm > 350.0f)
            local_data.status = 3;
        else if (local_data.tds_ppm > 300.0f || local_data.water_level_cm > 250.0f)
            local_data.status = 2;
        else if (local_data.ads_ok && local_data.hx710b_ok)
            local_data.status = 1;
        else
            local_data.status = 0;

        monitor_update_display(&local_data);

        hal_esp8266_send_data(local_data.tds_ppm, local_data.water_level_cm,
                              local_data.pressure_kpa, local_data.temperature,
                              local_data.humidity, local_data.status);

        vTaskDelay(pdMS_TO_TICKS(MONITOR_TASK_PERIOD_MS));
    }
}

void app_monitor_task_create(void)
{
    xTaskCreate(monitor_task, MONITOR_TASK_NAME, MONITOR_TASK_STACK_SIZE, NULL, MONITOR_TASK_PRIORITY, NULL);
}