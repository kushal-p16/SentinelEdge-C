#include <stdio.h>
#include "sensor_monitor.h"
/* Simulates a temperature sensor stream on an embedded device.
   On real hardware, readings would come from ADC / I2C / UART. */
int main(void) {
    float readings[] = {36.5f,37.0f,38.2f,41.0f,45.5f,52.0f,58.0f,63.0f,66.0f,64.0f,55.0f,44.0f};
    SensorMonitor temp;
    if (monitor_init(&temp, 4, 50.0f, 60.0f) != 0) { printf("init failed\n"); return 1; }
    printf("SentinelEdge-C: temperature monitoring (window=4, warn=50, fault=60)\n");
    for (size_t i = 0; i < sizeof(readings)/sizeof(readings[0]); i++) {
        SensorStatus s = monitor_update(&temp, readings[i]);
        printf("sample %2zu  reading=%5.1f C  avg=%5.1f C  status=%s\n",
               i+1, readings[i], rb_average(&temp.window), status_name(s));
    }
    printf("Total fault samples: %u\n", temp.fault_count);
    monitor_free(&temp);
    return 0;
}
