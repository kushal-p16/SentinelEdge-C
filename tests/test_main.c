#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "../src/sensor_monitor.h"
int main(void) {
    RingBuffer rb; assert(rb_init(&rb, 3) == 0);
    rb_push(&rb, 10); rb_push(&rb, 20); rb_push(&rb, 30); rb_push(&rb, 40);
    assert(fabsf(rb_average(&rb) - 30.0f) < 0.001f);  /* oldest overwritten */
    assert(fabsf(rb_latest(&rb) - 40.0f) < 0.001f);
    rb_free(&rb);
    SensorMonitor m; assert(monitor_init(&m, 2, 50, 60) == 0);
    assert(monitor_update(&m, 40) == STATUS_OK);
    assert(monitor_update(&m, 70) == STATUS_WARNING);  /* avg 55 */
    assert(monitor_update(&m, 70) == STATUS_FAULT);    /* avg 70 */
    assert(m.fault_count == 1);
    monitor_free(&m);
    printf("All tests passed\n");
    return 0;
}
