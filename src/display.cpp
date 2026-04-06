#include "display.hpp"
#include "config.hpp"
#include <cstdio>
#include <cstring>
#include <cstdarg>

// 1. Global UI Pointers
lv_obj_t * screen_dash;
lv_obj_t * screen_temps;
lv_obj_t * screen_ports;
lv_obj_t * screen_log;
lv_obj_t * screen_auton;

lv_obj_t * dash_lines[8]; 
lv_obj_t * temp_table; 
lv_obj_t * port_table;
lv_obj_t * event_log_view;

lv_obj_t * auton_list;
lv_obj_t * btn_alliance;
lv_obj_t * btn_skills;

// The names of your 12 routes
const char * auton_map[] = {
    "R1", "R2", "R3", "Right 7 Blocks", "\n",
    "R5", "R6", "R7", "R8", "\n",
    "R9", "R10", "R11", "R12", ""
};


// 2. Update the callback
static void nav_event_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        lv_obj_t * btn = (lv_obj_t *)lv_event_get_target(e);
        lv_obj_t * label = (lv_obj_t *)lv_obj_get_child(btn, 0);
        const char * txt = lv_label_get_text(label);

        if(std::strcmp(txt, "Dash") == 0) lv_screen_load(screen_dash);
        else if(std::strcmp(txt, "Temps") == 0) lv_screen_load(screen_temps);
        else if(std::strcmp(txt, "Ports") == 0) lv_screen_load(screen_ports);
        else if(std::strcmp(txt, "Log") == 0) lv_screen_load(screen_log);
        else if(std::strcmp(txt, "Auton") == 0) lv_screen_load(screen_auton); // New case
    }
}
// --- HELPER FUNCTIONS ---

void print_console(int line, const char* format, ...) {
    if(line < 1 || line > 8) return;
    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    lv_label_set_text(dash_lines[line - 1], buffer);
}

// 5-Column Table Update Helper
void update_temp_row(int row, const char* name, int port, double temp, int target_vel, int actual_vel, double voltage) {
    if(!temp_table || row < 1 || row > 10) return;

    char buf_port[10], buf_temp[10], buf_vel[18], buf_volt[10];
    
    snprintf(buf_port, sizeof(buf_port), "%1d", port);
    snprintf(buf_temp, sizeof(buf_temp), "%4.1fC", temp);
    snprintf(buf_vel, sizeof(buf_vel), "%4d/%4d", target_vel, actual_vel);
    snprintf(buf_volt, sizeof(buf_volt), "%4.1fV", voltage);

    lv_table_set_cell_value(temp_table, row, 0, name);
    lv_table_set_cell_value(temp_table, row, 1, buf_port);
    lv_table_set_cell_value(temp_table, row, 2, buf_temp);
    lv_table_set_cell_value(temp_table, row, 3, buf_vel);
    lv_table_set_cell_value(temp_table, row, 4, buf_volt);
}

void update_port_map(const char* port_id, const char* device_name) {
    if(!port_table) return;
    for(int i = 1; i <= 10; i++) {
        // Check Column 0, 2, and 4 for the Port ID
        if(strcmp(lv_table_get_cell_value(port_table, i, 0), port_id) == 0) {
            lv_table_set_cell_value(port_table, i, 1, device_name);
            return;
        }
        if(strcmp(lv_table_get_cell_value(port_table, i, 2), port_id) == 0) {
            lv_table_set_cell_value(port_table, i, 3, device_name);
            return;
        }
        if(strcmp(lv_table_get_cell_value(port_table, i, 4), port_id) == 0) {
            lv_table_set_cell_value(port_table, i, 5, device_name);
            return;
        }
    }
}
// Helper for Smart Ports (int)
void update_port_map(int port_id, const char* device_name) {
    if (port_id <= 0) return; // Ignore unassigned ports (0)
    char buf[4];
    snprintf(buf, sizeof(buf), "%d", port_id);
    update_port_map(buf, device_name); // Calls the string version we built earlier
}

