#include "subs_headers/intakes.h"
#include "config.hpp"
#include "globals.h"// IWYU pragma: keep
#include "pros/misc.h"
#include "display.hpp"

using namespace Robot;
using namespace Robot::Globals;
using namespace Robot::Config;




Intake::Intake() : state(0), storage(false), currentMode(NONE) {}

int state = -1;
bool Intake::storing() {
  if (hood.is_extended()) {
    return true;
  }
  else {
    return false;
  }
}
bool Intake::forMid() {
  if (midGoal.is_extended()) {
    return true;
  }
  else {
    return false;
  }
}
void Intake::setMode(IntakeMode mode) {
  currentMode = mode;

  switch (currentMode) {
    case NONE:
      intake(0);
      hood.retract();
      midGoal.retract();
      lowGoal.retract();
      storage = false;
      break;

    case MID_GOAL:
      currentMode = MID_GOAL;
      hood.retract();
      midGoal.retract();
      lowGoal.retract();
      storage = false;
      if (Config::prematches.skillsMode) {
        intake(9); // mid goal skills mode (mid speed)
      } else {
        intake(5); // mid goal regular max speed
      }
      break;

    case LONG_GOAL:
      currentMode = LONG_GOAL;
      hood.retract();
      if (!midGoal.is_extended()) {
        midGoal.extend();
      }
      lowGoal.retract();
      storage = false;
      intake(1);
      break;

    case OUTTAKE:
      currentMode = OUTTAKE;
      if (!lowGoal.is_extended()) {
        lowGoal.extend();
      }
      midGoal.retract();
      hood.retract();
      storage = false;
      if (Config::prematches.skillsMode) {
        intake(10); // outtake skills mode (mid speed out)
      } else {
        intake(2);  // outtake regular
      }
      break;

    case STORE:
      currentMode = STORE;
      midGoal.retract();
      lowGoal.retract();
      hood.extend();
      storage = true;
      intake(3);
      break;

    default:
      intake(0);
      hood.retract();
      midGoal.retract();
      lowGoal.retract();
      storage = false;
      currentMode = NONE;
      break;
  }
}

void Intake::intake(int state) {
  // OVERALL INTAKE FUNCTIONS
  // stop
  if (state == 0) {
    bottomIntake.move_velocity(0);
    topIntake.move_velocity(0);
  }
  // Max speed
  else if (state == 1) {
    storage = false;
    bottomIntake.move_velocity(rpms.MAX_11V_RPM);
    topIntake.move_velocity(rpms.MAX_11V_RPM);
  }
  // Max speed outtake
  else if (state == 2) {
    storage = false;
    bottomIntake.move_velocity(-rpms.MAX_11V_RPM);
    topIntake.move_velocity(-rpms.MAX_11V_RPM);
  }

  // Store blocks
  else if (state == 3) {
    storage = true;
    hood.extend();
    bottomIntake.move_velocity(rpms.MAX_11V_RPM);
    topIntake.move_velocity(rpms.MAX_11V_RPM);
  }

  // Store and stop intake
  else if (state == 4) {
    storage = true;
    bottomIntake.move_velocity(rpms.STOPPED_VELOCITY);
    topIntake.move_velocity(rpms.STOPPED_VELOCITY);
  }

  // Max Speed Mid scoring
  else if (state == 5) {
    storage = false;
    bottomIntake.move_velocity(rpms.MAX_11V_RPM);
    topIntake.move_velocity(rpms.MAX_11V_RPM);
  }

    // Half speed mid scoring for skills
  else if (state == 9) {
    storage = false;
    bottomIntake.move_velocity(rpms.MID_11V_RPM);
    topIntake.move_velocity(rpms.MID_11V_RPM);
  }


  // half speed low scoring for skills
  else if (state == 10) {
    storage = false;
    bottomIntake.move_velocity(-rpms.MID_11V_RPM);
    topIntake.move_velocity(-rpms.MID_11V_RPM);
  }  
}

// intake is stopped 
// hood is retracted
// Just open hood when scoring. If hood is open, then stop intake 


int Intake::getState() {
  return static_cast<int>(currentMode);
}

const char* Intake::getModeString() {
    switch (currentMode) {
        case NONE: return "None";
        case MID_GOAL: return "Mid Goal";
        case LONG_GOAL: return "Long Goal";
        case OUTTAKE: return "Outtake";
        case STORE: return "Store";
        default: return "Unknown";
    }
}

void Intake::stopTOP() {
}

//R1 store
  //R2 score long
  //L1 middle goal scoring, always close the hood (retracted)
  //L2 outtake 
  //arrow up initiate wing 
  //X is tonguemech, retract after being pressed once again 

          // Extending low goal is to activate lift

        // midGoal.extend(); Extending is to score long goal

        // hood.extend(); Activate storage


// Run the intake system for drivers
void Intake::run() {
  // L1: Mid goal
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
    if (currentMode == MID_GOAL) {
      // stop
      currentMode = NONE;
      intake(0);
      hood.retract();
      midGoal.retract();
      lowGoal.retract();
      storage = false;
    } else {
      // start mid goal
      currentMode = MID_GOAL;
      hood.retract();
      midGoal.retract();
      storage = false;
      intake(5);
    }
  }

  // R2: Long goal
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R2)) {
    if (currentMode == LONG_GOAL) {
      // stop
      currentMode = NONE;
      intake(0);
      hood.retract();
      midGoal.retract();
      lowGoal.retract();
      storage = false;
    } else {
      // start long goal
      currentMode = LONG_GOAL;
      hood.retract();
      if (!midGoal.is_extended()) {
        midGoal.extend();
      }
      storage = false;
      intake(1);
    }
  }

  // L2: Outtake
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
    if (currentMode == OUTTAKE) {
      // stop
      currentMode = NONE;
      intake(0);
      hood.retract();
      midGoal.retract();
      lowGoal.retract();
      storage = false;
    } else {
      // start outtake
      currentMode = OUTTAKE;
      if (!lowGoal.is_extended()) {
        lowGoal.extend();
      }
      storage = false;
      if (Config::prematches.skillsMode) {
        intake(10);
      } else {
        intake(2);
      }
    }
  }

  // R1: Store
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
    log_event("Storage toggled");
    if (currentMode == STORE) {
      // stop
      currentMode = NONE;
      intake(0);
      midGoal.retract();
      lowGoal.retract();
      storage = false;
    } else {
      // start store
      currentMode = STORE;
      midGoal.retract();
      hood.extend();
      if (lowGoal.is_extended()) {
        lowGoal.retract();
      }
      storage = true;
      intake(3);
    }
  }
}

// // Color sorting
void Intake::color_sort() {
  if (Config::prematches.inAuton && Intake::getState() == 1) {
  // if (Intake::getState() == 1) {
    intakeC.set_led_pwm(50);
    if ((intakeC.get_hue() >= 0 && intakeC.get_hue() <= 30.0 && !Config::prematches.allianceIsRed) 
    || (intakeC.get_hue() >= 190.0 && intakeC.get_hue() <= 210.0 && Config::prematches.allianceIsRed)){
      Intake::intake(2);
      pros::delay(500);
      Intake::intake(1);
    } 
  }
}

// Double parking 
void Intake::park() {
  if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)) {
      // doublePark.toggle();
  }
}

