#ifndef SENSOR_MONITOR_H
#define SENSOR_MONITOR_H
#include "ring_buffer.h"
typedef enum { STATUS_OK = 0, STATUS_WARNING, STATUS_FAULT } SensorStatus;
typedef struct {
    RingBuffer window;      /* last N samples */
    float warn_threshold;
    float fault_threshold;
    unsigned fault_count;
} SensorMonitor;
int monitor_init(SensorMonitor *m, size_t window, float warn, float fault);
void monitor_free(SensorMonitor *m);
SensorStatus monitor_update(SensorMonitor *m, float reading);
const char *status_name(SensorStatus s);
#endif