// Helper for ADI Ports (char)
void update_port_map(char port_id, const char* device_name) {
    char buf[2] = {port_id, '\0'};
    update_port_map(buf, device_name);
}

static void auton_event_handler(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = (lv_obj_t *)lv_event_get_target(e);

    if(code == LV_EVENT_VALUE_CHANGED) {
        uint32_t id = lv_buttonmatrix_get_selected_button(obj);
        const char * txt = lv_buttonmatrix_get_button_text(obj, id);
        
        // Log the selection for confirmation
        log_event("Route Selected: %s", txt);
        
        // Example: If you have a variable to store the route index
        Robot::Config::prematches.routeID = id; 
    }
}

static void toggle_handler(lv_event_t * e) {
    lv_obj_t * obj = (lv_obj_t *)lv_event_get_target(e);
    lv_obj_t * label = (lv_obj_t *)lv_obj_get_child(obj, 0);
    const char * txt = lv_label_get_text(label);

    if (strstr(txt, "ALLIANCE")) {
        Robot::Config::prematches.allianceIsRed = !Robot::Config::prematches.allianceIsRed;
        lv_label_set_text(label, Robot::Config::prematches.allianceIsRed ? "ALLIANCE: RED" : "ALLIANCE: BLUE");
        
        // Change button color based on alliance
        if(Robot::Config::prematches.allianceIsRed) {
            lv_obj_set_style_bg_color(obj, lv_palette_main(LV_PALETTE_RED), 0);
        } else {
            lv_obj_set_style_bg_color(obj, lv_palette_main(LV_PALETTE_BLUE), 0);
        }
    } 
    else if (strstr(txt, "MODE")) {
        Robot::Config::prematches.skillsMode = !Robot::Config::prematches.skillsMode;
        lv_label_set_text(label, Robot::Config::prematches.skillsMode ? "MODE: SKILLS" : "MODE: MATCH");
        
        // Change color for Skills mode
        lv_obj_set_style_bg_color(obj, Robot::Config::prematches.skillsMode ? lv_palette_main(LV_PALETTE_AMBER) : lv_palette_main(LV_PALETTE_GREY), 0);
    }
}

/**
 * Global helper to log events to the Brain screen using printf formatting.
 * Example: log_event("Motor %d temp: %.1f", 1, motor.get_temperature());
 */
void log_event(const char* format, ...) {
    // Safety check: ensure the text area exists before writing
    if (event_log_view == nullptr) return;

    char buffer[128]; // Temporary buffer for the formatted message
    char final_msg[180]; // Buffer for message + timestamp
    
    // 1. Handle the "printf" variable arguments
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    // 2. Generate timestamp (Seconds since brain turned on)
    double time_sec = (double)pros::millis() / 1000.0;

    // 3. Combine timestamp and message: "[Time] Message"
    snprintf(final_msg, sizeof(final_msg), "[%.2f] %s\n", time_sec, buffer);

    // 4. Thread-safety: LVGL is not thread-safe by default. 
    // If calling from a different task than the UI task, use a mutex or ensure
    // this runs within the LVGL timer system.
    lv_textarea_add_text(event_log_view, final_msg);

    // 5. Auto-scroll to show the newest entry
    lv_textarea_set_cursor_pos(event_log_view, LV_TEXTAREA_CURSOR_LAST);
}

