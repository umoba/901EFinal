#ifndef DISPLAY_H
#define DISPLAY_H

#include "main.h" // IWYU pragma: keep

extern lv_obj_t * screen_dash;
extern lv_obj_t * screen_temps;
extern lv_obj_t * screen_ports;
extern lv_obj_t * screen_log;

void start();
void print_console(int line, const char* format, ...);
void update_temp_row(int row, const char* name, int port, double temp, int target_vel, int actual_vel, double voltage);
void update_port_map(const char* port_id, const char* device_name);
void log_event(const char* format, ...);
static void btn_event_cb(lv_event_t * e);




#endif // DISPLAY_H