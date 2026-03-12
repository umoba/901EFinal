#include "main.h"
#include "globals.h"// IWYU pragma: keep
#include "lemlib/pid.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "pros/rtos.hpp"
#include "subs_headers/intakes.h"
#include "subs_headers/tongue.h"
#include "config.hpp"
#include "display.hpp"
using namespace Robot;
using namespace Robot::Globals;
using namespace Robot::Config;
#include "lemlib/api.hpp" // IWYU pragma: keep
ASSET(ringTest_txt); // '.' replaced with "_" to make c++ happy


/**
 * Runs initialization code. This occurs as soon as the program is started.
 * 
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */

bool whileAuton = true;
bool whileInit = true;
void initialize() {
  // pros::lcd::initialize();

  start();
  chassis.calibrate();



  Config::prematches.allianceIsRed = true;
  pros::Task screenTask([&]() {
    while (true) {
      if (!whileAuton) {
      subsystem.intake.stopTOP();
      }
      // subsystem.intake.color_sort();
      
      update_temp_row(1, "Left Front", ports.LEFT_FRONT_PORT, leftFront.get_temperature(), leftFront.get_target_velocity(), leftFront.get_actual_velocity(), leftFront.get_voltage());
      update_temp_row(2, "Left Mid", ports.LEFT_MID_PORT, leftMid.get_temperature(), leftMid.get_target_velocity(), leftMid.get_actual_velocity(), leftMid.get_voltage());
      update_temp_row(3, "Left Back", ports.LEFT_BACK_PORT, leftBack.get_temperature(), leftBack.get_target_velocity(), leftBack.get_actual_velocity(), leftBack.get_voltage());
      update_temp_row(4, "Right Front", ports.RIGHT_FRONT_PORT, rightFront.get_temperature(), rightFront.get_target_velocity(), rightFront.get_actual_velocity(), rightFront.get_voltage());
      update_temp_row(5, "Right Mid", ports.RIGHT_MID_PORT, rightMid.get_temperature(), rightMid.get_target_velocity(), rightMid.get_actual_velocity(), rightMid.get_voltage());
      update_temp_row(6, "Right Back", ports.RIGHT_BACK_PORT, rightBack.get_temperature(), rightBack.get_target_velocity(), rightBack.get_actual_velocity(), rightBack.get_voltage());
      update_temp_row(7, "Top Intake", ports.TOP_INTAKE_PORT, topIntake.get_temperature(), topIntake.get_target_velocity(), topIntake.get_actual_velocity(), topIntake.get_voltage());
      update_temp_row(8, "Bottom Intake", ports.BOTTOM_INTAKE_PORT, bottomIntake.get_temperature(), bottomIntake.get_target_velocity(), bottomIntake.get_actual_velocity(), bottomIntake.get_voltage());

      // Example setup

      
      // autonSystem.auton.controllerAutonSelection();
      // print robot location to the brain screen
      autonSystem.auton.autonSelection();
      print_console(1, "X: %f", chassis.getPose().x);
      print_console(2, "Y: %f", chassis.getPose().y);
      print_console(3, "Theta: %f", chassis.getPose().theta);
      print_console(4, "Alliance: %s", Config::prematches.allianceIsRed ? "Red" : "Blue");
      print_console(5, "INTAKE INFOOO");
      print_console(6, "Auton Set to: %d", autonSystem.auton.autonRoute);
      print_console(7, "Route: %s", autonSystem.auton.routeSpecifics[autonSystem.auton.autonRoute]);
      print_console(8, "Auton Selector Value: %f", autonRotational.get_position());
      // delay to save resources
      pros::delay(50);
      
    }
  });

}   

/**
 * Runs while the robot is disabled
 */
void disabled() {}

/**
 * runs after initialize if the robot is connected to field control
 */
void competition_initialize() {

}

// autonSystem.auton.runSelectedAuton(autonSystem.auton.autonRoute);


  // chassis.setPose(0,0,0);
  // // chassis.moveToPoint(0,24,10000);
  // chassis.turnToHeading(180,10000);

void autonomous() {
  whileInit = false;
  autonSystem.auton.runSelectedAuton(autonSystem.auton.autonRoute);
  // autonSystem.auton.runSelectedAuton(2);
  // chassis.setPose(0,0,0);
  // chassis.turnToHeading(180,10000);
  // chassis.moveToPoint(0,24,10000);
}
// 
/**
 * Runs in driver control
 */
void opcontrol() {
  // String and Integer
  log_event("Started %s route #%d", "Red-Left", 2);

  // Floating point (Decimals)
  log_event("Battery at %.2f Volts", pros::battery::get_voltage() / 1000.0);

  // Simple message
  log_event("Inertial Sensor Calibrated.");
    whileInit = false;
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    chassis.cancelAllMotions();
    // subsystem.intake.skills = true;
    if (subsystem.intake.skills == true) {
      wing.extend();
    }
    
    subsystem.intake.intake(0);
    whileAuton = false;
    int leftStick, rightStick;
    while (true) {

      // run the subsystems
      // subsystem.intake.run();
      if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
        log_event("l2 pressed");
        int intakeState = bottomIntake.get_direction(); 
        if (intakeState == 0) {
          log_event("intakeState 0");
          bottomIntake.move_velocity(600);
          topIntake.move_velocity(rpms.MAX_11V_RPM);
        }
        else {
          log_event("intakeState %d", intakeState);
          bottomIntake.move_velocity(rpms.STOPPED_VELOCITY);
          topIntake.move_velocity(rpms.STOPPED_VELOCITY);
        }
      }
      else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
        log_event("L2 Pressed");

        int intakeState = bottomIntake.get_direction(); 
        if (intakeState == 0) {
          bottomIntake.move_velocity(-rpms.MAX_11V_RPM);
          topIntake.move_velocity(-rpms.MAX_11V_RPM);
        }
        else {
          bottomIntake.move_velocity(rpms.STOPPED_VELOCITY);
          topIntake.move_velocity(rpms.STOPPED_VELOCITY);
        }
      }
      
      subsystem.tongue.run();
      
      // Tank Drive
      int dir = master.get_analog(ANALOG_LEFT_Y);    // Gets amount forward/backward from left joystick
      int turn = master.get_analog(ANALOG_RIGHT_X);  // Gets the turn left/right from right joystick
      // if (dir<= 0) {
      //   leftStick = -dir * dir * 1/127;
      // }
      // else {
      //   leftStick = dir * dir * 1/127;
      // }
      // if (turn <= 0) {
      //   rightStick = -turn * turn * 1/127;
      // }
      // else {
      //   rightStick = turn * turn * 1/127;
      // }

      // leftStick = dir * dir * dir * 1/16129;    // Cubic scaling for finer control
      // rightStick = turn * turn * turn * 1/16129;  // Cubic scaling for finer control
      // left.move(leftStick);                      // Sets left motor voltage
      // right.move(rightStick); 

      chassis.curvature(dir, turn, false);

    
    
      // WING CONTROL
    if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
        wing.toggle();   // Y pressed → extend
            log_event("Inertial Sensor Calibrated.");

    }

    // Delay to save resources
    pros::delay(50);
    }

}