void sync_port_display() {
    using namespace Robot::Config;

    // Chassis
    update_port_map(port::LEFT_FRONT_PORT,  "Drive LF");
    update_port_map(port::LEFT_MID_PORT,    "Drive LM");
    update_port_map(port::LEFT_BACK_PORT,   "Drive LB");
    update_port_map(port::RIGHT_FRONT_PORT, "Drive RF");
    update_port_map(port::RIGHT_MID_PORT,   "Drive RM");
    update_port_map(port::RIGHT_BACK_PORT,  "Drive RB");

    // Intakes (only if not 0)
    update_port_map(port::BOTTOM_INTAKE_PORT,  "Intake Bottom");
    update_port_map(port::TOP_INTAKE_PORT, "Intake Top");

    // Sensors
    update_port_map(port::IMU_PORT,          "Inertial");
    update_port_map(port::INTAKE_COLOR_PORT,        "Intake Color");
    update_port_map(port::TONGUE_COLOR_PORT,         "Tongue Color");
    update_port_map(port::VERTICAL_ENCODER_PORT, "Odom Vert");

    // Distance Sensors
    update_port_map(port::FRONT_DIST_PORT,   "Dist Front");
    update_port_map(port::BACK_DIST_PORT,    "Dist Back");
    update_port_map(port::LEFT_DIST_PORT,    "Dist Left");
    update_port_map(port::RIGHT_DIST_PORT,   "Dist Right");

    // Pneumatics (ADI)
    update_port_map(port::TONGUE_PORT,         "Tongue Piston");
    update_port_map(port::WING_PORT,           "Wing Piston");
    update_port_map(port::DOUBLE_PARKING_PORT, "D-Park Piston");
    update_port_map(port::MID_GOAL_PORT,        "Mid Goal Piston");
    update_port_map(port::LOW_GOAL_PORT,        "Low Goal Piston");
}



// --- SCREEN BUILDERS ---


void create_robot_status(lv_obj_t* p) {
    for(int i = 0; i < 8; i++) {
        dash_lines[i] = (lv_obj_t *)lv_label_create(p);
        lv_label_set_text(dash_lines[i], "Waiting...");
        lv_obj_set_pos(dash_lines[i], 20, 5 + (i * 24)); 
        lv_obj_set_style_text_font(dash_lines[i], &lv_font_montserrat_18, 0);
    }
}

