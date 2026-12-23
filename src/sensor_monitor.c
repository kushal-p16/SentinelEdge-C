#include "sensor_monitor.h"
int monitor_init(SensorMonitor *m, size_t window, float warn, float fault) {
    if (!m || warn >= fault) return -1;
    if (rb_init(&m->window, window) != 0) return -1;
    m->warn_threshold = warn; m->fault_threshold = fault; m->fault_count = 0;
    return 0;
}
void monitor_free(SensorMonitor *m) { if (m) rb_free(&m->window); }
SensorStatus monitor_update(SensorMonitor *m, float reading) {
    rb_push(&m->window, reading);
    float avg = rb_average(&m->window);   /* smoothed value, noise-resistant */
    if (avg >= m->fault_threshold) { m->fault_count++; return STATUS_FAULT; }
    if (avg >= m->warn_threshold) return STATUS_WARNING;
    return STATUS_OK;
}
const char *status_name(SensorStatus s) {
    switch (s) {
        case STATUS_WARNING: return "WARNING";
        case STATUS_FAULT:   return "FAULT";
        default:             return "OK";
    }
}
