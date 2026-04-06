#include "lemlib/api.hpp" // IWYU pragma: keep


namespace Robot {
  namespace Config {
    struct color {
      static constexpr int RED = 210;
      static constexpr int BLUE = 30;
    };
    extern color colors;

    struct prematch {
      bool inAuton = false;
      bool allianceIsRed = false;
      bool skillsMode = false;
      int routeID = 0; // Default to first route
    };
    extern prematch prematches;

    // RPM values for intakes
    struct rpm {
      static constexpr int MAX_11V_RPM = 600;
      static constexpr int HALF_11V_RPM = 300;
      static constexpr int STOPPED_VELOCITY = 0;
      static constexpr int MID_11V_RPM = 400;
    };
    extern rpm rpms;

    struct port {
      // Left Chassis
      static constexpr int LEFT_FRONT_PORT = 12;
      static constexpr int LEFT_MID_PORT = 14;
      static constexpr int LEFT_BACK_PORT = 16;

      // Right Chassis
      static constexpr int RIGHT_FRONT_PORT = 8;
      static constexpr int RIGHT_MID_PORT = 9;
      static constexpr int RIGHT_BACK_PORT = 10;

      // Intakes
      static constexpr int TOP_INTAKE_PORT = 7;
      static constexpr int BOTTOM_INTAKE_PORT = 11;

      // Distance Sensors
      static constexpr int BACK_DIST_PORT = 18;
      static constexpr int LEFT_DIST_PORT = 17;
      static constexpr int RIGHT_DIST_PORT = 15;
      static constexpr int FRONT_DIST_PORT = 13;
      // Color Sensors
      static constexpr int INTAKE_COLOR_PORT = 20;
      static constexpr int TONGUE_COLOR_PORT = 2;

      // Odometry Pod
      static constexpr int VERTICAL_ENCODER_PORT = 19;

      // IMU 
      static constexpr int IMU_PORT = 6;

      // Pneumatics
      static constexpr char TONGUE_PORT = 'A';
      static constexpr char WING_PORT = 'F';
      static constexpr char MID_GOAL_PORT = 'G';
      static constexpr char LOW_GOAL_PORT = 'H';
      static constexpr char STORAGE_PORT = 'E';

      static constexpr char DOUBLE_PARKING_PORT = 'C';



    };
    extern port ports;

    struct lemlibConst {
      // Chassis Constants
      static constexpr int DRIVETRAIN_RPM = 450;
      static constexpr float TRACK_WIDTH_INCHES = 10.625;
      static constexpr float WHEEL_BASE_INCHES = 6.8125;
      static constexpr float HORIZONTAL_DRIFT = 8;
      static constexpr float WHEEL_DIAMETER_INCHES = lemlib::Omniwheel::NEW_325;


      // Odometry Offest
      static constexpr float VERTICAL_WHEEL_OFFSET_INCHES = 6.5;
      static constexpr float HORIZONTAL_WHEEL_OFFSET_INCHES = 0;

      // PID Constants
      // Lateral
      static constexpr double LATERAL_KP = 14;
      static constexpr double LATERAL_KI = 0;
      static constexpr double LATERAL_KD = 63;
      static constexpr double LATERAL_ANTI_WINDUP = 0;
      static constexpr double LATERAL_SLEW = 1;

      // Angular
      static constexpr double ANGULAR_KP =9;
      static constexpr double ANGULAR_KI = 1;
      static constexpr double ANGULAR_KD = 70;
      static constexpr double ANGULAR_ANTI_WINDUP = 2;
      static constexpr double ANGULAR_SLEW = 0;
      
      // Curvature Constants

    };
    extern lemlibConst lemlibconsts;
  }
}