void create_temp_monitor(lv_obj_t* p) {
    temp_table = (lv_obj_t *)lv_table_create(p);
    
    // 1. Set Row/Col counts
    lv_table_set_column_count(temp_table, 5);
    lv_table_set_row_count(temp_table, 11);

    // 2. Set Column Widths (Total 480)
    lv_table_set_column_width(temp_table, 0, 110); // Name
    lv_table_set_column_width(temp_table, 1, 45);  // Port
    lv_table_set_column_width(temp_table, 2, 70);  // Temp
    lv_table_set_column_width(temp_table, 3, 165); // Velocity
    lv_table_set_column_width(temp_table, 4, 80);  // Voltage

    // 3. Set Header Text
    lv_table_set_cell_value(temp_table, 0, 0, "MOTOR");
    lv_table_set_cell_value(temp_table, 0, 1, "PRT");
    lv_table_set_cell_value(temp_table, 0, 2, "TEMP");
    lv_table_set_cell_value(temp_table, 0, 3, "VEL (T/A)");
    lv_table_set_cell_value(temp_table, 0, 4, "VOLT");

    // 4. THE FIX: Strict height and padding control
    lv_obj_set_style_text_font(temp_table, &lv_font_montserrat_14, 0);
    
    // Set vertical padding to 1 to squeeze rows, horizontal to 2
    lv_obj_set_style_pad_ver(temp_table, 1, LV_PART_ITEMS); 
    lv_obj_set_style_pad_hor(temp_table, 2, LV_PART_ITEMS);
    
    // Explicitly set the size to fit above the nav bar
    lv_obj_set_size(temp_table, 480, 205); 
    
    // DISABLE SCROLLING: This prevents the table from shifting if touched
    lv_obj_remove_flag(temp_table, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_align(temp_table, LV_ALIGN_TOP_MID, 0, 0);
}


void create_port_grid(lv_obj_t* p) {
    port_table = (lv_obj_t *)lv_table_create(p);

    lv_table_set_column_count(port_table, 6);
    lv_table_set_row_count(port_table, 11);

    // Tight Column Widths (Total 480px)
    for(int i = 0; i < 6; i++) {
        lv_table_set_column_width(port_table, i, (i % 2 == 0) ? 35 : 125);
    }

    // Set Headers
    const char* headers[] = {"#", "DEV 1-10", "#", "DEV 11-20", "#", "21 & ADI"};
    for(int i = 0; i < 6; i++) lv_table_set_cell_value(port_table, 0, i, headers[i]);

    // --- STYLING: The "Line Through" Effect ---
    lv_obj_set_style_text_font(port_table, &lv_font_montserrat_14, 0);
    
    // Set vertical padding to 1 to keep it within 205px
    lv_obj_set_style_pad_ver(port_table, 1, LV_PART_ITEMS); 
    lv_obj_set_style_pad_hor(port_table, 2, LV_PART_ITEMS);

    // This creates a horizontal line under every cell (including the header)
    lv_obj_set_style_border_side(port_table, LV_BORDER_SIDE_BOTTOM, LV_PART_ITEMS);
    lv_obj_set_style_border_width(port_table, 1, LV_PART_ITEMS);
    lv_obj_set_style_border_color(port_table, lv_color_make(100, 100, 100), LV_PART_ITEMS);

    // OPTIONAL: Make header text a different color to stand out more
    // We can't easily target just Row 0 background without a draw task in LV9, 
    // so we will initialize the grid text to white and the header to yellow.
    for(int i = 0; i < 6; i++) {
        // You can use lv_table_set_cell_value with a color code if your LVGL supports it
        // but the border line we added above is the "line through" you asked for.
    }

    // Initial fill for Port IDs
    for(int i = 1; i <= 10; i++) {
        lv_table_set_cell_value_fmt(port_table, i, 0, "%d", i);      
        lv_table_set_cell_value_fmt(port_table, i, 2, "%d", i + 10); 
        if (i == 1) lv_table_set_cell_value(port_table, i, 4, "21");
        else if (i >= 2 && i <= 9) {
            const char* adi[] = {"A", "B", "C", "D", "E", "F", "G", "H"};
            lv_table_set_cell_value(port_table, i, 4, adi[i-2]);
        }
        lv_table_set_cell_value(port_table, i, 1, "---");
        lv_table_set_cell_value(port_table, i, 3, "---");
        lv_table_set_cell_value(port_table, i, 5, "---");
    }

    lv_obj_set_size(port_table, 480, 205);
    lv_obj_remove_flag(port_table, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_align(port_table, LV_ALIGN_TOP_MID, 0, 0);
    
    // Fill data from your port struct
    sync_port_display();
}


void create_event_log(lv_obj_t* p) {
    // Create a Text Area for the scrolling logs
    event_log_view = lv_textarea_create(p);

    // Size it to fit perfectly: 
    // 200px height leaves 5px gap before nav bar at y=210
    lv_obj_set_size(event_log_view, 460, 200);
    lv_obj_align(event_log_view, LV_ALIGN_TOP_MID, 0, 5);

    // Terminal/Console Aesthetic
    lv_obj_set_style_bg_color(event_log_view, lv_color_hex(0x1E1E1E), 0); // Dark Background
    lv_obj_set_style_text_color(event_log_view, lv_color_hex(0x00FF00), 0); // Matrix Green
    lv_obj_set_style_text_font(event_log_view, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_color(event_log_view, lv_color_hex(0x444444), 0);
    
    // UI Behavior
    lv_textarea_set_cursor_click_pos(event_log_view, false); // No blinking cursor
    lv_obj_remove_flag(event_log_view, LV_OBJ_FLAG_CLICK_FOCUSABLE); // Prevent keyboard popup
    
    // Initial content
    lv_textarea_set_text(event_log_view, "--- Match Log Ready ---\n");

    // Add this inside create_event_log to keep memory usage low
lv_textarea_set_max_length(event_log_view, 2000);
}

// --- THE FIXED NAV BAR ---
void create_nav_bar(lv_obj_t * parent) {
    lv_obj_set_scrollbar_mode(parent, LV_SCROLLBAR_MODE_OFF);

    // Added "Auton" to the list
    const char * names[] = {"Dash", "Temps", "Ports", "Log", "Auton"};
    
    for(int i = 0; i < 5; i++) {
        lv_obj_t * btn = lv_button_create(parent);
        
        // Math: (90px width * 5) + (6px gap * 4) = 474 pixels total width
        lv_obj_set_size(btn, 90, 30); 
        lv_obj_set_pos(btn, 4 + (i * 96), 205); 
        
        lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(btn, nav_event_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * label = lv_label_create(btn);
        lv_label_set_text(label, names[i]);
        lv_obj_center(label);
        
        // Smaller font to ensure "Auton" and others fit on the small buttons
        lv_obj_set_style_text_font(label, &lv_font_montserrat_12, 0);
        lv_obj_remove_flag(label, LV_OBJ_FLAG_CLICKABLE);
    }
}

void create_auton_selector(lv_obj_t* p) {
    // --- 1. Alliance Toggle Button ---
    lv_obj_t * btn_alliance = lv_button_create(p);
    lv_obj_set_size(btn_alliance, 220, 40);
    lv_obj_set_pos(btn_alliance, 10, 5);
    lv_obj_add_event_cb(btn_alliance, toggle_handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t * lab1 = lv_label_create(btn_alliance);
    lv_label_set_text(lab1, "ALLIANCE: BLUE"); // Default state
    lv_obj_center(lab1);
    lv_obj_set_style_bg_color(btn_alliance, lv_palette_main(LV_PALETTE_BLUE), 0);

    // --- 2. Skills Toggle Button ---
    lv_obj_t * btn_skills = lv_button_create(p);
    lv_obj_set_size(btn_skills, 220, 40);
    lv_obj_set_pos(btn_skills, 250, 5);
    lv_obj_add_event_cb(btn_skills, toggle_handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t * lab2 = lv_label_create(btn_skills);
    lv_label_set_text(lab2, "MODE: MATCH");
    lv_obj_center(lab2);

    // --- 3. Route Button Matrix ---
    lv_obj_t * auton_matrix = lv_buttonmatrix_create(p);
    lv_buttonmatrix_set_map(auton_matrix, auton_map);
    lv_obj_set_size(auton_matrix, 460, 145);
    lv_obj_set_pos(auton_matrix, 10, 50);
    
    // THE FIX: Updated function name
    lv_buttonmatrix_set_button_ctrl_all(auton_matrix, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    lv_buttonmatrix_set_one_checked(auton_matrix, true);
    
    lv_obj_add_event_cb(auton_matrix, auton_event_handler, LV_EVENT_VALUE_CHANGED, NULL);

    // Style the matrix font
    lv_obj_set_style_text_font(auton_matrix, &lv_font_montserrat_14, 0);
}

void start() {
    lv_init();
    lv_display_t * disp = lv_display_create(480, 242);

    screen_dash  = lv_obj_create(NULL);
    screen_temps = lv_obj_create(NULL);
    screen_ports = lv_obj_create(NULL);
    screen_log   = lv_obj_create(NULL);
    screen_auton = lv_obj_create(NULL); // 5th Screen

    // Apply the Nav Bar to all 5
    lv_obj_t* screens[] = {screen_dash, screen_temps, screen_ports, screen_log, screen_auton};
    for(lv_obj_t* s : screens) {
        lv_obj_set_size(s, 480, 242);
        lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);
        create_nav_bar(s); 
    }

    // Call your other builders...
    create_robot_status(screen_dash);
    create_temp_monitor(screen_temps);
    create_port_grid(screen_ports);
    create_event_log(screen_log);
    create_auton_selector(screen_auton); // This is where your selector logic goes

    lv_screen_load(screen_dash);
}