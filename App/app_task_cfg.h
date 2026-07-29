#ifndef __APP_TASK_CFG_H
#define __APP_TASK_CFG_H

/*
 * 全局任务配置表
 *
 * 优先级: 数字越大优先级越高 (FreeRTOS)
 *   采集任务 > 显示任务，确保数据及时采集
 *
 * ┌──────────────┬──────────┬────────┬──────┬──────────┐
 * │ 任务          │ 优先级    │ 栈(word)│ 周期  │ 职责      │
 * ├──────────────┼──────────┼────────┼──────┼──────────┤
 * │ TdsTask      │ 3        │ 256    │ 1s   │ TDS采集   │
 * │ WaterTask    │ 3        │ 256    │ 1s   │ 水位采集   │
 * │ MonitorTask  │ 2        │ 512    │ 0.5s │ 显示刷新   │
 * └──────────────┴──────────┴────────┴──────┴──────────┘
 */

#define TDS_TASK_NAME              "TdsTask"
#define TDS_TASK_STACK_SIZE        256
#define TDS_TASK_PRIORITY          3
#define TDS_TASK_PERIOD_MS         1000

#define WATER_TASK_NAME            "WaterTask"
#define WATER_TASK_STACK_SIZE      256
#define WATER_TASK_PRIORITY        3
#define WATER_TASK_PERIOD_MS       1000

#define MONITOR_TASK_NAME          "MonitorTask"
#define MONITOR_TASK_STACK_SIZE    512
#define MONITOR_TASK_PRIORITY      2
#define MONITOR_TASK_PERIOD_MS     500

#define SHT40_TASK_NAME            "Sht40Task"
#define SHT40_TASK_STACK_SIZE      256
#define SHT40_TASK_PRIORITY        3
#define SHT40_TASK_PERIOD_MS       2000

#endif