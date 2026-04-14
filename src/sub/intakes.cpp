#include "subs_headers/intakes.h"
#include "config.hpp"
#include "globals.h"// IWYU pragma: keep
#include "pros/misc.h"
#include "display.hpp"

using namespace Robot;
using namespace Robot::Globals;
using namespace Robot::Config;




Intake::Intake() : state(0), storage(false), currentMode(NONE), detectedOtherColor(false), colorTask(NULL) {}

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
      midGoal.extend();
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
      hood.extend();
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
      midGoal.extend();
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
      midGoal.extend();
      lowGoal.retract();
      hood.retract();
      storage = true;
      intake(3);
      break;

    default:
      intake(0);
      hood.retract();
      midGoal.extend();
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

  // Max speed intake (same as 1, for auton)
  else if (state == 6) {
    storage = false;
    bottomIntake.move_velocity(rpms.MAX_11V_RPM);
    topIntake.move_velocity(rpms.MAX_11V_RPM);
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

        // hood.retract(); Activate storage


// Run the intake system for drivers
void Intake::run() {
  // L1: Mid goal
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
    if (currentMode == MID_GOAL) {
      setMode(NONE);
    } else {
      setMode(MID_GOAL);
    }
  }

  // R2: Long goal
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R2)) {
    if (currentMode == LONG_GOAL) {
      setMode(NONE);
    } else {
      setMode(LONG_GOAL);
    }
  }

  // L2: Outtake
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
    if (currentMode == OUTTAKE) {
      setMode(NONE);
    } else {
      setMode(OUTTAKE);
    }
  }

  // R1: Store
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
    log_event("Storage toggled");
    if (currentMode == STORE) {
      setMode(NONE);
    } else {
      setMode(STORE);
    }
  }
}

// // Color sorting
void Intake::color_sort() {
  if (Config::prematches.inAuton && Intake::getState() == 1) {
  if (Intake::getState() == 1) {
    intakeC.set_led_pwm(50);
    if ((intakeC.get_hue() >= 0 && intakeC.get_hue() <= 30.0 && !Config::prematches.allianceIsRed) 
    || (intakeC.get_hue() >= 190.0 && intakeC.get_hue() <= 210.0 && Config::prematches.allianceIsRed)){
      
    } 
    }
  }
}

// Double parking 
void Intake::park() {
  if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)) {
      // doublePark.toggle();
  }
}

bool Intake::colorChanged() {
  intakeC.set_led_pwm(50);
  bool isWrongColor = false;
  if (Config::prematches.allianceIsRed) {
    if (intakeC.get_hue() >= 190.0 && intakeC.get_hue() <= 210.0) {
      isWrongColor = true;
    }
  } else {
    if (intakeC.get_hue() >= 0 && intakeC.get_hue() <= 30.0) {
      isWrongColor = true;
    }
  }
  if (isWrongColor && !detectedOtherColor) {
    detectedOtherColor = true;
    return true;
  }
  return false;
}

void Intake::startColorMonitoring() {
  if (colorTask) {
    pros::c::task_delete(colorTask);
  }
  detectedOtherColor = false; // reset
  colorTask = pros::c::task_create([](void* param) {
    Intake* self = static_cast<Intake*>(param);
    while (true) {
      if (self->colorChanged()) {
        self->setMode(Intake::LONG_GOAL);
        break;
      }
      pros::delay(50);
    }
  }, this, TASK_PRIORITY_DEFAULT, TASK_STACK_DEPTH_DEFAULT, "Color Monitor");
}

void Intake::stopColorMonitoring() {
  if (colorTask) {
    pros::c::task_delete(colorTask);
    colorTask = NULL;
  }
}

bool Intake::isAllianceColor(double hue) const {
  if (Config::prematches.allianceIsRed) {
    return hue >= 0.0 && hue <= 30.0;
  }
  return hue >= 190.0 && hue <= 210.0;
}

bool Intake::isOpponentColor(double hue) const {
  if (Config::prematches.allianceIsRed) {
    return hue >= 190.0 && hue <= 210.0;
  }
  return hue >= 0.0 && hue <= 30.0;
}

bool Intake::waitForOpponentColorOrTimeout(int timeoutMs) {
  const int32_t startTime = pros::millis();
  bool sawAllianceColor = false;
  intakeC.set_led_pwm(50);

  while (pros::millis() - startTime < timeoutMs) {
    const int32_t proximity = intakeC.get_proximity();
    if (proximity > 50) {
      const double hue = intakeC.get_hue();
      if (isAllianceColor(hue)) {
        sawAllianceColor = true;
      } else if (sawAllianceColor && isOpponentColor(hue)) {
        setMode(NONE);
        return true;
      }
    }
    pros::delay(20);
  }

  setMode(NONE);
  return false;
}

bool Intake::waitForTongueCondition(int timeoutMs, bool emptyMatchloader) {
  const int32_t startTime = pros::millis();
  bool sawAllianceColor = false;
  tongueC.set_led_pwm(50);

  while (pros::millis() - startTime < timeoutMs) {
    const int32_t proximity = tongueC.get_proximity();
    if (emptyMatchloader) {
      // Wait for matchloader to be empty (no blocks detected)
      if (proximity < 50) {
        return true; // Empty
      }
    } else {
      // Wait for opponent color after seeing alliance color
      if (proximity > 50) {
        // Confirm block presence by checking proximity again after a short delay
        pros::delay(50);
        const int32_t confirmProximity = tongueC.get_proximity();
        if (confirmProximity > 50) {
          const double hue = tongueC.get_hue();
          if (isAllianceColor(hue)) {
            sawAllianceColor = true;
          } else if (sawAllianceColor && isOpponentColor(hue)) {
            return true; // Opponent color detected
          }
        }
      }
    }
    pros::delay(20);
  }

  return false; // Timeout
}

