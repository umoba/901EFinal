#pragma once

#include "pros/rtos.h"

namespace Robot {

/**
 * @brief The Intake class represents a robot intake system.
 */
class Intake {
public:
   /**
    * @brief Runs the main function of the intake system.
    *
    * Takes optional user input to control the direction of the intake system in
    * autonomous.
    */
  enum IntakeMode { NONE, MID_GOAL, LONG_GOAL, OUTTAKE, STORE };
  bool forMid();
  bool storing();
  void intake(int state);
  void setMode(IntakeMode mode);
  void stopTOP();
  void run();
  void color_sort();
  void park();
  int getState();
  const char* getModeString();
  bool colorChanged();
  void startColorMonitoring();
  void stopColorMonitoring();
  bool waitForOpponentColorOrTimeout(int timeoutMs);
  bool waitForTongueCondition(int timeoutMs, bool emptyMatchloader);
  bool storage;
  bool detectedOtherColor;
  Intake();
  
private:
  int state;
  IntakeMode currentMode;
  pros::task_t colorTask;
  bool isAllianceColor(double hue) const;
  bool isOpponentColor(double hue) const;
};
} // namespace Robot