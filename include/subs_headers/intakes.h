#pragma once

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
  bool storage;
  Intake();
  
private:
  int state;
  IntakeMode currentMode;
};
} // namespace Robot